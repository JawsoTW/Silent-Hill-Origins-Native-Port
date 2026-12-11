// 0x1473F0 FreeNode_1473F0(obj): a method (vtable 0x691064; funcs2 starts it 2 words early, a dead tail): frees
// obj's node +0x54 in the pool *0x338BC4 (FreeNodeFor_199448, then Call199028_199668) and clears +0x58.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1473F0, FreeNode_1473F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    call(rdram, ctx, runtime, 0x199448u, {g.ld32(0x338BC4u), g.ld32(obj + 0x54)});
    call(rdram, ctx, runtime, 0x199668u, {g.ld32(0x338BC4u), g.ld32(obj + 0x54)});
    g.st32(obj + 0x58, 0);
    retVoid(ctx);
}
