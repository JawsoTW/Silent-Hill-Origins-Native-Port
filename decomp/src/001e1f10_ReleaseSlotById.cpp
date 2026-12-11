// 0x1E1F10 ReleaseSlotById(id, release): finds the slot with this id in the list at 0x33E6D8 (next +0, data +4,
// busy +8, id +0x10, own free function +0x14). Not found: returns 0.
// release == 0: stores the id at data+0x10 (data may be 0: the original writes to address 0x10 then), and when data
// is set calls 0x1E0D70 (type 0x1101) or 0x1E11E0 (type 0x1102) with (data, data+0x10) by the type word that data+0
// points to. Returns 1.
// release != 0: busy slot: returns 1. Else empties the list and walks it, pushing each slot back on the front (so the
// order reverses) except the found one, which is freed (the function at 0x7310D4 when +0x14 is set, else 0x203448,
// with its id) and pushed on the free list at 0x33E6DC. If the list ends up empty clears 0x33E6E8. Returns 0.
// 0x80-byte frame: return address at +0, s6 +0x10, s5 +0x20, s4 +0x30, s3 +0x40, s2 +0x50, s1 +0x60, s0 +0x70.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E1F10, ReleaseSlotById, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kList = 0x33E6D8u, kFree = 0x33E6DCu, kCount = 0x33E6E8u, kFreeFn = 0x7310D4u;
    const uint64_t id = reg64(ctx, 4);
    const uint32_t release = arg(ctx, 1);
    Frame f(ctx, 0x80);
    uint64_t s[14];
    std::memcpy(s, &ctx->r[16], sizeof s);
    const uint32_t slotOff[7] = {0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u, 0x10u};
    for (int i = 0; i < 7; ++i)
    {
        g.st64(f.at(slotOff[i]), s[2 * i]);
        g.st64(f.at(slotOff[i] + 8u), s[2 * i + 1]);
    }
    g.st64(f.at(0), reg64(ctx, 31));

    uint32_t result = 0;
    uint32_t slot = g.ld32(kList);
    uint64_t slotId = 0;
    while (slot != 0)
    {
        slotId = static_cast<uint64_t>(sext(g.ld32(slot + 0x10u)));
        if (slotId == id)
            break;
        slot = g.ld32(slot);
    }
    if (slot != 0)
    {
        if (release == 0)
        {
            const uint32_t data = g.ld32(slot + 4u);
            g.st32(data + 0x10u, static_cast<uint32_t>(slotId));
            const uint32_t obj = g.ld32(slot + 4u);
            if (obj != 0)
            {
                const uint32_t type = g.ld32(g.ld32(obj));
                if (type == 0x1101u)
                    call(rdram, ctx, runtime, 0x1E0D70u, {obj, g.ld32(obj + 0x10u)});
                else if (type == 0x1102u)
                    call(rdram, ctx, runtime, 0x1E11E0u, {obj, g.ld32(obj + 0x10u)});
            }
            result = 1;
        }
        else if (g.ld32(slot + 8u) != 0)
        {
            result = 1;
        }
        else
        {
            uint32_t next = g.ld32(kList);
            g.st32(kList, 0u);
            uint32_t cur = next;
            while (next != 0)
            {
                next = g.ld32(next);
                if (cur == slot)
                {
                    if (g.ld32(slot + 0x14u) != 0)
                    {
                        const uint32_t fn = g.ld32(kFreeFn);
                        setReg(ctx, 2, fn);
                        call(rdram, ctx, runtime, fn, {g.ld32(slot + 0x10u)});
                    }
                    else
                    {
                        call(rdram, ctx, runtime, 0x203448u, {g.ld32(slot + 0x10u)});
                    }
                    g.st32(cur, g.ld32(kFree));
                    g.st32(kFree, cur);
                }
                else
                {
                    g.st32(cur, g.ld32(kList));
                    g.st32(kList, cur);
                }
                cur = next;
            }
            if (g.ld32(kList) == 0)
                g.st32(kCount, 0u);
            result = 0;
        }
    }
    std::memcpy(&ctx->r[16], s, sizeof s);
    ret(ctx, result);
}
