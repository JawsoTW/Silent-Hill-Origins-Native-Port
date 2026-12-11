// 0x264F10 AddPipelineRef(x): the first user (count at 0x5C1420 = 0x5C1418 + 8 still 0) sets up the entry array at
// 0x5C1424 (0x267990); then counts it up; returns x.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x264F10, AddPipelineRef, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kBase = 0x5C1418u;
    const uint32_t x = arg(ctx, 0);
    const uint32_t before = g.ld32(kBase + 8u);
    setReg(ctx, 3, 0x5C0000u);
    setReg(ctx, 2, before);
    if (before == 0)
        call(rdram, ctx, runtime, 0x267990u, {kBase + 0xCu});
    const uint32_t count = g.ld32(kBase + 8u) + 1u;
    setReg(ctx, 3, count);
    g.st32(kBase + 8u, count);
    return ret(ctx, x);
}
