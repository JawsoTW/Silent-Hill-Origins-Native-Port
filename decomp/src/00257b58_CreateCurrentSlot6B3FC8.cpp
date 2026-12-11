// 0x257B58 CreateCurrentSlot6B3FC8(x, offset): stores offset at 0x6B3FC8, creates a free list with 0x24C338(the word
// at 0x5C1240, gp-0x7A24, 4, gp-0x7A20, 0x704310, 0x40007) into the engine-globals word at that offset and, if it
// worked, counts it at 0x6B3FCC. Returns x, or NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x257B58, CreateCurrentSlot6B3FC8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint64_t x = reg64(ctx, 4);
    const uint32_t gp = reg(ctx, 28);
    g.st32(0x6B3FC8u, arg(ctx, 1));
    setReg(ctx, 2, 0x5C0000);
    const uint32_t list = call(rdram, ctx, runtime, 0x24C338u,
                               {g.ld32(0x5C1240u), g.ld32(gp - 0x7A24u), 4, g.ld32(gp - 0x7A20u), 0x704310u, 0x40007u});
    const uint64_t ok = reg64(ctx, 2);
    const uint32_t slot = g.ld32(0x6B3FC8u) + rw_engine::kGlobals;
    setReg(ctx, 4, slot);
    setReg(ctx, 3, rw_engine::kGlobals);
    g.st32(slot, list);
    if (ok == 0)
        return ret(ctx, 0);
    const uint32_t count = g.ld32(0x6B3FCCu) + 1;
    g.st32(0x6B3FCCu, count);
    setReg(ctx, 3, count);
    setReg64(ctx, 2, x);
    ctx->pc = reg(ctx, 31);
}
