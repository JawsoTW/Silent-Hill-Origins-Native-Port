// 0x161700 Construct_161700(obj): base constructor func_13C168 (0x13C168)(obj), vtables +0x34 = 0x693680 and +0x3C =
// 0x693660, the refs +0x48 and +0x50 cleared (ClearRef (0x1FEF98)) and set to 0 (SetWord (0x1FEFE0)), the floats
// +0x44 = 1.0 and +0x60 = 2.5, +0x64 = 2, +0x58 = +0x5C = 0, and pushed in front of the list at the word 0x338650
// (next at +0x6C); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x161700, Construct_161700, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x34, 0x693680u);
    g.st32(obj + 0x3C, 0x693660u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x48});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x50});
    g.stf(obj + 0x44, 1.0f);
    call(rdram, ctx, runtime, 0x1FEFE0u, {obj + 0x48, 0});
    call(rdram, ctx, runtime, 0x1FEFE0u, {obj + 0x50, 0});
    ctx->f[0] = 2.5f;
    g.st32(obj + 0x64, 2);
    g.stf(obj + 0x60, 2.5f);
    g.st32(obj + 0x58, 0);
    g.st32(obj + 0x5C, 0);
    g.st32(obj + 0x6C, g.ld32(0x338650u));
    g.st32(0x338650u, obj);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
