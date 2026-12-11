// 0x2DF7B8 UpdateVoices(): the sound system's per-frame voice update. With an output device (gp-0x73F0) it first
// copies the listener (0x2D9EC8(device, 1, 2, 0): its position +0x40..+0x4B to 0x6843E0, its +0x7C to gp-0x73E0),
// then walks the playing list at gp-0x6FD0 (next +0), counting the channels the voices use (+0x10) against the
// limit gp-0x73E4 - gp-0x73EC:
//  - a voice over the limit that has no channel (+8) gets one (0x2D9EC8(device, 4, 2, 0)) set up from it: the
//    sound +0x28 (9), volume +0x14 (4), pitch +0x18 (5), loop bit 2 of +0xC (8), the position +0x20 (7) unless
//    bit 3 (streamed) is set, +0x1C (10), the two vectors +0x30 / +0x3C (0, 1), +0x48 / +0x4C / +0x60 (2, 3, 11),
//    and then started (6 = 1);
//  - one within the limit with a channel gives it up (bit 4: 0x2E04F8; else its position is read back, 0x2D9E38(7)
//    unless streamed, stopped 0x2D9C40(6) / 0x2D9CF0(9), the channel cleared and the time gp-0x73DC kept in +0x2C);
//    when playing and not streamed (bits 0 and 3 of +0xC) its position +0x20 moves on by the time since +0x2C times
//    the volume / 1000, against the sound's length (0x2DDB40): wrapped round when it loops (bit 2), else the voice
//    ends (0x2E04F8, channel cleared).
// Setters: 0x2D9BE8 vector, 0x2D9C40 / 0x2D9CF0 / 0x2D9C98 word, 0x2D9D48 float (in f12).
// 0x60-byte frame: ra +0, s4..s0 +0x10..+0x50.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x2DF7B8, UpdateVoices, ps2x_decomp::Calls | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x60);
    const uint32_t sp = f.at(0);
    uint64_t saved[10]; // s0-s4
    std::memcpy(saved, &ctx->r[16], 10 * sizeof(uint64_t));
    const int slotOf[5] = {0x50, 0x40, 0x30, 0x20, 0x10}; // s0..s4
    for (int i = 0; i < 5; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    const auto finish = [&]() {
        std::memcpy(&ctx->r[16], saved, 10 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        retVoid(ctx);
    };
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg64(ctx, 2); };
    const auto set4 = [&](uint32_t target, uint32_t channel, uint32_t what, uint32_t mode, uint32_t value) {
        setReg(ctx, 4, channel);
        setReg(ctx, 5, what);
        setReg(ctx, 6, mode);
        setReg(ctx, 7, value);
        return fn(target);
    };
    const auto setFloat = [&](uint32_t channel, uint32_t what, float value) {
        ctx->f[12] = value;
        setReg(ctx, 4, channel);
        setReg(ctx, 5, what);
        setReg(ctx, 6, 1);
        fn(0x2D9D48u);
    };
    const uint32_t gp = reg(ctx, 28);
    const uint32_t list = gp - 0x6FD0u, now = gp - 0x73DCu;
    if (g.ld32(gp - 0x73F0u) == 0)
        return finish();
    // the listener
    if (const uint32_t listener = static_cast<uint32_t>(set4(0x2D9EC8u, g.ld32(gp - 0x73F0u), 1, 2, 0)); listener != 0)
    {
        const uint64_t first = g.ld64(listener + 0x40u);
        const uint32_t third = g.ld32(listener + 0x48u);
        g.st64(0x6843E0u, first);
        g.st32(0x6843E8u, third);
        setReg64(ctx, 4, first);
        setReg(ctx, 5, third);
        setReg(ctx, 7, 0x6843E0u);
        ctx->f[0] = g.ldf(listener + 0x7Cu);
        g.stf(gp - 0x73E0u, ctx->f[0]);
    }
    uint32_t used = 0; // s3
    for (uint32_t voice = g.ld32(list); voice != list;)
    {
        const uint32_t next = g.ld32(voice);
        uint32_t channel = g.ld32(voice + 8u);
        const int32_t limit = static_cast<int32_t>(g.ld32(gp - 0x73E4u) - g.ld32(gp - 0x73ECu));
        if (static_cast<int32_t>(used) < limit)
        {
            const uint32_t flags = g.ld32(voice + 0xCu);
            if (flags & 0x10u)
            {
                setReg(ctx, 4, voice);
                fn(0x2E04F8u);
            }
            else if (channel != 0)
            {
                uint32_t position;
                if (flags & 8u)
                    position = g.ld32(voice + 0x24u);
                else
                    position = static_cast<uint32_t>(set4(0x2D9E38u, channel, 7, 2, 0));
                g.st32(voice + 0x20u, position);
                set4(0x2D9C40u, channel, 6, 1, 0);
                set4(0x2D9CF0u, channel, 9, 1, 0);
                g.st32(voice + 8u, 0);
                g.st32(voice + 0x2Cu, g.ld32(now));
            }
            // playing, not streamed: move the position on
            if ((g.ld32(voice + 0xCu) & 9u) == 1u)
            {
                const uint32_t sound = g.ld32(voice + 0x28u);
                setReg(ctx, 4, sound + 0x10u);
                setReg(ctx, 5, g.ld32(sound + 0x18u));
                const uint64_t length = fn(0x2DDB40u);
                setReg64(ctx, 5, length); // a1 as the game keeps it
                const uint32_t elapsed = g.ld32(now) - g.ld32(voice + 0x2Cu);
                float time;
                if (static_cast<int32_t>(elapsed) >= 0)
                    time = cvtsw(static_cast<int32_t>(elapsed));
                else
                {
                    time = cvtsw(static_cast<int32_t>((elapsed >> 1) | (elapsed & 1u)));
                    time = add_s(time, time);
                }
                ctx->f[0] = div_s(mul_s(time, g.ldf(voice + 0x14u)), fbits(0x447A0000u)); // / 1000
                const uint32_t position = g.ld32(voice + 0x20u) + static_cast<uint32_t>(cvtws(ctx->f[0]));
                g.st32(voice + 0x20u, position);
                if (!(sext(position) < length))
                {
                    if (g.ld32(voice + 0xCu) & 4u)
                    {
                        uint32_t wrapped;
                        do
                        {
                            wrapped = g.ld32(voice + 0x20u) - static_cast<uint32_t>(length);
                            g.st32(voice + 0x20u, wrapped);
                        } while (!(sext(wrapped) < length));
                    }
                    else
                    {
                        setReg(ctx, 4, voice);
                        fn(0x2E04F8u);
                        g.st32(voice + 8u, 0);
                    }
                }
                g.st32(voice + 0x2Cu, g.ld32(now));
            }
        }
        else if (channel == 0)
        {
            channel = static_cast<uint32_t>(set4(0x2D9EC8u, g.ld32(gp - 0x73F0u), 4, 2, 0));
            g.st32(voice + 8u, channel);
            if (channel != 0)
            {
                set4(0x2D9CF0u, channel, 9, 1, g.ld32(voice + 0x28u));
                setFloat(channel, 4, g.ldf(voice + 0x14u));
                setFloat(channel, 5, g.ldf(voice + 0x18u));
                set4(0x2D9C40u, channel, 8, 1, (g.ld32(voice + 0xCu) >> 2) & 1u);
                if ((g.ld32(voice + 0xCu) & 8u) == 0)
                    set4(0x2D9C98u, channel, 7, 1, g.ld32(voice + 0x20u));
                setFloat(channel, 10, g.ldf(voice + 0x1Cu));
                set4(0x2D9BE8u, channel, 0, 1, voice + 0x30u);
                set4(0x2D9BE8u, channel, 1, 1, voice + 0x3Cu);
                setFloat(channel, 2, g.ldf(voice + 0x48u));
                setFloat(channel, 3, g.ldf(voice + 0x4Cu));
                setFloat(channel, 11, g.ldf(voice + 0x60u));
                set4(0x2D9C40u, channel, 6, 1, 1);
            }
        }
        used += g.ld32(voice + 0x10u);
        voice = next;
    }
    finish();
}
