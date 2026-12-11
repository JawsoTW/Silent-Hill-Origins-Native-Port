// 0x2D7278 SetAttachedChild (obj, child): the slot at obj + (the offset at gp-0x74D4): detaches the old child (+0x30 and +0x10->+8 cleared);
// when child != 0 points child->+0x10->+8 at obj->+4 + 0x10, CallEntryIfBitSet (0x2ABC18)(child, 0) and child->+0x30 =
// obj; then the slot = child; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2D7278, SetAttachedChild, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), child = arg(ctx, 1);
    const uint64_t child64 = reg64(ctx, 5);
    const uint32_t slot = obj + g.ld32(reg(ctx, 28) - 0x74D4);
    const uint32_t old = g.ld32(slot);
    if (old != 0)
    {
        const uint32_t info = g.ld32(old + 0x10);
        g.st32(old + 0x30, 0);
        g.st32(info + 8, 0);
    }
    if (child64 != 0)
    {
        const uint32_t base = g.ld32(obj + 4);
        const uint32_t info = g.ld32(child + 0x10);
        g.st32(info + 8, base + 0x10);
        jal(rdram, ctx, runtime, 0x2ABC18u, {child, 0u});
        g.st32(child + 0x30, obj);
    }
    g.st32(slot, child);
    ret(ctx, obj);
}
