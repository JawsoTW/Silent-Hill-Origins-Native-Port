// 0x29B8B8 IoCall29D228ForSlot48(sb): -1 when the number at +0x48 is 0; else 0x29D228(that - 1, the start at +0x10,
// the size +0x14 - +0x10).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29B8B8, IoCall29D228ForSlot48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t sb = arg(ctx, 0);
    const uint32_t slot = g.ld16(sb + 0x48u);
    if (slot == 0)
        return ret(ctx, 0xFFFFFFFFu);
    const uint32_t start = g.ld32(sb + 0x10u);
    setReg(ctx, 2, slot);
    call(rdram, ctx, runtime, 0x29D228u, {slot - 1u, start, g.ld32(sb + 0x14u) - start});
    ctx->pc = reg(ctx, 31);
}
