// 0x20E2E8 RealizeVirtArrays(cinfo): libjpeg jmemmgr realize_virt_arrays. Sums the least and the most space the
// unrealized virtual sample arrays (mem +0x50) and block arrays (mem +0x54, 128-byte blocks) need (64-bit
// products), asks jpeg_mem_available (0x20F468) how much there is, and works out how many minimum heights fit
// (__divdi3 0x328AE0; 1000000000 when everything fits). Each array then keeps all its rows in memory, or that many
// heights with a backing store opened (0x20F470), and gets its buffer (alloc_sarray 0x20DE80 / alloc_barray
// 0x20E0B0). Array: +0 buffer, +4 rows, +8 width, +0xC maxaccess, +0x10 rows in memory, +0x14 rows per chunk,
// +0x18 / +0x1C start and first undefined row, +0x24 dirty, +0x28 backing store open, +0x2C next, +0x30 store info.
#include "ps2x_decomp.h"
#include "ps2x_br64_10804.h" // port 10804

PS2X_DECOMP(0x20E2E8, RealizeVirtArrays, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64);
    const Frame frame(ctx, 0x80);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[22], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t memmgr = g.ld32(cinfo + 4u);
    uint64_t v0 = reg64(ctx, 2); // what the game leaves in v0, followed to the end
    // multu: the 64-bit product of the low words, hi:lo as the game reassembles it
    const auto multu = [&](uint32_t a, uint32_t b) {
        const uint64_t p = static_cast<uint64_t>(a) * b;
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(p >> 32));
        return p;
    };

    int64_t spacePerMinheight = 0, maximumSpace = 0;
    for (uint32_t list = 0; list < 2; ++list) // sarrays, then barrays (sizes * 128)
    {
        const uint32_t shift = list ? 7u : 0u;
        for (uint32_t a = g.ld32(memmgr + 0x50u + list * 4u); a != 0; a = g.ld32(a + 0x2Cu))
        {
            if (g.ld32(a) != 0)
            {
                v0 = sext(g.ld32(a));
                continue;
            }
            const uint32_t width = g.ld32(a + 8u);
            const uint64_t least = multu(g.ld32(a + 0xCu), width) << shift;
            spacePerMinheight += static_cast<int64_t>(least);
            maximumSpace += static_cast<int64_t>(multu(g.ld32(a + 4u), width) << shift);
            v0 = least;
        }
    }
    // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) blez on the 64-bit space looks at its low 32 bits
    if (br64(spacePerMinheight) <= 0)
    {
        setReg64(ctx, 2, v0);
        return retVoid(ctx);
    }

    setReg64(ctx, 4, cinfo64);
    setReg64(ctx, 5, static_cast<uint64_t>(spacePerMinheight));
    setReg64(ctx, 6, static_cast<uint64_t>(maximumSpace));
    setReg64(ctx, 7, g.ld64(memmgr + 0x58u));
    call(rdram, ctx, runtime, 0x20F468u, {}); // jpeg_mem_available
    const int64_t avail = static_cast<int64_t>(reg64(ctx, 2));
    int64_t maxMinheights = 1000000000;
    v0 = 0;
    if (avail < maximumSpace)
    {
        setReg64(ctx, 4, static_cast<uint64_t>(avail));
        setReg64(ctx, 5, static_cast<uint64_t>(spacePerMinheight));
        call(rdram, ctx, runtime, 0x328AE0u, {}); // __divdi3
        maxMinheights = static_cast<int64_t>(reg64(ctx, 2));
        v0 = 0 < maxMinheights ? 1u : 0u;
        if (v0 == 0)
            maxMinheights = 1;
    }

    for (uint32_t list = 0; list < 2; ++list)
    {
        const uint32_t shift = list ? 7u : 0u;
        for (uint32_t a = g.ld32(memmgr + 0x50u + list * 4u); a != 0; a = g.ld32(a + 0x2Cu))
        {
            if (g.ld32(a) != 0)
            {
                v0 = sext(g.ld32(a));
                continue;
            }
            const uint64_t maxaccess = g.ld32(a + 0xCu);
            const uint32_t rows = g.ld32(a + 4u);
            setReg64(ctx, 4, static_cast<uint64_t>(rows) - 1u);
            setReg64(ctx, 5, maxaccess);
            call(rdram, ctx, runtime, 0x328AE0u, {}); // __divdi3
            const int64_t minheights = static_cast<int64_t>(reg64(ctx, 2) + 1u);
            if (!(maxMinheights < minheights))
                g.st32(a + 0x10u, rows);
            else
            {
                setReg64(ctx, 4, static_cast<uint64_t>(maxMinheights));
                setReg64(ctx, 5, maxaccess);
                call(rdram, ctx, runtime, 0x1F9390u, {}); // muldi3
                g.st32(a + 0x10u, static_cast<uint32_t>(reg64(ctx, 2)));
                const uint64_t size = multu(rows, g.ld32(a + 8u)) << shift;
                setReg64(ctx, 4, cinfo64);
                setReg(ctx, 5, a + 0x30u);
                setReg64(ctx, 6, size);
                call(rdram, ctx, runtime, 0x20F470u, {}); // jpeg_open_backing_store
                g.st32(a + 0x28u, 1);
            }
            setReg64(ctx, 4, cinfo64);
            setReg(ctx, 5, 1);
            setReg(ctx, 6, g.ld32(a + 8u));
            setReg(ctx, 7, g.ld32(a + 0x10u));
            call(rdram, ctx, runtime, list ? 0x20E0B0u : 0x20DE80u, {}); // alloc_barray / alloc_sarray
            g.st32(a, static_cast<uint32_t>(reg64(ctx, 2)));
            const uint32_t perChunk = g.ld32(memmgr + 0x60u);
            g.st32(a + 0x18u, 0);
            g.st32(a + 0x14u, perChunk);
            g.st32(a + 0x1Cu, 0);
            g.st32(a + 0x24u, 0);
            v0 = sext(perChunk);
        }
    }
    setReg64(ctx, 2, v0);
    retVoid(ctx);
}
