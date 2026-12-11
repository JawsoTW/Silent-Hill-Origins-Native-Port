// 0x1E2408 ReleaseKeyList(list): null: returns -1. For a 0x1101 / 0x1102 list (type word via list+0) with a
// positive count (the word list+0x14 points to), calls 0x1E2078(list, 0) that many times. Then finds the slot of
// the slot list at 0x33E6D8 whose data (+4) is this list; if there is one, empties the slot list and walks it,
// pushing each slot back on the front (the order reverses) except that one, which is freed (the function at
// 0x7310D4 when +0x14 is set, else 0x203448, with its id at +0x10) and pushed on the free list at 0x33E6DC; if the
// slot list ends up empty, clears 0x33E6E8. Returns 0 when there was a count, else 1.
// (The same walk as ReleaseSlotById 0x1E1F10.) 0x80-byte frame: return address at +0, s6..s0 at +0x10..+0x70.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E2408, ReleaseKeyList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kList = 0x33E6D8u, kFree = 0x33E6DCu, kCount = 0x33E6E8u, kFreeFn = 0x7310D4u;
    const uint64_t list64 = reg64(ctx, 4);
    const uint32_t list = static_cast<uint32_t>(list64);
    Frame f(ctx, 0x80);
    uint64_t s[14];
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 7; ++i)
    {
        g.st64(f.at(0x70u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x78u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0), reg64(ctx, 31));

    int32_t result = -1;
    if (list64 != 0)
    {
        const uint32_t type = g.ld32(g.ld32(list));
        setReg(ctx, 5, type);
        int32_t count = -1;
        if (type == 0x1101u)
        {
            const int32_t n = static_cast<int32_t>(g.ld32(g.ld32(list + 0x14u)));
            if (n >= 1)
                count = n;
        }
        if (type == 0x1102u)
        {
            const int32_t n = static_cast<int32_t>(g.ld32(g.ld32(list + 0x14u)));
            if (n >= 1)
                count = n;
        }
        uint32_t slot = g.ld32(kList);
        while (slot != 0 && static_cast<uint64_t>(sext(g.ld32(slot + 4u))) != list64)
            slot = g.ld32(slot);
        result = 1;
        if (count > 0)
        {
            do
            {
                call(rdram, ctx, runtime, 0x1E2078u, {list, 0u});
                --count;
            } while (count > 0);
            result = 0;
        }
        if (slot != 0)
        {
            uint32_t next = g.ld32(kList);
            g.st32(kList, 0u);
            uint32_t cur = next;
            while (next != 0)
            {
                next = g.ld32(next);
                if (cur == slot)
                {
                    if (g.ld32(cur + 0x14u) != 0)
                    {
                        const uint32_t fn = g.ld32(kFreeFn);
                        setReg(ctx, 2, fn);
                        call(rdram, ctx, runtime, fn, {g.ld32(cur + 0x10u)});
                    }
                    else
                    {
                        call(rdram, ctx, runtime, 0x203448u, {g.ld32(cur + 0x10u)});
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
        }
    }
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, g.ldu64(f.at(0)));
    ret(ctx, static_cast<uint32_t>(result));
}
