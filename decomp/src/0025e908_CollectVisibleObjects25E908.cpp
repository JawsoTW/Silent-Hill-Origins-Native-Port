// 0x25E908 CollectVisibleObjects25E908(sector): for each object in the sector's ring (+0x38; entry +8) that is
// flagged 4 (+2) and not yet looked at this frame (+0x60 against the engine's frame counter, +8 in the globals):
// when its bounds (0x254CF0) pass the current camera's test (0x224F70), it goes on the front of each class list
// its mask names (+0x62 >> 8, list heads at 0x7043B0) in an 8-byte node (+0 next, +4 object) taken from the bump
// pointer at gp-0x79BC. It is then stamped with the frame counter either way.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x25E908, CollectVisibleObjects25E908, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    const uint32_t gp = reg(ctx, 28), engine = rw_engine::kGlobals, ring = arg(ctx, 0) + 0x38u;
    uint32_t v0 = 0x730000u; // the game's v0 as it goes, which is what it hands back
    for (uint32_t entry = g.ld32(ring); entry != ring; entry = g.ld32(entry))
    {
        const uint32_t object = g.ld32(entry + 8u);
        v0 = g.ld8(object + 2u) & 4u;
        if (v0 == 0)
            continue;
        v0 = g.ld16(engine + 8u);
        if (g.ld16(object + 0x60u) == v0)
            continue;
        const uint32_t bounds = call(rdram, ctx, runtime, 0x254CF0u, {object});
        if (call(rdram, ctx, runtime, 0x224F70u, {g.ld32(engine), bounds}) != 0)
        {
            // a1 (the mask) and a2 (the list pointer) stay as the walk leaves them, and the next callee sees them
            uint32_t mask = g.ld16(object + 0x62u) >> 8;
            setReg(ctx, 5, mask);
            uint32_t list = 0x7043B0u;
            if (mask != 0)
                setReg(ctx, 6, list);
            for (; mask != 0; mask >>= 1, list += 4u, setReg(ctx, 5, mask), setReg(ctx, 6, list))
            {
                if ((mask & 1u) == 0)
                    continue;
                g.st32(g.ld32(gp - 0x79BCu) + 4u, object);
                const uint32_t head = g.ld32(list);
                g.st32(g.ld32(gp - 0x79BCu), head);
                const uint32_t node = g.ld32(gp - 0x79BCu);
                g.st32(list, node);
                g.st32(gp - 0x79BCu, node + 8u);
            }
        }
        v0 = g.ld16(engine + 8u);
        g.st16(object + 0x60u, static_cast<uint16_t>(v0));
    }
    return ret(ctx, v0);
}
