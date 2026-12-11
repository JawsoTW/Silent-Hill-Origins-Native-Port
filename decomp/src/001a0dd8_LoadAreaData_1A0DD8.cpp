// 0x1A0DD8 LoadAreaData_1A0DD8(stream): reads a data file through 0x24D518(stream, to, size). After a 4-byte word it
// makes a 0x10-byte header (0x2023C0) and reads its first count (+0). For each of that many 0x98-byte records
// (allocated by 0x202490(n * 0x98, 2), at +0x8) it reads the first 0x80 bytes, then the six arrays the record counts
// (counts at +0x68 .. +0x7C, arrays at +0x80 .. +0x94, items of 0x28, 0xDC, 0x40, 0xC, 0x14 and 0x140 bytes) one item
// at a time. Then the second count (+4) of 0x3C-byte records (at +0xC), each read as 0x38 bytes followed by its
// array of 0x24-byte items (count +0x34, array +0x38). Returns the header.
// The function list runs this entry on into the next functions; only this first function is written here.
// count at rec + countAt, items of itemSize bytes into a new array at rec + arrayAt
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A0DD8, LoadAreaData_1A0DD8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0);
    Frame f(ctx, 0xA0);
    {
        uint64_t q[16];
        std::memcpy(q, &ctx->r[16], 128);
        const uint32_t slots[8] = {0x90u, 0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s7
        for (uint32_t k = 0; k < 8; ++k)
        {
            g.st64(f.at(slots[k]), q[2 * k]);
            g.st64(f.at(slots[k] + 8u), q[2 * k + 1]);
        }
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    auto read = [&](uint32_t to, uint32_t size) { call(rdram, ctx, runtime, 0x24D518u, {stream, to, size}); };
    auto readArray = [&](uint32_t rec, uint32_t countAt, uint32_t arrayAt, uint32_t itemSize)
    {
        const int32_t n = static_cast<int32_t>(g.ld32(rec + countAt));
        if (n <= 0)
            return;
        g.st32(rec + arrayAt, call(rdram, ctx, runtime, 0x202490u, {static_cast<uint32_t>(n) * itemSize, 2}));
        for (int32_t j = 0; j < static_cast<int32_t>(g.ld32(rec + countAt)); ++j)
            read(g.ld32(rec + arrayAt) + static_cast<uint32_t>(j) * itemSize, itemSize);
    };
    g.st32(f.at(0x0u), 0);
    read(f.at(0x0u), 4);
    const uint32_t header = call(rdram, ctx, runtime, 0x2023C0u, {0x10u, 2});
    read(header + 0x0u, 4);
    if (const int32_t n = static_cast<int32_t>(g.ld32(header + 0x0u)); n > 0)
    {
        g.st32(header + 0x8u, call(rdram, ctx, runtime, 0x202490u, {static_cast<uint32_t>(n) * 0x98u, 2}));
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(header + 0x0u)); ++i)
        {
            const uint32_t rec = g.ld32(header + 0x8u) + static_cast<uint32_t>(i) * 0x98u;
            read(rec, 0x80u);
            readArray(rec, 0x68u, 0x80u, 0x28u);
            readArray(rec, 0x6Cu, 0x84u, 0xDCu);
            readArray(rec, 0x70u, 0x88u, 0x40u);
            readArray(rec, 0x74u, 0x8Cu, 0xCu);
            readArray(rec, 0x78u, 0x90u, 0x14u);
            readArray(rec, 0x7Cu, 0x94u, 0x140u);
        }
    }
    read(header + 0x4u, 4);
    if (const int32_t n = static_cast<int32_t>(g.ld32(header + 0x4u)); n > 0)
    {
        g.st32(header + 0xCu, call(rdram, ctx, runtime, 0x202490u, {static_cast<uint32_t>(n) * 0x3Cu, 2}));
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(header + 0x4u)); ++i)
        {
            const uint32_t rec = g.ld32(header + 0xCu) + static_cast<uint32_t>(i) * 0x3Cu;
            read(rec, 0x38u);
            readArray(rec, 0x34u, 0x38u, 0x24u);
        }
    }
    ret(ctx, header);
}
