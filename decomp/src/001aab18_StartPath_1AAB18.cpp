// 0x1AAB18 StartPath_1AAB18(walker, from, to, onSearch): stops the walk (+0x174 / +0x11E8 = 0), frees an old
// result (+0x160, 0x1AA690(0x1AA4A0(), r)), cancels a pending search at +0xD0 (taking and freeing its result when
// nothing was freed yet, then 0x1AA160(0x1A9F10(), search)) and clears the flags. When a direct route exists
// (0x1AB098(walker, from, to, &node)) it is built (0x1AB178(walker, from, from's node +0x44, to, node)) and walked
// (+0x24 = 1, 0x1AC060(+0x170, +0x160)). Else it starts a search: 0x1AA128(0x1A9F10(), search), 0x1A7028(search,
// 0x6F81B0), mode 2 with 4.0 at +0x80/+0x84, the onSearch callback, and 0x1A5BB8(search, from's node (or none past
// the table's count), to); +0x1200 = 1 marks it pending and the result is 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AAB18, StartPath_1AAB18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t walker = arg(ctx, 0), from = arg(ctx, 1), to = arg(ctx, 2), onSearch = arg(ctx, 3);
    Frame f(ctx, 0x90);
    {
        uint64_t q[14];
        std::memcpy(q, &ctx->r[16], 112);
        const uint32_t offs[7] = {0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s6
        for (uint32_t k = 0; k < 7; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    const uint32_t path = walker + 0x170u, search = walker + 0xD0u;
    g.st32(path + 4u, 0);
    g.st32(path + 0x1078u, 0);
    bool freed = false;
    if (g.ld32(walker + 0x160u) != 0)
    {
        const uint32_t pool = call(rdram, ctx, runtime, 0x1AA4A0u, {});
        call(rdram, ctx, runtime, 0x1AA690u, {pool, g.ld32(walker + 0x160u)});
        freed = true;
    }
    if (g.ld32(walker + 0x1200u) != 0)
    {
        if (!freed)
        {
            const uint32_t result = call(rdram, ctx, runtime, 0x1A92D0u, {search});
            if (result != 0)
            {
                const uint32_t pool = call(rdram, ctx, runtime, 0x1AA4A0u, {});
                call(rdram, ctx, runtime, 0x1AA690u, {pool, result});
            }
        }
        const uint32_t pool = call(rdram, ctx, runtime, 0x1A9F10u, {});
        call(rdram, ctx, runtime, 0x1AA160u, {pool, search});
    }
    g.st32(walker + 0x24u, 0);
    g.st32(walker + 0x1200u, 0);
    g.st32(walker + 0x160u, 0);
    g.st32(walker + 0x1204u, 0);
    const uint32_t node = f.at(0);
    if (call(rdram, ctx, runtime, 0x1AB098u, {walker, from, to, node}) != 0)
    {
        call(rdram, ctx, runtime, 0x1AB178u, {walker, from, g.ld16(from + 0x44u), to, g.ld16(node)});
        g.st32(walker + 0x1204u, 0);
        g.st32(walker + 0x1200u, 0);
        g.st32(walker + 0x24u, 1);
        call(rdram, ctx, runtime, 0x1AC060u, {path, g.ld32(walker + 0x160u)});
        retVoid(ctx); // v0 keeps 0x1AC060's value
        return;
    }
    setReg(ctx, 5, from);
    const uint32_t pool = call(rdram, ctx, runtime, 0x1A9F10u, {});
    call(rdram, ctx, runtime, 0x1AA128u, {pool, search});
    const uint32_t table = 0x6F81B0u;
    call(rdram, ctx, runtime, 0x1A7028u, {search, table});
    g.st16(search + 0x80u, 2);
    g.stf(search + 0x84u, 4.0f);
    ctx->f[0] = 4.0f;
    if (onSearch != 0)
        call(rdram, ctx, runtime, onSearch, {search});
    const uint32_t entries = g.ld32(table + 8u);
    const uint32_t index = g.ld16(from + 0x44u);
    const uint32_t entry = entries != 0 && index < g.ld32(table + 4u) ? index * 0x30u + entries : 0u;
    call(rdram, ctx, runtime, 0x1A5BB8u, {search, entry, to});
    g.st32(walker + 0x24u, 0);
    g.st32(walker + 0x1200u, 1);
    ret(ctx, 1);
}
