// 0x2EC288 UpdateVoice(voice): applies a sound voice's pending changes to its hardware record. The voice state
// st = voice + 0x30 (st+0 the hardware record hw, +4 the owner whose +0x20 is the sound system sys, +8 the sound,
// +0xC a second hardware record, +0x14 the pan mode, +0x28 the pending flags).
// With pending flags:
// - 0x40 and a sound: hw+4 = 0x2EDA08(sound+0x4C) (also hw+8 unless 0x200); hw+0x18 = 0 unless 0x80; hw+0x14 =
//   hw+0x18. Unless 1: st+0x4C = the sound's rate (+0x2C, as an unsigned float) and flag 1 is added. st+0x5C =
//   st+0x60 = 1, st+0x64 = 0.5, st+0x70 = bit 1 of sound+0x54. With that bit clear: st+0x68 = 1, st+0x6C =
//   gp-0x7D20, st+0x18 = st+0x1C = 1, st+0x14 = 0, voice+0x58 |= 3, voice+0x7C = st+0x4C, voice+0x84 = st+0x54
//   and 0x2ECDB8(voice) unless flag 4; then st+0x14 = 0 (also with the bit set while sys+0x664 < 4 or st+0x10 is
//   0), else 0x10, or 0x20 when st+0x10 has 0x20 and st+0xC is set (clearing bits 1-2 of its +0x1C);
//   hw+0x1C loses bits 1-2.
// - 0x200: hw+8 += hw+4. 0x100: bit (st+0x2C) set in sys+0x640/+0x648 [st+0x2A & 1] when st+0x50 > 0, else
//   cleared. 1: hw+0xC = (int)(st+0x4C * st+0x5C). 2 or 4: 0x2ECA28(voice).
// - pan mode 0x20: the second record gets hw's +0 / +0xC / +0x10 / +0x1C, and +4 / +8 / +0x14 / +0x18 moved by
//   0x80 when the sound's length (0x2EDA50(sound+0x2C)) is over 0x8C (hw+0x18 capped at length - 0x8C; +0x14
//   wrapped by the length, or length - 0x1C, when it would pass it), else the same values.
// Then (flags cleared, st+0x20 = 0), unless hw+0 is 3 or 1 or st+0x70 is 0: 0x2E27D8(sys+0x13D8, 1, frame,
// frame+0x20, 1) with st+0x34 / +0x40 / +0x68 / +0x6C / 1 gives volume (+0x60, and +0x5C when st+0x24 has 4), pan
// (+0x64) and two more levels. With a pan mode the 0x684600 table (256 floats) gives the left / right levels
// st+0x18 / +0x1C; mode 0x20 also writes the pitch and the packed volumes (level * st+0x54 * st+0x60 *
// gp-0x7D14) of both records; otherwise hw+0x1C bits 1-2 are set from the two levels. Unless mode 0x20:
// voice+0x58 |= 1, voice+0x7C = st+0x4C, 0x2ECA28(voice). Returns voice.
// 0xC0-byte frame: the 0x2E27D8 input +0 and output +0x20, ra +0x40, s6..s0 +0x50..+0xB0.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE, as PS2Recomp's FPU macros do; the
// real EE FPU rounds toward zero (chops) and has no NaN/Inf/denormals (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

namespace
{
void copy12(const ps2x_decomp::Guest &g, uint32_t to, uint32_t from)
{
    const uint64_t xy = g.ld64(from);
    const uint32_t z = g.ld32(from + 8u);
    g.st64(to, xy);
    g.st32(to + 8u, z);
}
}

