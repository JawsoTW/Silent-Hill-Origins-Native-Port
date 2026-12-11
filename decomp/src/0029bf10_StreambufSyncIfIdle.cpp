// 0x29BF10 StreambufSyncIfIdle(sb): 0 when +0x1C is set or flag bit 1 of +0 is set; else the virtual call in
// the vtable slot at +0x60 (this delta at +0x60, function at +0x64) of sb's vtable (+0x50).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29BF10, StreambufSyncIfIdle, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t sb = arg(ctx, 0);
    setReg64(ctx, 5, reg64(ctx, 4));
    if (g.ld32(sb + 0x1Cu) != 0)
        return ret(ctx, 0);
    if ((static_cast<int32_t>(g.ld32(sb)) >> 1) & 1)
        return ret(ctx, 0);
    const uint32_t vtable = g.ld32(sb + 0x50u);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x60u));
    const uint32_t fn = g.ld32(vtable + 0x64u);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, fn);
    setReg(ctx, 4, sb + static_cast<uint32_t>(delta));
    call(rdram, ctx, runtime, fn);
    ctx->pc = reg(ctx, 31);
}
