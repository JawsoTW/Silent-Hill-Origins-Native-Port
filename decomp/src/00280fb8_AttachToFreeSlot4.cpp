// 0x280FB8 AttachToFreeSlot4(object, owner): finds the first of the object's two 0x40-byte plugin entries (plugin
// at object + the offset at gp - 0x77E8) whose +0x20 is 4 (none: entry 0, i.e. address 0, as the game does),
// counts owner +0x54 up, releases what the entry held (0x22ADD0) and puts owner there, then updates it twice
// (0x281820(entry, 2), (entry, 1)); returns object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x280FB8, AttachToFreeSlot4, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0), owner = arg(ctx, 1);
    const uint32_t entries = g.ld32(object + g.ld32(reg(ctx, 28) - 0x77E8u));
    uint32_t index = 0, entry = 0;
    for (;;)
    {
        const uint32_t candidate = entries + (index << 6);
        if (g.ld32(candidate + 0x20u) == 4u)
        {
            entry = candidate;
            break;
        }
        index = (index + 1u) & 0xFFu;
        if (index >= 2u)
            break;
    }
    g.st32(owner + 0x54u, g.ld32(owner + 0x54u) + 1u);
    const uint32_t old = g.ld32(entry);
    if (old != 0)
    {
        setReg(ctx, 5, index);
        setReg(ctx, 6, entries);
        setReg(ctx, 7, 4);
        call(rdram, ctx, runtime, 0x22ADD0u, {old});
        g.st32(entry, 0);
    }
    g.st32(entry, owner);
    call(rdram, ctx, runtime, 0x281820u, {entry, 2});
    call(rdram, ctx, runtime, 0x281820u, {entry, 1});
    return ret(ctx, object);
}
