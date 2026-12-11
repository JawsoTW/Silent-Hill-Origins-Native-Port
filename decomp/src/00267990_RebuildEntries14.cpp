// 0x267990 RebuildEntries14(object): the object holds entries of 0x14 bytes (data +0, count +4, both re-read each
// step). Resets each with 0x2675E8(entry), then sets each up again with 0x267630(entry, object), and marks the
// object (+0xC = 1). Returns object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x267990, RebuildEntries14, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint64_t object = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(object);
    for (uint32_t i = 0; i < g.ld32(o + 4u); ++i)
        call(rdram, ctx, runtime, 0x2675E8u, {g.ld32(o) + 0x14u * i});
    for (uint32_t i = 0; i < g.ld32(o + 4u); ++i)
    {
        setReg64(ctx, 5, object);
        call(rdram, ctx, runtime, 0x267630u, {g.ld32(o) + 0x14u * i});
    }
    g.st32(o + 0xCu, 1);
    setReg(ctx, 3, 1);
    setReg64(ctx, 2, object);
    ctx->pc = reg(ctx, 31);
}
