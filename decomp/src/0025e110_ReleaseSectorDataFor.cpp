// 0x25E110 ReleaseSectorDataFor(sector) (RenderWare): returns 0x259018(the sector's data at +0x78, 0x25C620(sector)).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25E110, ReleaseSectorDataFor, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t sector = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x25C620u);
    setReg64(ctx, 5, reg64(ctx, 2));
    setReg(ctx, 4, g.ld32(sector + 0x78u));
    call(rdram, ctx, runtime, 0x259018u);
    ctx->pc = reg(ctx, 31);
}
