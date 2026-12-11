// 0x1F4510 SaveNode(node, &cursor, &space, flags): writes a settings tree node and, depth first, all its children at
// *cursor, moving the cursor on and lowering *space by what it wrote. A node is an 8-byte header {id, size rounded
// up to 4 (16 bits) | child count & 0xFFF << 16 | type << 28} built on the stack, then size-rounded-up bytes of its
// value buffer (+0x18), then with flags bit 0 the string at 0x6A2800 as {length + 4 rounded down to 4, that many
// bytes}. 0x1D7F70 = memcpy(dst, src, n). Returns what the last call or store leaves.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F4510, SaveNode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0), cursor = arg(ctx, 1), space = arg(ctx, 2);
    const uint32_t flags = arg(ctx, 3) & 0xFFFFu;
    constexpr uint32_t kName = 0x6A2800u;
    Frame frame(ctx, 0x90);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    for (int s = 0; s < 6; ++s)
        std::memcpy(mem(rdram, frame.at(0x80 - 0x10 * s)), &ctx->r[16 + s], 16); // s0..s5, all 128 bits (sq)
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const auto copy = [&](uint32_t src, uint32_t n) {
        call(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(cursor), src, n}); // memcpy
        g.st32(cursor, g.ld32(cursor) + n);
        const uint32_t left = g.ld32(space) - n;
        g.st32(space, left);
        return left;
    };

    // the header: the first word is written, then the second built over what the stack held
    const uint32_t header = frame.at(0);
    g.st32(header, g.ld32(node + 0x10u));
    const uint64_t type = g.ld32(node + 0x14u);
    uint64_t word = (g.ld64(header) & 0x0FFFFFFFFFFFFFFFull) | (type << 60);
    g.st64(header, word);
    g.st16(header + 4u, static_cast<uint16_t>((g.ld16(node + 0x1Cu) + 3u) & ~3u));
    const uint64_t count = g.ld32(node) & 0xFFFu;
    word = (g.ld64(header) & 0xF000FFFFFFFFFFFFull) | (count << 48);
    g.st64(header, word);
    setReg64(ctx, 8, count << 48);
    setReg64(ctx, 9, 0x0FFFFFFFFFFFFFFFull);
    setReg64(ctx, 10, 0xF000FFFFFFFFFFFFull);
    uint32_t result = copy(header, 8);
    const uint32_t size = g.ld16(header + 4u);
    result = copy(g.ld32(node + 0x18u), size);
    if (flags & 1u)
    {
        const uint32_t lengthWord = frame.at(0x10);
        g.st32(lengthWord, 0);
        const uint32_t length = call(rdram, ctx, runtime, 0x312AE0u, {kName}); // strlen
        g.st32(lengthWord, (length + 4u) & ~3u);
        copy(lengthWord, 4);
        result = copy(kName, g.ld32(lengthWord));
    }
    for (uint32_t link = g.ld32(node + 4u); link != 0; link = g.ld32(link + 4u))
        result = call(rdram, ctx, runtime, 0x1F4510u, {g.ld32(link), cursor, space, flags});
    ret(ctx, result);
}
