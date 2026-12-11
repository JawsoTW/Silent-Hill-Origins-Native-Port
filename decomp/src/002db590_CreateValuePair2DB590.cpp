// 0x2DB590 CreateValuePair2DB590 (type, a, b, obj, buffers): a record holding up to two values of `type` (0x2DC348 gives its size): obj or one from
// the pool 0x707CA8 (+0x1C = 1 for a given one, 0 else; the game stores that 0 even when the pool is empty, at address
// 0x1C). With buffers the values live there (+0xC = buffers, +0x10 = buffers + size; bit 1 of +0x1C). Without, each wanted
// value gets a block from the size-class pool of the table 0x6840E8 (5 pairs: pool, size) whose size matches, 0 when none
// does; a failure runs 0x2DBEC8 (and 0x2DBE90 for b) but carries on. a / b are copied in (0x1D7F70), then 0x2DF6C8(obj),
// +0x14 = type, +0x18 = 0 and it goes on the list 0x707C98 (0x2DBFD0). Returns obj (0 without one)
#include "decomp_d.h"

PS2X_DECOMP(0x2DB590, CreateValuePair2DB590, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t type = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2), buffers = arg(ctx, 4);
    uint32_t obj = arg(ctx, 3);
    const uint32_t size = jal(rdram, ctx, runtime, 0x2DC348u, {type});
    if (obj == 0)
    {
        obj = jal(rdram, ctx, runtime, 0x2E0600u, {0x707CA8u, 0x30803u});
        g.st32(obj + 0x1C, 0); // stored before the check: address 0x1C when the pool is empty
    }
    else
        g.st32(obj + 0x1C, 1);
    if (obj == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(obj + 0xC, 0);
    g.st32(obj + 0x10, 0);
    // a block of the size class that matches the type's size (pools at 0x6840E8: {pool, size} x 5), 0 when none does
    auto fromClass = [&](uint32_t slot) {
        const uint32_t want = jal(rdram, ctx, runtime, 0x2DC348u, {type});
        const uint32_t table = 0x6840E8u;
        setReg(ctx, 6, want);
        setReg(ctx, 7, table);
        for (uint32_t i = 0; i < 5; ++i)
        {
            setReg(ctx, 5, table + 4 + 8 * i);
            if (g.ld32(table + 8 * i + 4) == want)
            {
                const uint32_t block = jal(rdram, ctx, runtime, 0x2E0600u, {g.ld32(table + 8 * i), 0x30803u});
                g.st32(obj + slot, block);
                return block;
            }
        }
        setReg(ctx, 5, table + 4 + 8 * 5);
        g.st32(obj + slot, 0);
        return 0u;
    };
    if (buffers != 0)
    {
        g.st32(obj + 0x1C, g.ld32(obj + 0x1C) | 2);
        if (a != 0)
        {
            g.st32(obj + 0xC, buffers);
            if (b != 0)
                g.st32(obj + 0x10, buffers + jal(rdram, ctx, runtime, 0x2DC348u, {type}));
        }
        else if (b != 0)
            g.st32(obj + 0x10, buffers);
    }
    else
    {
        if (a != 0 && fromClass(0xC) == 0)
            jal(rdram, ctx, runtime, 0x2DBEC8u, {obj});
        if (b != 0 && fromClass(0x10) == 0)
        {
            jal(rdram, ctx, runtime, 0x2DBE90u, {obj});
            jal(rdram, ctx, runtime, 0x2DBEC8u, {obj});
        }
    }
    if (a != 0)
        jal(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(obj + 0xC), a, size});
    if (b != 0)
        jal(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(obj + 0x10), b, size});
    jal(rdram, ctx, runtime, 0x2DF6C8u, {obj});
    g.st32(obj + 0x14, type);
    g.st32(obj + 0x18, 0);
    jal(rdram, ctx, runtime, 0x2DBFD0u, {0x707C98u, obj});
    ret(ctx, obj);
}
