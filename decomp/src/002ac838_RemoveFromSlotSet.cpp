// 0x2AC838 RemoveFromSlotSet (set, item): item's slot (+0x20): when its bit is set in the +0x60 mask the item is first handed to
// 0x2AD448(item->+0x24, item); the bit is cleared in the +0x58, +0x5C and +0x64 masks, and when set in +0x68 it goes
// through 0x2B7338(set->+0, slot) and is cleared there too; the item forgets its slot (+0x24 = 0, +0x20 = 0xFFFF) and the
// set's +0x50 table entry is cleared; returns set
#include "decomp_d.h"

PS2X_DECOMP(0x2AC838, RemoveFromSlotSet, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t set64 = reg64(ctx, 4), item64 = reg64(ctx, 5);
    const uint32_t set = static_cast<uint32_t>(set64), item = static_cast<uint32_t>(item64);
    const uint32_t slot = g.ld16(item + 0x20);
    const uint32_t word = (slot >> 5) * 4, bit = 1u << (slot & 31), keep = ~bit;
    setReg(ctx, 5, 1);
    setReg(ctx, 4, slot & 31);
    if ((g.ld32(g.ld32(set + 0x60) + word) & bit) != 0)
    {
        setReg(ctx, 4, g.ld32(item + 0x24));
        setReg64(ctx, 5, item64);
        jal(rdram, ctx, runtime, 0x2AD448u);
    }
    const uint32_t m58 = g.ld32(set + 0x58) + word, m5c = g.ld32(set + 0x5C) + word, m64 = g.ld32(set + 0x64) + word;
    const uint32_t m68 = g.ld32(set + 0x68) + word;
    g.st32(m58, g.ld32(m58) & keep);
    g.st32(m5c, g.ld32(m5c) & keep);
    g.st32(m64, g.ld32(m64) & keep);
    setReg(ctx, 4, m5c);
    setReg(ctx, 5, m68);
    setReg(ctx, 6, m64);
    if ((g.ld32(m68) & bit) != 0)
    {
        setReg(ctx, 4, g.ld32(set));
        setReg(ctx, 5, slot);
        jal(rdram, ctx, runtime, 0x2B7338u);
        const uint32_t again = g.ld32(set + 0x68) + word;
        g.st32(again, g.ld32(again) & keep);
    }
    const uint32_t entry = g.ld32(set + 0x50) + slot * 4;
    g.st32(item + 0x24, 0);
    g.st16(item + 0x20, 0xFFFF);
    g.st32(entry, 0);
    setReg64(ctx, 2, set64);
    retVoid(ctx);
}