PS2X_DECOMP(0x2EC288, UpdateVoice, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t voiceReg = reg64(ctx, 4);
    const uint32_t voice = static_cast<uint32_t>(voiceReg);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0xC0);
    const uint32_t sp = f.at(0);
    uint64_t saved[14]; // s0-s6
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const uint32_t slotOf[7] = {0xB0u, 0xA0u, 0x90u, 0x80u, 0x70u, 0x60u, 0x50u}; // s0..s6
    for (int i = 0; i < 7; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x40u, reg64(ctx, 31));
    const uint32_t st = voice + 0x30u;
    setReg64(ctx, 20, voiceReg);
    setReg(ctx, 17, st);
    const auto ufloat = [](uint32_t v) {
        if (static_cast<int32_t>(v) >= 0)
            return cvtsw(static_cast<int32_t>(v));
        const float h = cvtsw(static_cast<int32_t>((v >> 1) | (v & 1u)));
        return add_s(h, h);
    };

    const uint32_t owner = g.ld32(st + 4u);
    uint32_t flags = g.ld16(st + 0x28u);
    const uint32_t hw = g.ld32(voice + 0x30u);
    const uint32_t sys = g.ld32(owner + 0x20u);
    setReg(ctx, 18, hw);
    setReg(ctx, 21, sys);
    if (flags != 0)
    {
        const uint32_t sound = g.ld32(st + 8u);
        const uint32_t soundLen = sound + 0x2Cu;
        setReg(ctx, 16, sound);
        setReg(ctx, 22, soundLen);
        setReg(ctx, 19, flags);
        if ((flags & 0x40u) != 0 && sound != 0)
        {
            setReg(ctx, 4, g.ld32(sound + 0x4Cu));
            call(rdram, ctx, runtime, 0x2EDA08u);
            const uint32_t addr = reg(ctx, 2);
            setReg(ctx, 4, addr);
            g.st32(g.ld32(voice + 0x30u) + 4u, addr);
            if ((flags & 0x200u) == 0)
                g.st32(g.ld32(voice + 0x30u) + 8u, addr);
            if ((flags & 0x80u) == 0)
                g.st32(g.ld32(voice + 0x30u) + 0x18u, 0);
            {
                const uint32_t h = g.ld32(voice + 0x30u);
                g.st32(h + 0x14u, g.ld32(h + 0x18u));
            }
            if ((flags & 1u) == 0)
            {
                ctx->f[0] = ufloat(g.ld32(sound + 0x2Cu));
                g.stf(st + 0x4Cu, ctx->f[0]);
                flags |= 1u;
                setReg(ctx, 19, flags);
            }
            ctx->f[12] = 0.5f;
            g.stf(st + 0x5Cu, 1.0f);
            g.stf(st + 0x60u, 1.0f);
            g.stf(st + 0x64u, 0.5f);
            const uint32_t looped = (static_cast<int32_t>(g.ld32(sound + 0x54u)) >> 1) & 1u;
            g.st32(st + 0x70u, looped);
            bool panCheck = true;
            if (looped == 0)
            {
                ctx->f[0] = g.ldf(gp - 0x7D20u);
                g.stf(st + 0x68u, 1.0f);
                g.stf(st + 0x6Cu, ctx->f[0]);
                g.stf(st + 0x18u, 1.0f);
                g.stf(st + 0x1Cu, 1.0f);
                g.st32(st + 0x14u, 0);
                const uint16_t bits = static_cast<uint16_t>(g.ld16(voice + 0x58u) | 1u);
                g.st16(voice + 0x58u, bits);
                ctx->f[0] = g.ldf(st + 0x4Cu);
                g.stf(voice + 0x7Cu, ctx->f[0]);
                g.st16(voice + 0x58u, static_cast<uint16_t>(bits | 2u));
                ctx->f[0] = g.ldf(st + 0x54u);
                g.stf(voice + 0x84u, ctx->f[0]);
                if ((flags & 4u) == 0)
                {
                    setReg64(ctx, 4, voiceReg);
                    call(rdram, ctx, runtime, 0x2ECDB8u);
                }
                panCheck = g.ld32(st + 0x70u) != 0;
            }
            if (!panCheck || static_cast<int32_t>(g.ld32(sys + 0x664u)) < 4)
            {
                g.st32(st + 0x14u, 0);
            }
            else
            {
                const uint32_t mode = g.ld32(st + 0x10u);
                if (mode == 0)
                {
                    g.st32(st + 0x14u, 0);
                }
                else
                {
                    g.st32(st + 0x14u, 0x10u);
                    if ((mode & 0x20u) != 0)
                    {
                        const uint32_t other = g.ld32(st + 0xCu);
                        setReg(ctx, 4, other);
                        if (other != 0)
                        {
                            g.st32(st + 0x14u, 0x20u);
                            g.st32(other + 0x1Cu, g.ld32(other + 0x1Cu) & 0xFFFFFFF9u);
                        }
                    }
                }
            }
            g.st32(hw + 0x1Cu, g.ld32(hw + 0x1Cu) & 0xFFFFFFF9u);
        }
        if ((flags & 0x200u) != 0)
        {
            const uint32_t h = g.ld32(st);
            g.st32(h + 8u, g.ld32(h + 8u) + g.ld32(h + 4u));
        }
        if ((flags & 0x100u) != 0)
        {
            ctx->f[0] = g.ldf(st + 0x50u);
            const uint32_t half = (g.ld8(st + 0x2Au) & 1u) * 4u;
            const uint32_t mask = g.ld32(st + 0x2Cu);
            if (lt_s(0.0f, ctx->f[0]))
            {
                const uint32_t a = sys + 0x640u + half, b = sys + 0x648u + half;
                g.st32(a, g.ld32(a) | mask);
                g.st32(b, g.ld32(b) | mask);
                setReg(ctx, 4, a);
                setReg(ctx, 5, b);
                setReg(ctx, 6, mask);
            }
            else
            {
                const uint32_t a = sys + 0x640u + half, b = sys + 0x648u + half;
                g.st32(a, g.ld32(a) & ~mask);
                g.st32(b, g.ld32(b) & ~mask);
                setReg(ctx, 5, a);
                setReg(ctx, 4, b);
                setReg(ctx, 6, ~mask);
            }
        }
        if ((flags & 1u) != 0)
        {
            ctx->f[0] = mul_s(g.ldf(st + 0x4Cu), g.ldf(st + 0x5Cu));
            g.st32(g.ld32(st) + 0xCu, static_cast<uint32_t>(cvtws(ctx->f[0])));
        }
        if ((flags & 6u) != 0)
        {
            setReg64(ctx, 4, voiceReg);
            call(rdram, ctx, runtime, 0x2ECA28u);
        }
        if (g.ld32(st + 0x14u) == 0x20u)
        {
            const uint32_t other = g.ld32(st + 0xCu);
            setReg(ctx, 16, other);
            setReg(ctx, 4, soundLen);
            call(rdram, ctx, runtime, 0x2EDA50u);
            const uint32_t length = reg(ctx, 2);
            g.st32(other, g.ld32(hw));
            g.st32(other + 0xCu, g.ld32(hw + 0xCu));
            g.st32(other + 0x10u, g.ld32(hw + 0x10u));
            g.st32(other + 0x1Cu, g.ld32(hw + 0x1Cu));
            if (length < 0x8Du)
            {
                g.st32(other + 4u, g.ld32(hw + 4u));
                g.st32(other + 8u, g.ld32(hw + 8u));
                g.st32(other + 0x14u, g.ld32(hw + 0x14u));
                g.st32(other + 0x18u, g.ld32(hw + 0x18u));
            }
            else
            {
                g.st32(other + 4u, g.ld32(hw + 4u) + 0x80u);
                const uint32_t limit = length - 0x8Cu;
                g.st32(other + 8u, g.ld32(hw + 8u) + 0x80u);
                if (limit < g.ld32(hw + 0x18u))
                    g.st32(hw + 0x18u, limit);
                g.st32(other + 0x18u, g.ld32(hw + 0x18u) + 0x80u);
                const uint32_t pos = g.ld32(hw + 0x14u) + 0x80u;
                g.st32(other + 0x14u, pos);
                if (!(pos < length))
                    g.st32(other + 0x14u, (g.ld32(hw + 0x1Cu) & 1u) != 0 ? pos - length : length - 0x1Cu);
            }
        }
        g.st16(st + 0x28u, 0);
    }

    // Volume and pan.
    g.st32(st + 0x20u, 0);
    const uint32_t state = g.ld32(hw);
    if (state != 3u && state != 1u && g.ld32(st + 0x70u) != 0)
    {
        const float level0 = g.ldf(st + 0x68u), level1 = g.ldf(st + 0x6Cu);
        copy12(g, sp, st + 0x34u);
        copy12(g, sp + 0xCu, st + 0x40u);
        g.stf(sp + 0x18u, level0);
        g.stf(sp + 0x1Cu, level1);
        g.stf(sp + 0x24u, 1.0f);
        setReg(ctx, 4, sys + 0x13D8u);
        setReg(ctx, 5, 1);
        setReg(ctx, 6, sp);
        setReg(ctx, 7, sp + 0x20u);
        setReg(ctx, 8, 1);
        call(rdram, ctx, runtime, 0x2E27D8u);
        ctx->f[0] = g.ldf(sp + 0x20u);
        g.stf(st + 0x60u, ctx->f[0]);
        if ((g.ld32(st + 0x24u) & 4u) != 0)
        {
            ctx->f[0] = g.ldf(sp + 0x24u);
            g.stf(st + 0x5Cu, ctx->f[0]);
        }
        const float pan = g.ldf(sp + 0x28u);
        const uint32_t mode = g.ld32(st + 0x14u);
        g.stf(st + 0x64u, pan);
        ctx->f[0] = g.ldf(sp + 0x2Cu);
        const float other1 = g.ldf(sp + 0x34u);
        if (mode != 0)
        {
            const float k255 = fbits(0x437F0000u);
            const int32_t i0 = cvtws(mul_s(ctx->f[0], k255));
            const int32_t i1 = cvtws(mul_s(other1, k255));
            const int32_t i2 = cvtws(mul_s(pan, k255));
            const uint32_t table = 0x684600u;
            const auto T = [&](int32_t i) { return g.ldf(table + static_cast<uint32_t>(i) * 4u); };
            if ((mode & 0x20u) != 0)
            {
                const float shifted = mul_s(add_s(mul_s(pan, g.ldf(gp - 0x7D1Cu)), g.ldf(gp - 0x7D18u)), k255);
                const float left = mul_s(T(i2), T(i0));
                const float far0 = T(0xFF - i0);
                const int32_t idx = cvtws(shifted);
                const uint32_t other = g.ld32(st + 0xCu);
                const float pitchF = mul_s(g.ldf(st + 0x4Cu), g.ldf(st + 0x5Cu));
                const float backR = T(0xFF - idx), backL = T(idx);
                g.stf(st + 0x18u, left);
                const int32_t pitch = cvtws(pitchF);
                const float scale = g.ldf(gp - 0x7D14u);
                const float right = mul_s(T(0xFF - i2), T(i0));
                const float l2 = mul_s(backL, far0);
                const float r2 = mul_s(neg_s(backR), far0);
                g.stf(st + 0x1Cu, right);
                g.st32(hw + 0xCu, static_cast<uint32_t>(pitch));
                g.st32(other + 0xCu, static_cast<uint32_t>(pitch));
                const float gain = mul_s(g.ldf(st + 0x54u), g.ldf(st + 0x60u));
                const float vl = mul_s(mul_s(g.ldf(st + 0x18u), gain), scale);
                const float vr = mul_s(mul_s(g.ldf(st + 0x1Cu), gain), scale);
                const float vl2 = mul_s(mul_s(l2, gain), scale);
                const float vr2 = mul_s(mul_s(r2, gain), scale);
                const int32_t il = cvtws(vl), ir = cvtws(vr), il2 = cvtws(vl2), ir2 = cvtws(vr2);
                g.st32(hw + 0x10u, static_cast<uint32_t>(ir) | (static_cast<uint32_t>(il) << 16));
                g.st32(other + 0x10u, static_cast<uint32_t>(ir2) | (static_cast<uint32_t>(il2) << 16));
                std::memcpy(&ctx->f[0], &ir2, 4);
            }
            else
            {
                const bool near0 = i0 < 0x80;
                const int32_t j = near0 ? i0 : 0xFF - i0;
                g.stf(st + 0x18u, mul_s(T(i2), T(j)));
                ctx->f[0] = mul_s(T(0xFF - i2), T(j));
                g.stf(st + 0x1Cu, ctx->f[0]);
                const uint32_t bits = g.ld32(hw + 0x1Cu);
                const uint32_t m = bits & 6u;
                const uint32_t a0 = (m == 4u || m == 2u) ? 1u : m;
                uint32_t t0 = 0, t1 = 0;
                if (i1 < 0x80)
                {
                    if (near0)
                        t1 = a0 != 0 ? 1u : 0u;
                    else
                        t0 = 1;
                }
                else
                {
                    if (near0)
                        t1 = 1;
                    else
                        t0 = a0 == 0 ? 1u : 0u;
                }
                const bool leftLess = t0 != 0 || t1 != 0 ? lt_s(g.ldf(st + 0x18u), g.ldf(st + 0x1Cu)) : false;
                if (t0 != 0)
                {
                    if (leftLess)
                        g.st32(hw + 0x1Cu, (bits & 2u) == 0 ? (bits | 4u) : (bits & 0xFFFFFFFBu));
                    else
                        g.st32(hw + 0x1Cu, (bits & 4u) != 0 ? (bits & 0xFFFFFFFDu) : (bits | 2u));
                }
                else if (t1 != 0)
                {
                    if (leftLess)
                        g.st32(hw + 0x1Cu, (bits & 2u) == 0 ? (bits & 0xFFFFFFFBu) : (bits | 4u));
                    else
                        g.st32(hw + 0x1Cu, (bits & 4u) != 0 ? (bits | 2u) : (bits & 0xFFFFFFFDu));
                }
                setReg(ctx, 5, bits);
                setReg(ctx, 6, near0 ? 1u : 0u);
                setReg(ctx, 7, static_cast<uint32_t>(i2));
                setReg(ctx, 8, t0);
                setReg(ctx, 9, t1);
                setReg(ctx, 10, static_cast<uint32_t>(i1));
            }
        }
        if ((g.ld32(st + 0x14u) & 0x20u) == 0)
        {
            g.st16(voice + 0x58u, static_cast<uint16_t>(g.ld16(voice + 0x58u) | 1u));
            ctx->f[0] = g.ldf(st + 0x4Cu);
            g.stf(voice + 0x7Cu, ctx->f[0]);
            setReg64(ctx, 4, voiceReg);
            call(rdram, ctx, runtime, 0x2ECA28u);
        }
    }
    setReg64(ctx, 2, voiceReg);
    for (int i = 0; i < 7; ++i)
    {
        saved[2 * i] = g.ld64(sp + slotOf[i]);
        saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
    }
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp + 0x40u));
    retVoid(ctx);
}
