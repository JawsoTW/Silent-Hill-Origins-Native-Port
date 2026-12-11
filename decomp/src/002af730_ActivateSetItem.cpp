// 0x2AF730 ActivateSetItem (world, item): when the world's active list (+0x74, count +0x78) is under the group's limit (item->+0x24 group,
// +0x44) and the item's slot bit is not yet in the group's +0x74 mask: makes sure it is set up (already in the +0x60
// mask, or 0x2AD350(group, item) succeeds; else 0x2AD0B8(group, item, 0) and 0), 0x2AD0B8(group, item, 1), appends it to
// the world's list and its slot to the group's +0x78 list (count +0x7C), sets its bit and runs 0x2AF880(world, item);
// returns 1 (else 0)
#include "decomp_d.h"

PS2X_DECOMP(0x2AF730, ActivateSetItem, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t world64 = reg64(ctx, 4), item64 = reg64(ctx, 5);
    const uint32_t world = static_cast<uint32_t>(world64), item = static_cast<uint32_t>(item64);
    const uint32_t group = g.ld32(item + 0x24);
    setReg(ctx, 5, 1);
    if (!(g.ld32(world + 0x78) < g.ld32(group + 0x44)))
    {
        ret(ctx, 0);
        return;
    }
    uint32_t slot = g.ld16(item + 0x20);
    uint32_t word = (slot >> 5) * 4, bit = 1u << (slot & 31);
    setReg(ctx, 5, bit);
    setReg(ctx, 4, word);
    if ((g.ld32(g.ld32(group + 0x74) + word) & bit) != 0)
    {
        ret(ctx, 0);
        return;
    }
    bool ready = group != 0 && (g.ld32(g.ld32(group + 0x60) + word) & bit) != 0;
    if (!ready)
    {
        setReg(ctx, 4, group);
        setReg64(ctx, 5, item64);
        jal(rdram, ctx, runtime, 0x2AD350u);
        if (reg64(ctx, 2) == 0)
        {
            setReg(ctx, 4, g.ld32(item + 0x24));
            setReg64(ctx, 5, item64);
            setReg(ctx, 6, 0);
            jal(rdram, ctx, runtime, 0x2AD0B8u);
            ret(ctx, 0);
            return;
        }
    }
    setReg(ctx, 4, g.ld32(item + 0x24));
    setReg64(ctx, 5, item64);
    setReg(ctx, 6, 1);
    jal(rdram, ctx, runtime, 0x2AD0B8u);
    const uint32_t n = g.ld32(world + 0x78);
    g.st32(g.ld32(world + 0x74) + n * 4, item);
    g.st32(world + 0x78, n + 1);
    const uint32_t m = g.ld32(group + 0x7C), list = g.ld32(group + 0x78);
    const uint32_t mySlot = g.ld16(item + 0x20);
    g.st16(list + m * 2, static_cast<uint16_t>(mySlot));
    g.st32(group + 0x7C, m + 1);
    const uint32_t mask = g.ld32(group + 0x74);
    slot = g.ld16(item + 0x20);
    word = (slot >> 5) * 4;
    bit = 1u << (slot & 31);
    g.st32(mask + word, g.ld32(mask + word) | bit);
    setReg64(ctx, 4, world64);
    setReg64(ctx, 5, item64);
    setReg(ctx, 6, mask);
    setReg(ctx, 7, mySlot);
    setReg(ctx, 8, bit);
    jal(rdram, ctx, runtime, 0x2AF880u);
    ret(ctx, 1);
}
