// 0x217B48 ReadCollision(stream): reads a collision chunk: the magic 0x0C011B59 and version 1 (anything else, or no
// stream, is 0), then a 0x34-byte record of six counts (+0x18..+0x2C) and their arrays: 16-byte entries (+0x18
// -> +0), 8-byte (+0x1C -> +4), shorts (+0x20 -> +8, none without a count), 16-byte (+0x24 -> +0xC), 8-byte
// (+0x28 -> +0x10) and shorts (+0x2C -> +0x14), all allocated first (but +8) and read straight
// (RwStreamRead 0x24D518). Returns the record.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x217B48, ReadCollision, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));

    if (stream == 0)
        return ret(ctx, 0u);
    const auto readInt = [&](uint32_t to) { call(rdram, ctx, runtime, 0x249EF8u, {stream, to, 4u}); }; // RwStreamReadInt32
    const auto alloc = [&](uint32_t size) { return call(rdram, ctx, runtime, 0x202490u, {size, 2u}); };
    const auto read = [&](uint32_t to, uint32_t size) { call(rdram, ctx, runtime, 0x24D518u, {stream, to, size}); };
    g.st32(frame.at(0), 0u);
    readInt(frame.at(0));
    if (g.ld32(frame.at(0)) != 0x0C011B59u)
        return ret(ctx, 0u);
    g.st32(frame.at(4), 0xFFFFFFFFu);
    readInt(frame.at(4));
    if (g.ld32(frame.at(4)) != 1u)
        return ret(ctx, 0u);

    const uint32_t c = call(rdram, ctx, runtime, 0x2023C0u, {0x34u, 2u});
    for (uint32_t k = 0; k < 0x30u; k += 4u)
        g.st32(c + k, 0u);
    for (uint32_t off = 0x18u; off <= 0x2Cu; off += 4u) // the six counts
        readInt(c + off);
    g.st32(c + 4u, alloc(g.ld32(c + 0x1Cu) << 3));
    g.st32(c + 0u, alloc(g.ld32(c + 0x18u) << 4));
    g.st32(c + 0xCu, alloc(g.ld32(c + 0x24u) << 4));
    g.st32(c + 0x10u, alloc(g.ld32(c + 0x28u) << 3));
    const uint32_t shorts = alloc(g.ld32(c + 0x2Cu) << 1);
    const uint32_t n0 = g.ld32(c + 0x18u), a0 = g.ld32(c);
    g.st32(c + 0x14u, shorts);
    read(a0, n0 << 4);
    read(g.ld32(c + 4u), g.ld32(c + 0x1Cu) << 3);
    if (g.ld32(c + 0x20u) != 0)
    {
        const uint32_t p = alloc(g.ld32(c + 0x20u) << 1);
        g.st32(c + 8u, p);
        read(p, g.ld32(c + 0x20u) << 1);
    }
    else
        g.st32(c + 8u, 0u);
    read(g.ld32(c + 0xCu), g.ld32(c + 0x24u) << 4);
    read(g.ld32(c + 0x10u), g.ld32(c + 0x28u) << 3);
    read(g.ld32(c + 0x14u), g.ld32(c + 0x2Cu) << 1);
    ret(ctx, c);
}
