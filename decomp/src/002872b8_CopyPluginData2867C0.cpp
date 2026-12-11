// 0x2872B8 CopyPluginData2867C0(dst, src, offset) (RenderWare plugin copy): 0x2867C0(dst+offset, src+offset);
// returns dst.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2872B8, CopyPluginData2867C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t dst = reg64(ctx, 4);
    const uint32_t offset = arg(ctx, 2);
    setReg(ctx, 5, arg(ctx, 1) + offset);
    setReg(ctx, 4, static_cast<uint32_t>(dst) + offset);
    call(rdram, ctx, runtime, 0x2867C0u);
    setReg64(ctx, 2, dst);
    ctx->pc = reg(ctx, 31);
}
