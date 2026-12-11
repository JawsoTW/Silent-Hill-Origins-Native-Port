// 0x265118 AddToGlobalList5C1424(obj): the list at 0x5C1424 is set up on first use (0x267748(list, its word at
// +0x10) when its first word is 0, using what that returns as the list), then 0x267848(list, obj). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x265118, AddToGlobalList5C1424, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t globalList = 0x5C1424u;
    uint64_t list = globalList;
    if (g.ld32(globalList) == 0)
    {
        call(rdram, ctx, runtime, 0x267748u, {globalList, g.ld32(globalList + 0x10u)});
        list = reg64(ctx, 2);
    }
    setReg64(ctx, 4, list);
    setReg64(ctx, 5, obj);
    call(rdram, ctx, runtime, 0x267848u);
    setReg64(ctx, 2, obj);
    ctx->pc = reg(ctx, 31);
}
