// 0x169278 Construct_169278(obj): base constructor func_13C168 (0x13C168)(obj), +0x44 = 0, vtables +0x3C = 0x6941F0
// and +0x34 = 0x694210, the refs +0x48, +0x50, +0xF8, +0x100 cleared (ClearRef (0x1FEF98)), +0xF4 = 1; func_1FE690
// (0x1FE690)(0x6B46C8, 0x694190, 0x6941A8) and joins that list (func_1FF260 (0x1FF260)(obj + 0x38, 0x6B46C8, 0,
// 0x8000)); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x169278, Construct_169278, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x3C, 0x6941F0u);
    g.st32(obj + 0x34, 0x694210u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x48});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x50});
    g.st32(obj + 0xF4, 1);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xF8});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x100});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6B46C8u, 0x694190u, 0x6941A8u});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6B46C8u, 0, 0x8000});
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
