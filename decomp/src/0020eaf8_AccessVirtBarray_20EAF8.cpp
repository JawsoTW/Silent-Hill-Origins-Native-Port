// 0x20EAF8 AccessVirtBarray(cinfo, array, start, count, writable): libjpeg jmemmgr access_virt_barray. Checks
// the access (error 0x16), moves the in-memory window of the virtual array when the rows are outside it
// (writing back a dirty window and reading the new one with do_barray_io 0x20E768; error 0x45 without backing
// store), zeroes or rejects rows not yet defined, marks the window dirty when writing, and returns the address
// of the start row's pointer. Array: rows +0, rows in array +4, blocks per row +8 (rows of 0x80-byte blocks), max access +0xC, rows in
// memory +0x10, current start +0x18, first undefined row +0x1C, pre-zero +0x20, dirty +0x24, store open +0x28.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20EAF8, AccessVirtBarray, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), arr = arg(ctx, 1), start = arg(ctx, 2), count = arg(ctx, 3);
    const uint32_t writable = arg(ctx, 4);
    const uint32_t end = start + count;
    const Frame frame(ctx, 0x70);
    const int saves[6][2] = {{17, 0x50}, {18, 0x40}, {19, 0x30}, {20, 0x20}, {21, 0x10}, {16, 0x60}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const auto errorExit = [&](uint32_t code) {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, code);
        setReg(ctx, 3, code);
        setReg(ctx, 5, err);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo});
    };

    if (g.ld32(arr + 4u) < end || g.ld32(arr + 0xCu) < count || g.ld32(arr) == 0)
        errorExit(0x16u); // JERR_BAD_VIRTUAL_ACCESS

    // the window must hold start .. end
    if (start < g.ld32(arr + 0x18u) || g.ld32(arr + 0x18u) + g.ld32(arr + 0x10u) < end)
    {
        if (g.ld32(arr + 0x28u) == 0)
            errorExit(0x45u); // JERR_VIRTUAL_BUG
        if (g.ld32(arr + 0x24u) != 0)
        {
            call(rdram, ctx, runtime, 0x20E768u, {cinfo, arr, 1u}); // do_barray_io, write
            g.st32(arr + 0x24u, 0u);
        }
        if (g.ld32(arr + 0x18u) < start)
            g.st32(arr + 0x18u, start);
        else
        {
            const int64_t first = static_cast<int64_t>(end) - static_cast<int64_t>(g.ld32(arr + 0x10u));
            g.st32(arr + 0x18u, static_cast<uint32_t>(first > -1 ? first : 0));
        }
        call(rdram, ctx, runtime, 0x20E768u, {cinfo, arr, 0u}); // do_barray_io, read
    }

    uint32_t firstUndefined = g.ld32(arr + 0x1Cu);
    if (firstUndefined < end)
    {
        uint32_t undefRow;
        if (firstUndefined < start)
        {
            if (writable != 0)
                errorExit(0x16u); // writing past undefined rows
            undefRow = start;
        }
        else
            undefRow = firstUndefined;
        if (writable != 0)
            g.st32(arr + 0x1Cu, end);
        if (g.ld32(arr + 0x20u) != 0) // pre-zero the new rows
        {
            const uint32_t cur = g.ld32(arr + 0x18u);
            const uint32_t stop = end - cur;
            const uint32_t bytes = g.ld32(arr + 8u) << 7; // blocks of 64 shorts
            for (uint32_t row = undefRow - cur; row < stop; ++row)
                call(rdram, ctx, runtime, 0x212270u, {g.ld32(g.ld32(arr) + row * 4u), bytes}); // ClearBytes_212270
        }
        else if (writable == 0)
            errorExit(0x16u); // reading undefined rows
    }
    if (writable != 0)
        g.st32(arr + 0x24u, 1u);
    ret(ctx, g.ld32(arr) + (start - g.ld32(arr + 0x18u)) * 4u);
}
