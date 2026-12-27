// 0x20DE80 AllocSarray(cinfo, pool, samplesPerRow, rows): libjpeg jmemmgr alloc_sarray. Works out how many rows
// fit in one large chunk (0x3B9AC9F0 / samples by the 64-bit divide 0x328AE0; error 0x46 when none), keeps it in
// the memory manager (+0x60), takes the row pointer list from AllocSmall_20DC68, then fills it chunk by chunk
// with alloc_large inline (round up to 8, pool check 0xE, jpeg_get_large 0x20F428 for size + 0x10 bytes, out of
// memory 0x36 with 3 / 4, the header linked into the pool's large list +0x48 and the total +0x58 grown).
// Returns the row pointer list.
#include "ps2x_decomp.h"
#include "ps2x_br64_10804.h" // port 10804

PS2X_DECOMP(0x20DE80, AllocSarray, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), pool = arg(ctx, 1), samples = arg(ctx, 2), rows = arg(ctx, 3);
    const Frame frame(ctx, 0xB0);
    const int saves[9][2] = {{23, 0x30}, {30, 0x20}, {17, 0x90}, {22, 0x40}, {16, 0xA0}, {18, 0x80}, {19, 0x70}, {20, 0x60}, {21, 0x50}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));

    const auto errorExit = [&](uint32_t a1) {
        setReg(ctx, 5, a1);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo});
    };
    const auto error = [&](uint32_t code) {
        g.st32(g.ld32(cinfo) + 0x14u, code);
        setReg(ctx, 3, code);
        errorExit(g.ld32(cinfo));
    };
    const auto outOfMemory = [&](uint32_t which) {
        g.st32(g.ld32(cinfo) + 0x14u, 0x36u); // JERR_OUT_OF_MEMORY
        g.st32(g.ld32(cinfo) + 0x18u, which);
        errorExit(0x36u);
    };

    // rows per chunk: (MAX_ALLOC_CHUNK - header) / samples, as 64-bit values
    setReg(ctx, 4, 0x3B9AC9F0u);
    setReg64(ctx, 5, static_cast<uint64_t>(samples));
    call(rdram, ctx, runtime, 0x328AE0u, {});
    const int64_t fit = static_cast<int64_t>(reg64(ctx, 2));
    const uint32_t memm = g.ld32(cinfo + 4u);
    // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) bgtz tests only the low 32 bits of the 64-bit quotient
    if (br64(fit) <= 0)
        error(0x46u); // JERR_WIDTH_OVERFLOW
    uint32_t perChunk = fit < static_cast<int64_t>(static_cast<uint64_t>(rows)) ? static_cast<uint32_t>(fit) : rows;
    g.st32(memm + 0x60u, perChunk); // last_rowsperchunk
    const uint32_t result = call(rdram, ctx, runtime, 0x20DC68u, {cinfo, pool, rows << 2}); // AllocSmall_20DC68
    g.st32(frame.at(0), result);
    g.st32(frame.at(4), pool << 2);

    uint32_t row = 0;
    if (rows != 0)
    {
        do
        {
            if (!(perChunk < rows - row))
                perChunk = rows - row;
            // alloc_large(cinfo, pool, perChunk * samples)
            const int64_t product = static_cast<int64_t>(static_cast<int32_t>(perChunk)) * static_cast<int32_t>(samples);
            ctx->lo = sext(static_cast<uint32_t>(product));
            ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
            uint32_t size = static_cast<uint32_t>(product);
            const uint32_t mgr = g.ld32(cinfo + 4u);
            if (0x3B9AC9F0u < size)
                outOfMemory(3u);
            if ((size & 7u) != 0)
                size = size + 8u - (size & 7u);
            if (pool >= 2u)
            {
                g.st32(g.ld32(cinfo) + 0x14u, 0xEu); // JERR_BAD_POOL_ID
                g.st32(g.ld32(cinfo) + 0x18u, pool);
                setReg(ctx, 3, 0xEu);
                errorExit(g.ld32(cinfo));
            }
            const uint32_t hdr = call(rdram, ctx, runtime, 0x20F428u, {cinfo, size + 0x10u}); // jpeg_get_large
            if (hdr == 0)
                outOfMemory(4u);
            g.st64(mgr + 0x58u, g.ld64(mgr + 0x58u) + 0x10u + static_cast<uint64_t>(size)); // total_space_allocated
            const uint32_t list = mgr + 0x48u + (pool << 2);
            g.st32(hdr + 4u, size);
            g.st32(hdr, g.ld32(list));
            g.st32(hdr + 8u, 0u);
            g.st32(list, hdr);
            uint32_t work = hdr + 0x10u;
            for (uint32_t n = perChunk; n != 0; --n)
            {
                g.st32(result + row * 4u, work);
                ++row;
                work += samples;
            }
        } while (row < rows);
    }
    ret(ctx, g.ld32(frame.at(0)));
}
