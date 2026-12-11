// 0x281840 SelectPipeline6C(obj): obj->pipeline (+0x6C) = 0x265168(0x1100E) when flag 0x80 is set in the word at
// +8 of obj's +0x18 object, else 0x265168(0x1100D). Returns obj (the whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x281840, SelectPipeline6C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t other = g.ld32(static_cast<uint32_t>(obj) + 0x18u);
    setReg(ctx, 3, other);
    const uint32_t flagged = g.ld32(other + 8u) & 0x80u;
    setReg(ctx, 2, flagged);
    const uint32_t pipeline = call(rdram, ctx, runtime, 0x265168u, {flagged != 0 ? 0x1100Eu : 0x1100Du});
    g.st32(static_cast<uint32_t>(obj) + 0x6Cu, pipeline);
    setReg64(ctx, 2, obj);
    ctx->pc = reg(ctx, 31);
}
