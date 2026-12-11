// 0x226150 FrameInit(frame): clears the object header, makes the child list (+0x90) empty, sets the modelling
// (+0x10) and LTM (+0x50) matrices to identity (flags 3 | 0x20003), clears +0x98/+0x9C, points +0xA0 at the
// frame itself and announces it (0x24E560(0x5C0400, frame)). Returns what that returned.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x226150, FrameInit226150, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t frame = arg(ctx, 0);
    g.st8(frame, 0);
    g.st8(frame + 1u, 0);
    g.st8(frame + 2u, 0);
    g.st8(frame + 3u, 0);
    g.st32(frame + 4u, 0);
    g.st32(frame + 0x94u, frame + 0x90u);
    g.st32(frame + 0x90u, frame + 0x90u);
    ctx->f[0] = 0.0f;
    ctx->f[1] = 1.0f;
    for (const uint32_t m : {0x10u, 0x50u}) {
        const uint32_t base = frame + m;
        g.st32(base + 0xCu, 3);
        g.stf(base + 0x28u, 1.0f);
        g.stf(base + 0x14u, 1.0f);
        g.stf(base, 1.0f);
        for (const uint32_t zero : {0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x34u, 0x38u, 0x30u})
            g.stf(base + zero, 0.0f);
        g.st32(base + 0xCu, g.ld32(base + 0xCu) | 0x20003u);
    }
    g.st32(frame + 0x98u, 0);
    g.st32(frame + 0x9Cu, 0);
    g.st32(frame + 0xA0u, frame);
    call(rdram, ctx, runtime, 0x24E560u, {0x5C0400u, frame});
    ctx->pc = reg(ctx, 31);
}
