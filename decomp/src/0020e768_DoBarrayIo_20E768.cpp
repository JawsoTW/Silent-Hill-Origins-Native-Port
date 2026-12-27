// 0x20E768 DoBarrayIo(cinfo, ptr, writing): libjpeg jmemmgr do_barray_io. The array's rows in memory ({+0 mem_buffer, +4
// rows_in_array, +8 blocksperrow, +0x10 rows_in_mem, +0x14 rowsperchunk, +0x18 cur_start_row, +0x1C first_undef_row,
// +0x30 backing store {+0 read, +4 write}}) go to or come from the backing store chunk by chunk, each chunk cut to
// the rows defined and in the array, stopping at the first empty one. Byte counts and offsets are 64-bit (longs,
// muldi3_1F9390), the row size is blocksperrow * 128. Returns what the game leaves in v0.
#include "ps2x_decomp.h"
#include "ps2x_br64_10804.h" // port 10804

PS2X_DECOMP(0x20E768, DoBarrayIo, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), ptr = arg(ctx, 1), writing = arg(ctx, 2);
    const Frame frame(ctx, 0x80);
    const int saves[7][2] = {{16, 0x70}, {18, 0x50}, {19, 0x40}, {20, 0x30}, {22, 0x10}, {17, 0x60}, {21, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const auto muldi3 = [&](int64_t a, int64_t b) {
        setReg64(ctx, 4, static_cast<uint64_t>(a));
        setReg64(ctx, 5, static_cast<uint64_t>(b));
        call(rdram, ctx, runtime, 0x1F9390u, {});
        return static_cast<int64_t>(reg64(ctx, 2));
    };
    const auto u = [&](uint32_t off) { return static_cast<int64_t>(g.ld32(ptr + off)); }; // lwu

    const int64_t bytesPerRow = u(8u) << 7;
    int64_t offset = muldi3(u(0x18u), bytesPerRow);
    uint64_t result = static_cast<uint64_t>(offset);
    if (g.ld32(ptr + 0x10u) != 0)
    {
        int64_t i = 0;
        do
        {
            int64_t rows = u(0x10u) - i;
            if (u(0x14u) < rows)
                rows = u(0x14u);
            const int64_t thisRow = u(0x18u) + i;
            int64_t left = u(0x1Cu) - thisRow;
            if (rows < left)
                left = rows;
            rows = u(4u) - thisRow;
            result = left < rows ? 1u : 0u;
            if (left < rows)
                rows = left;
            // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) blez tests the low 32 bits of the 64-bit row count.
            if (br64(rows) <= 0)
                break;
            setReg64(ctx, 6, static_cast<uint64_t>(rows));
            const int64_t bytes = muldi3(rows, bytesPerRow);
            const uint32_t buffer = g.ld32(g.ld32(ptr) + static_cast<uint32_t>(static_cast<int32_t>(i)) * 4u);
            const uint32_t fn = g.ld32(ptr + (writing != 0 ? 0x34u : 0x30u));
            setReg(ctx, 9, fn);
            setReg64(ctx, 7, static_cast<uint64_t>(offset));
            setReg64(ctx, 8, static_cast<uint64_t>(bytes));
            call(rdram, ctx, runtime, fn, {cinfo, ptr + 0x30u, buffer});
            offset += bytes;
            i += u(0x14u);
            result = i < u(0x10u) ? 1u : 0u;
        } while (i < u(0x10u));
    }
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
