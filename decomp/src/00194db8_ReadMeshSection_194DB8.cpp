// 0x194DB8 ReadMeshSection(stream, size): reads one section of size bytes into a fresh 0x2C-byte record
// (0x2023C0 (0x2C, 2), cleared): two header words (skipped into the stack), the vertex count at +0, 8 bytes
// skipped (StreamSkip24D880), the vertices (0x30 bytes each) into memory from the allocator at [0x7310D0] (+4).
// When at least 13 bytes are left after that, also two 12-byte vectors (+8, +0x14), two 16-bit sizes (+0x20,
// +0x22), a count, a w * h grid of 16-bit values (+0x24) and count 16-bit values (+0x28), each padded to an even
// count. [0x6F81C0] says whether the extra part was there. Answers the record; leaves lo / hi from the last mult.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x194DB8, ReadMeshSection, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t size = arg(ctx, 1);
    const Frame frame(ctx, 0xA0);
    const uint32_t sp = frame.at(0);
    const int saves[9][2] = {{17, 0x80}, {20, 0x50}, {16, 0x90}, {19, 0x60}, {22, 0x30}, {23, 0x20}, {18, 0x70},
                             {21, 0x40}, {31, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto mult = [&](uint32_t a, uint32_t b) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    const auto callWith = [&](uint32_t fn, uint64_t a0, uint64_t a1, uint64_t a2) {
        setReg64(ctx, 4, a0);
        setReg64(ctx, 5, a1);
        setReg64(ctx, 6, a2);
        call(rdram, ctx, runtime, fn, {});
        return static_cast<uint32_t>(reg64(ctx, 2));
    };
    constexpr uint32_t kRead = 0x24D518u, kAllocAt = 0x730FC8u + 0x108u, kExtra = 0x6F81C0u;
    const auto read = [&](uint32_t to, uint32_t n) { callWith(kRead, stream, sext(to), sext(n)); };
    const auto alloc = [&](uint32_t n) {
        setReg(ctx, 5, 0u);
        setReg64(ctx, 4, sext(n));
        call(rdram, ctx, runtime, g.ld32(kAllocAt), {});
        return static_cast<uint32_t>(reg64(ctx, 2));
    };

    read(sp + 4u, 4u);
    read(sp + 8u, 4u);
    setReg(ctx, 5, 2u);
    setReg(ctx, 4, 0x2Cu);
    call(rdram, ctx, runtime, 0x2023C0u, {});
    const uint32_t record = static_cast<uint32_t>(reg64(ctx, 2));
    callWith(0x3124F4u, sext(record), 0u, 0x2Cu); // memset
    read(record, 4u);
    callWith(0x24D880u, stream, 8u, reg64(ctx, 6)); // StreamSkip24D880
    const uint32_t vertexBytes = mult(g.ld32(record), 0x30u);
    const uint32_t left = size - 0x14u - vertexBytes;
    const uint32_t vertices = alloc(vertexBytes);
    g.st32(record + 4u, vertices);
    read(vertices, vertexBytes);
    uint32_t extra = 0;
    if (!(static_cast<int32_t>(left) < 0xD))
    {
        extra = 1;
        read(record + 8u, 0xCu);
        read(record + 0x14u, 0xCu);
        read(record + 0x20u, 2u);
        read(record + 0x22u, 2u);
        read(sp + 0xCu, 4u);
        const uint32_t cells = mult(g.ld16(record + 0x20u), g.ld16(record + 0x22u));
        const uint32_t count = g.ld32(sp + 0xCu), countEven = count + (count & 1u);
        const uint32_t cellsEven = cells + (cells & 1u);
        const uint32_t grid = alloc(cells << 1);
        g.st32(record + 0x24u, grid);
        read(grid, cells << 1);
        if (cells < cellsEven)
            read(sp, 2u);
        const uint32_t valueBytes = g.ld32(sp + 0xCu) << 1;
        const uint32_t values = alloc(valueBytes);
        g.st32(record + 0x28u, values);
        read(values, valueBytes);
        if (g.ld32(sp + 0xCu) < countEven)
            read(sp + 2u, 2u);
    }
    g.st32(kExtra, extra);

    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    ret(ctx, record);
}
