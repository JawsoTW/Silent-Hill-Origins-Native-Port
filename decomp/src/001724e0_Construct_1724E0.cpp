// 0x1724E0 Construct_1724E0(obj): base constructor func_13C168 (0x13C168)(obj), vtables +0x3C = 0x695860 and
// +0x34 = 0x695880, the matrix at +0x50 set to identity (right/up/at diagonal 1, the rest and pos 0) and its flags
// (+0x5C) |= 0x20003; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1724E0, Construct_1724E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x3C, 0x695860u);
    g.st32(obj + 0x34, 0x695880u);
    const uint32_t matrix = obj + 0x50;
    ctx->f[1] = 1.0f;
    ctx->f[0] = 0.0f;
    for (const uint32_t one : {0x00u, 0x14u, 0x28u})
        g.stf(matrix + one, 1.0f);
    for (const uint32_t zero : {0x04u, 0x08u, 0x10u, 0x18u, 0x20u, 0x24u, 0x30u, 0x34u, 0x38u})
        g.stf(matrix + zero, 0.0f);
    g.st32(matrix + 0xC, g.ld32(matrix + 0xC) | 0x20003u);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
