// 0x10D0A8 ResumeAll_10D0A8(obj, onlyIdle): Resume_10CF80 for every voice instead of one cue's (with onlyIdle set:
// only voices that have a cue whose +0x28 is 0): each of the 64 voices (0x2C bytes from +0x20) with a sound s, not
// yet resumed (+0x28 = 0) and with *0x3382F4 set: s->+0x60 = func_2D9E38 (0x2D9E38)(s->+0x48, 7, 2, 0) when
// s->+0x48 is set and s->+0x4C has bit 2; that value also goes to +0x18, s->+0x54 to +0x1C, s->+0x58 = 0, func_2D9D48
// (0x2D9D48)(s->+0x48, 5, 1) with s->+0x58 when s->+0x48 is set, func_2E1E70 (0x2E1E70)(s, 0) and +0x28 = 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10D0A8, ResumeAll_10D0A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), onlyIdle = arg(ctx, 1);
    for (uint32_t i = 0; i < 0x40; ++i)
    {
        const uint32_t voice = obj + 0x20 + i * 0x2C;
        if (onlyIdle != 0)
        {
            const uint32_t cue = g.ld32(voice + 4);
            if (cue == 0 || g.ld32(cue + 0x28) != 0)
                continue;
        }
        const uint32_t sound = g.ld32(voice);
        if (sound == 0 || g.ld32(voice + 0x28) != 0 || g.ld32(0x3382F4u) == 0)
            continue;
        const uint32_t channel = g.ld32(sound + 0x48);
        uint32_t level;
        if (channel != 0 && (g.ld32(sound + 0x4C) & 2) != 0)
            level = call(rdram, ctx, runtime, 0x2D9E38u, {channel, 7, 2, 0});
        else
        {
            if (channel != 0)
                setReg(ctx, 5, 7);
            level = g.ld32(g.ld32(voice) + 0x60);
        }
        g.st32(sound + 0x60, level);
        g.st32(voice + 0x18, level);
        const uint32_t s = g.ld32(voice);
        ctx->f[0] = g.ldf(s + 0x54);
        g.stf(voice + 0x1C, ctx->f[0]);
        g.st32(s + 0x58, 0);
        const uint32_t channel2 = g.ld32(g.ld32(voice) + 0x48);
        setReg(ctx, 5, 5);
        if (channel2 != 0)
        {
            ctx->f[12] = g.ldf(s + 0x58);
            call(rdram, ctx, runtime, 0x2D9D48u, {channel2, 5, 1});
        }
        call(rdram, ctx, runtime, 0x2E1E70u, {g.ld32(voice), 0});
        g.st32(voice + 0x28, 1);
    }
    ret(ctx, 0);
}
