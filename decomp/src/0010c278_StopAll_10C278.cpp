// 0x10C278 StopAll_10C278(obj): when +0xC is set, each of the 64 voices (0x2C bytes from +0x20, with a 0x1C byte
// state from +0xB20) is reset: its state to 0s and 1.0f; when it has a sound s and *0x3382F4 is set: func_2E1E70
// (0x2E1E70)(s, 0), s->+0x58 = 0.0f, func_2D9D48 (0x2D9D48)(s->+0x48, 5, 1) with 0.0f when that is set and
// func_1D97A8 (0x1D97A8)(s), then the voice's fields to 0 / 1.0f; func_2DC608 (0x2DC608) for every voice; then
// func_1D9940 (0x1D9940)() and +0xC = 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10C278, StopAll_10C278, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, g.ld32(obj + 0xC));
    if (g.ld32(obj + 0xC) == 0)
    {
        retVoid(ctx);
        return;
    }
    for (uint32_t i = 0; i < 0x40; ++i)
    {
        const uint32_t voice = obj + 0x20 + i * 0x2C, state = obj + 0xB20 + i * 0x1C;
        g.st32(state + 0, 0);
        g.st32(state + 4, 0);
        g.st32(state + 0x10, 0);
        g.st32(state + 0xC, 0);
        g.st32(state + 8, 0);
        g.stf(state + 0x14, 1.0f);
        const uint32_t sound = g.ld32(voice);
        setReg(ctx, 4, sound);
        if (sound != 0 && g.ld32(0x3382F4u) != 0)
        {
            call(rdram, ctx, runtime, 0x2E1E70u, {sound, 0});
            g.stf(g.ld32(voice) + 0x58, 0.0f);
            const uint32_t channel = g.ld32(g.ld32(voice) + 0x48);
            setReg(ctx, 5, 5);
            if (channel != 0)
            {
                ctx->f[12] = 0.0f;
                call(rdram, ctx, runtime, 0x2D9D48u, {channel, 5, 1});
            }
            call(rdram, ctx, runtime, 0x1D97A8u, {g.ld32(voice)});
            g.st32(voice + 4, 0);
            g.st32(voice + 8, 0);
            g.st32(voice + 0, 0);
            g.stf(voice + 0xC, 0.0f);
            g.stf(voice + 0x10, 0.0f);
            g.stf(voice + 0x14, 1.0f);
            g.st32(voice + 0x18, 0);
            g.stf(voice + 0x1C, 1.0f);
            g.stf(voice + 0x20, 0.0f);
            g.st32(voice + 0x28, 0);
            g.st32(voice + 0x24, 0);
        }
        call(rdram, ctx, runtime, 0x2DC608u); // a0 is whatever is left in it (the voice's old sound)
    }
    call(rdram, ctx, runtime, 0x1D9940u);
    g.st32(obj + 0xC, 0);
    retVoid(ctx);
}
