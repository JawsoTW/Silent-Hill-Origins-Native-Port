// 0x224C48 DestroyByKindThenClear(obj): 0x2239E8(obj) when the kind at +0x14 is 1, else 0x2244A8(obj); then returns
// 0x222D28(obj + 0x10C, obj + 0x124, 8).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x224C48, DestroyByKindThenClear, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t kind = g.ld32(obj + 0x14u);
    setReg(ctx, 3, 1);
    setReg(ctx, 2, kind);
    call(rdram, ctx, runtime, kind == 1 ? 0x2239E8u : 0x2244A8u, {obj});
    call(rdram, ctx, runtime, 0x222D28u, {obj + 0x10Cu, obj + 0x124u, 8});
    ctx->pc = reg(ctx, 31);
}
