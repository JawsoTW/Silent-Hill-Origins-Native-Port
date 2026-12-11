// 0x24C840 ForAllPoolItems24C840(list, callback, data): runs callback(item, data) for every item in use in a
// pooled free list (+0 item size, +8 bitmap bytes per pool, +0xC alignment, +0x10 the ring of pools, each
// {+0 next, +8 bitmap, then the items from the next aligned address}). Each pool's bitmap is copied first
// (RwMalloc, hint 0x10000, then 0x1D7F70) and walked from that copy, bit 7 of byte 0 first; the copy is freed
// afterwards. Returns the list, or NULL when a copy cannot be allocated.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

PS2X_DECOMP(0x24C840, ForAllPoolItems24C840, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), callback = arg(ctx, 1), data = arg(ctx, 2);
    // a1-a3 as the game leaves them for each call
    uint64_t a1 = reg64(ctx, 5), a2 = reg64(ctx, 6), a3 = reg64(ctx, 7);
    Frame frame(ctx, 0xD0);
    const int saved[] = {21, 16, 17, 18, 19, 20, 23, 30, 22};
    const uint32_t at[] = {0x70, 0xC0, 0xB0, 0xA0, 0x90, 0x80, 0x50, 0x40, 0x60};
    for (int i = 0; i < 9; ++i)
        std::memcpy(mem(rdram, frame.at(at[i])), &ctx->r[saved[i]], 16);
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 31));
    g.st32(frame.at(0), callback);
    g.st32(frame.at(4), data);
    const uint32_t ring = list + 0x10u;
    g.st32(frame.at(8), ring);
    const uint32_t mapBytes = g.ld32(list + 8u);
    uint32_t pool = g.ld32(list + 0x10u);
    while (pool != ring)
    {
        setReg64(ctx, 6, a2);
        setReg64(ctx, 7, a3);
        const uint32_t copy = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {mapBytes, 0x10000u});
        if (copy == 0)
            return ret(ctx, 0);
        call(rdram, ctx, runtime, 0x1D7F70u, {copy, pool + 8u, mapBytes});
        a1 = reg64(ctx, 5); // as the copy leaves them
        a2 = reg64(ctx, 6);
        a3 = reg64(ctx, 7);
        const uint32_t next = g.ld32(pool);
        g.st32(frame.at(0xC), next);
        if (mapBytes != 0)
            a3 = sext(mapBytes + 8u);
        for (uint32_t i = 0; i < mapBytes; ++i)
        {
            const uint32_t bits = g.ld8(copy + i);
            if (bits == 0)
                continue;
            a2 = 0x80;
            for (uint32_t bit = 0; bit < 8; ++bit)
            {
                if ((bits & ((0x80u >> bit) & 0xFFu)) == 0)
                    continue;
                const uint32_t size = g.ld32(list), align = g.ld32(list + 0xCu);
                const uint32_t first = (pool + mapBytes + 8u + align - 1u) & (0u - align);
                a1 = sext(g.ld32(frame.at(4)));
                setReg64(ctx, 7, a3);
                call(rdram, ctx, runtime, g.ld32(frame.at(0)),
                     {first + (8u * i + bit) * size, static_cast<uint32_t>(a1), 0x80u});
            }
        }
        setReg64(ctx, 5, a1);
        setReg64(ctx, 6, a2);
        setReg64(ctx, 7, a3);
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {copy});
        pool = g.ld32(frame.at(0xC));
    }
    return ret(ctx, list);
}
