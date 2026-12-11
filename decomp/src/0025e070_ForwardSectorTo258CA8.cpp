// 0x25E070 ForwardSectorTo258CA8(obj, unused, sector): d = 0x25C620(sector); returns 0x258CA8(sector's +0x78, d, obj,
// d + 0x10).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25E070, ForwardSectorTo258CA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t sector = arg(ctx, 2);
    call(rdram, ctx, runtime, 0x25C620u, {sector});
    const uint64_t d = reg64(ctx, 2);
    setReg(ctx, 4, g.ld32(sector + 0x78u));
    setReg64(ctx, 5, d);
    setReg64(ctx, 6, obj);
    setReg(ctx, 7, static_cast<uint32_t>(d) + 0x10u);
    call(rdram, ctx, runtime, 0x258CA8u);
    ctx->pc = reg(ctx, 31);
}
