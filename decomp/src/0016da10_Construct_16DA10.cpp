// 0x16DA10 Construct_16DA10(obj): base constructor func_13C168 (0x13C168)(obj), vtables +0x3C = 0x694D70 and
// +0x34 = 0x694D28, the ref at +0x44 cleared (ClearRef (0x1FEF98)), +0x58 = -1.0f, +0x50 +0x54 +0x5C +0x60 +0x64
// +0x6C = 0; returns obj (f0 = -1.0f)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16DA10, Construct_16DA10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x3C, 0x694D70u);
    g.st32(obj + 0x34, 0x694D28u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x44});
    const uint32_t minusOne = 0xBF800000u; // -1.0f
    ctx->f[0] = asFloat(minusOne);
    g.st32(obj + 0x50, 0);
    g.st32(obj + 0x58, minusOne);
    g.st32(obj + 0x5C, 0);
    g.st32(obj + 0x54, 0);
    g.st32(obj + 0x64, 0);
    g.st32(obj + 0x6C, 0);
    g.st32(obj + 0x50, 0);
    g.st32(obj + 0x60, 0);
    setReg(ctx, 3, obj + 0x50);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
