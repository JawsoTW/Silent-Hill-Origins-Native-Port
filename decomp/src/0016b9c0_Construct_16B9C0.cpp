// 0x16B9C0 Construct_16B9C0(obj): base constructor func_13C168 (0x13C168)(obj), vtables +0x3C = 0x694800 and
// +0x34 = 0x694820, the refs +0x44 and +0x4C cleared (ClearRef (0x1FEF98)), the floats +0x78 = +0x7C = 1.5, the
// words +0x5C = +0x60 = +0x64 = +0x6C = +0x84 = 1 and +0x54 = +0x68 = +0x70 = +0x74 = +0x80 = +0x88 = +0x8C = 0;
// returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16B9C0, Construct_16B9C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x3C, 0x694800u);
    g.st32(obj + 0x34, 0x694820u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x4C});
    const float scale = 1.5f;
    ctx->f[0] = scale;
    g.stf(obj + 0x78, scale);
    g.stf(obj + 0x7C, scale);
    for (const uint32_t one : {0x5Cu, 0x60u, 0x64u, 0x6Cu, 0x84u})
        g.st32(obj + one, 1);
    for (const uint32_t zero : {0x54u, 0x68u, 0x70u, 0x74u, 0x80u, 0x88u, 0x8Cu})
        g.st32(obj + zero, 0);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
