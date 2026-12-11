// 0x11B280 StopSounds_11B280(obj): +0x50 = 0; with a word 1 on the stack: unless +0x8C is set the sound
// *0x6B46C8 and unless +0x90 is set the sound *0x6B46C0 are each sent {handle, &word} (func_1FF460 (0x1FF460)), and
// when +0x94 is set {*0x6B4548, 0}; each unless the handle is the "none" handle *0x701A70 or its word +0 is 0; then
// func_1D7588 (0x1D7588) with 1.0f and the float +0x11C when +0x110 is set
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11B280, StopSounds_11B280, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const uint32_t word = frame.at(0x10);
    g.st32(word, 1);
    g.st32(obj + 0x50, 0);
    for (const uint32_t at : {0x8Cu, 0x90u})
    {
        if (g.ld32(obj + at) != 0)
            continue;
        const uint32_t handle = g.ld32(at == 0x8Cu ? 0x6B46C8u : 0x6B46C0u);
        setReg(ctx, 4, handle);
        setReg(ctx, 5, word);
        if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        {
            g.st32(frame.at(0), handle);
            g.st32(frame.at(4), word);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0), word});
        }
    }
    if (g.ld32(obj + 0x94) != 0)
    {
        const uint32_t handle = g.ld32(0x6B4548u);
        setReg(ctx, 4, g.ld32(0x701A70u));
        g.st32(frame.at(0), handle);
        g.st32(frame.at(4), 0);
        if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
    }
    setReg(ctx, 2, g.ld32(obj + 0x110));
    if (g.ld32(obj + 0x110) == 0)
    {
        retVoid(ctx);
        return;
    }
    ctx->f[12] = 1.0f;
    ctx->f[13] = g.ldf(obj + 0x11C);
    call(rdram, ctx, runtime, 0x1D7588u);
    retVoid(ctx);
}
