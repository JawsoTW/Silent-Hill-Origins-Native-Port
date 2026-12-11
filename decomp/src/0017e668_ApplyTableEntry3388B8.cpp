// 0x17E668 ApplyTableEntry3388B8(index, x): with the current object from func_1F48D0 (0x1F48D0)(&table[index])
// (table at 0x3388B8), func_1F4F58 (0x1F4F58)(it, the word 0x33885C, 1) and, when that gives one,
// Call1F5080Mode1Ref (0x1F4BB8)(that, table[index], x)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17E668, ApplyTableEntry3388B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 5);
    const uint32_t slot = (arg(ctx, 0) << 2) + 0x3388B8u;
    const uint32_t key = g.ld32(0x33885Cu);
    const uint32_t entry = g.ld32(slot);
    call(rdram, ctx, runtime, 0x1F48D0u, {slot});
    const uint64_t current = reg64(ctx, 2);
    if (current == 0)
    {
        retVoid(ctx);
        return;
    }
    setReg64(ctx, 4, current);
    setReg(ctx, 5, key);
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x1F4F58u);
    const uint64_t found = reg64(ctx, 2);
    if (found == 0)
    {
        retVoid(ctx);
        return;
    }
    setReg64(ctx, 4, found);
    setReg(ctx, 5, entry);
    setReg64(ctx, 6, x);
    call(rdram, ctx, runtime, 0x1F4BB8u);
    retVoid(ctx);
}
