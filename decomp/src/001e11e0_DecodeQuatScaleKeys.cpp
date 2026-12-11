// 0x1E11E0 DecodeQuatScaleKeys(track, keys): the 0x30-byte-key sibling of DecodeQuatKeys (0x1E0D70): rotation,
// position and scale. track+4 = key count, +0xC = duration, +0x14 -> packed data (+4 -> number of channels,
// +8 -> 0x30-byte ranges (min xyz, scale xyz for position at +0 / +0xC, scale's at +0x18 / +0x24), +0xC -> u16
// stream). Flags: 1 = time (0xFFFF = the duration, else t / 65535 * duration), 2 = reference distance (kept),
// 4/8/0x10 = quaternion x/y/z (s16 / 32767), 0x20 = negative w, 0x40/0x80/0x100 = position, 0x200/0x400/0x800 =
// scale (u16 / 65535 * range + min). Keys below the channel count own a 0x28-byte record on the stack (100,
// cleared with 0x3124F4); later keys take the record of the key they refer to (searched without a bound).
// key+0 = the referenced key, +4 = time, +8..+0x14 = normalised quaternion (w = sqrt(1 - x² - y² - z²), sqrtf
// 0x26D4B8 only for a NaN), +0x18 = position, +0x24 = scale. Returns 1. 0x1090-byte frame: locals at
// +0xFA0..+0xFC8, ra at +0xFD0, fp +0xFE0, s7..s0 at +0xFF0..+0x1060, f20..f23 at +0x1070..+0x1088.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1E11E0, DecodeQuatScaleKeys, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t track = arg(ctx, 0), keys = arg(ctx, 1);
    Frame f(ctx, 0x1090);
    const uint32_t sp = f.at(0);
    g.st32(f.at(0xFB0u), track);
    g.st32(f.at(0xFB4u), keys);
    uint64_t s[16], fpSave[2];
    std::memcpy(s, &ctx->r[16], sizeof s);
    std::memcpy(fpSave, &ctx->r[30], sizeof fpSave);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x1060u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x1068u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0xFE0u), fpSave[0]);
    g.st64(f.at(0xFE8u), fpSave[1]);
    g.st64(f.at(0xFD0u), reg64(ctx, 31));
    for (int i = 0; i < 4; ++i)
        g.stf(f.at(0x1070u + 8u * i), ctx->f[20 + i]);
    const uint32_t packed = g.ld32(track + 0x14u);
    const float duration = g.ldf(g.ld32(f.at(0xFB0u)) + 0xCu);
    call(rdram, ctx, runtime, 0x3124F4u, {sp, 0, 0xFA0u});
    g.st32(f.at(0xFB8u), 0);
    uint32_t in = g.ld32(packed + 0xCu);
    float time = 0.0f;
    const float k65535 = fbits(0x477FFF00u), k32767 = fbits(0x46FFFE00u);
    const auto u16 = [&]() { const uint32_t v = g.ld16(in); in += 2u; return v; };
    const auto s16 = [&]() { const uint32_t v = static_cast<uint32_t>(static_cast<int16_t>(g.ld16(in))); in += 2u; return v; };
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(g.ld32(f.at(0xFB0u)) + 4u)); ++i)
    {
        const uint32_t flags = u16();
        const uint32_t key = g.ld32(f.at(0xFB4u)) + static_cast<uint32_t>(i) * 0x30u;
        if (flags & 1u)
        {
            const uint32_t t = g.ld16(in);
            time = t == 0xFFFFu ? duration : mul_s(div_s(cvtsw(static_cast<int32_t>(t)), k65535), duration);
            in += 2u;
        }
        if (flags & 2u)
            g.st32(f.at(0xFB8u), s16());
        g.st32(f.at(0xFC0u), static_cast<uint32_t>(i + 1));
        const uint32_t ref = g.ld32(f.at(0xFB4u)) + (static_cast<uint32_t>(i) - g.ld32(f.at(0xFB8u))) * 0x30u;
        g.st32(f.at(0xFC8u), flags & 0x20u);
        g.st32(f.at(0xFC4u), flags & 0x400u);
        g.st32(f.at(0xFBCu), flags & 0x800u);
        uint32_t rec = static_cast<uint32_t>(i);
        if (!(i < static_cast<int32_t>(g.ld32(g.ld32(packed + 4u)))))
        {
            rec = 0;
            for (uint32_t p = sp; g.ld32(p) != ref; p += 0x28u)
                ++rec;
        }
        const uint32_t r = sp + rec * 0x28u;
        g.st32(r, key);
        if (flags & 4u)
            g.st32(r + 4u, s16());
        if (flags & 8u)
            g.st32(r + 8u, s16());
        if (flags & 0x10u)
            g.st32(r + 0xCu, s16());
        for (uint32_t c = 0; c < 6u; ++c)
            if (flags & (0x40u << c))
                g.st32(r + 0x10u + 4u * c, u16());
        g.st32(key, ref);
        g.stf(key + 4u, time);
        const uint64_t old0 = g.ldu64(key + 8u), old1 = g.ldu64(key + 0x10u);
        g.st64(f.at(0xFA0u), old0);
        g.st64(f.at(0xFA8u), old1);
        const auto I = [&](uint32_t o) { return cvtsw(static_cast<int32_t>(g.ld32(r + o))); };
        const float x = div_s(I(4u), k32767);
        g.stf(key + 8u, x);
        const float y = div_s(I(8u), k32767);
        g.stf(key + 0xCu, y);
        const float z = div_s(I(0xCu), k32767);
        g.stf(key + 0x10u, z);
        const float sum = add_s(add_s(mul_s(x, x), mul_s(y, y)), mul_s(z, z));
        const uint32_t rangeOff = rec * 0x30u;
        static constexpr uint32_t kScale[6] = {0xCu, 0x10u, 0x14u, 0x24u, 0x28u, 0x2Cu};
        static constexpr uint32_t kMin[6] = {0u, 4u, 8u, 0x18u, 0x1Cu, 0x20u};
        for (uint32_t c = 0; c < 6u; ++c)
        {
            const uint32_t range = rangeOff + g.ld32(packed + 8u);
            g.stf(key + 0x18u + 4u * c,
                  add_s(mul_s(div_s(I(0x10u + 4u * c), k65535), g.ldf(range + kScale[c])), g.ldf(range + kMin[c])));
        }
        float w2 = sub_s(fbits(0x3F800000u), sum);
        if (lt_s(w2, 0.0f))
            w2 = 0.0f;
        bool regsSet = false;
        const auto setCallRegs = [&]() {
            const uint32_t o = rec * 0x28u;
            for (int k = 0; k < 8; ++k)
                setReg(ctx, 4 + k, sp + 8u + o + 4u * static_cast<uint32_t>(k));
            setReg(ctx, 12, rec);
            setReg(ctx, 14, 0x30u);
            setReg64(ctx, 15, old1);
            regsSet = true;
        };
        ctx->f[12] = w2;
        float w = sqrt_s(w2);
        if (!eq_s(w, w))
        {
            setCallRegs();
            call(rdram, ctx, runtime, 0x26D4B8u, {});
            w = ctx->f[0];
        }
        g.stf(key + 0x14u, w);
        if (g.ld32(f.at(0xFC8u)) != 0)
            g.stf(key + 0x14u, neg_s(w));
        const float qx = g.ldf(key + 8u), qy = g.ldf(key + 0xCu), qz = g.ldf(key + 0x10u), qw = g.ldf(key + 0x14u);
        ctx->f[12] = add_s(add_s(add_s(mul_s(qx, qx), mul_s(qy, qy)), mul_s(qz, qz)), mul_s(qw, qw));
        float len = sqrt_s(ctx->f[12]);
        if (!eq_s(len, len))
        {
            if (!regsSet)
                setCallRegs();
            call(rdram, ctx, runtime, 0x26D4B8u, {});
            len = ctx->f[0];
        }
        ctx->f[12] = len;
        const float nx = div_s(g.ldf(key + 8u), len), ny = div_s(g.ldf(key + 0xCu), len);
        const float nz = div_s(g.ldf(key + 0x10u), len), nw = div_s(g.ldf(key + 0x14u), len);
        g.stf(key + 8u, nx);
        g.stf(key + 0xCu, ny);
        g.stf(key + 0x10u, nz);
        g.stf(key + 0x14u, nw);
        ctx->f[0] = nw;
        i = static_cast<int32_t>(g.ld32(f.at(0xFC0u))) - 1;
    }
    std::memcpy(&ctx->r[16], s, sizeof s);
    std::memcpy(&ctx->r[30], fpSave, sizeof fpSave);
    setReg64(ctx, 31, g.ldu64(f.at(0xFD0u)));
    for (int i = 0; i < 4; ++i)
        ctx->f[20 + i] = g.ldf(f.at(0x1070u + 8u * i));
    ret(ctx, 1);
}
