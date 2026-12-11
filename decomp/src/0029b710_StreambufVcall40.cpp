// 0x29B710 StreambufVcall40(sb, a, b): the virtual call in the vtable slot at +0x40 (this delta at +0x40, function
// at +0x44): fn(sb + delta, a, 0, b).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29B710, StreambufVcall40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t sb = arg(ctx, 0);
    const uint32_t vtable = g.ld32(sb + 0x50u);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x40u));
    const uint32_t fn = g.ld32(vtable + 0x44u);
    setReg64(ctx, 7, reg64(ctx, 6));
    setReg(ctx, 6, 0);
    setReg(ctx, 8, vtable);
    setReg(ctx, 3, static_cast<uint32_t>(delta));
    setReg(ctx, 2, fn);
    setReg(ctx, 4, sb + static_cast<uint32_t>(delta));
    call(rdram, ctx, runtime, fn);
    ctx->pc = reg(ctx, 31);
}
