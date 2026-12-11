// 0x281898 SelectPipeline7C(obj): info = 0x25C620(obj); obj->word_7C = 0x265168(0x11010) when flag 0x80 is set in
// info's word at +8, else 0x265168(0x1100F). Returns obj (the whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x281898, SelectPipeline7C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t info = call(rdram, ctx, runtime, 0x25C620u);
    const uint32_t flagged = g.ld32(info + 8u) & 0x80u;
    setReg(ctx, 3, flagged);
    const uint32_t pipeline = call(rdram, ctx, runtime, 0x265168u, {flagged != 0 ? 0x11010u : 0x1100Fu});
    g.st32(static_cast<uint32_t>(obj) + 0x7Cu, pipeline);
    setReg64(ctx, 2, obj);
    ctx->pc = reg(ctx, 31);
}
