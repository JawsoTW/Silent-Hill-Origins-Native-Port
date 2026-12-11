// 0x248980 OpenGsModule248980(x, offset, y): counts the open at 0x6B418C, stores offset at 0x6B4188 and the
// engine-globals block address at gp-0x7AF4, clears the 0x84-byte block (0x3124F4 memset), then initialises its
// +0x20 (0x249A48) and +0x24 (0x249A58, using the offset at gp-0x6EE8). Returns x when both worked; otherwise calls
// 0x248910(x, offset, y) and returns 0.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x248980, OpenGsModule248980, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50);
    const uint64_t x = reg64(ctx, 4);
    const uint32_t offset = arg(ctx, 1), y = arg(ctx, 2);
    const uint32_t gp = reg(ctx, 28);
    const uint32_t count = g.ld32(0x6B418Cu) + 1;
    const uint32_t block = offset + rw_engine::kGlobals;
    g.st32(0x6B418Cu, count);
    g.st32(0x6B4188u, offset);
    g.st32(gp - 0x7AF4u, block);
    setReg(ctx, 3, count);
    call(rdram, ctx, runtime, 0x3124F4u, {block, 0, 0x84});
    setReg(ctx, 3, g.ld32(0x6B4188u));
    call(rdram, ctx, runtime, 0x249A48u, {g.ld32(0x6B4188u) + rw_engine::kGlobals + 0x20});
    const uint64_t ok1 = reg64(ctx, 2);
    const uint32_t other = g.ld32(gp - 0x6EE8u);
    setReg(ctx, 2, other);
    if (ok1 != 0)
    {
        call(rdram, ctx, runtime, 0x249A58u, {other + rw_engine::kGlobals + 0x24});
        if (reg64(ctx, 2) != 0)
        {
            setReg64(ctx, 2, x);
            ctx->pc = reg(ctx, 31);
            return;
        }
    }
    call(rdram, ctx, runtime, 0x248910u, {static_cast<uint32_t>(x), offset, y});
    ret(ctx, 0);
}
