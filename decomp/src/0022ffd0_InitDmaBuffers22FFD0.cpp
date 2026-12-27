// 0x22FFD0 InitDmaBuffers() (sets up the render DMA buffers): without a buffer yet (gp - 0x7BF8) one of the
// requested size (gp - 0x7BF4, default 1 MB) + 0x80 is allocated (0x7310D0, hint 0x40411; NULL returns 0) and the
// size word cleared (the buffer is then ours). The buffer is aligned to 0x80 and the DMA hardware set up
// (0x22FC60); if that fails our own buffer is freed (0x7310D4) and 0 returned. The first 0x800 bytes (gp - 0x7C04)
// become the fixed packet: cleared, a GIF tag at +0x70, DMA tags at +0x200 / +0x210 / +0x3F0 and 0x7F-tag ends from
// +0x400; after them come two half buffers (rest less 4 per entry of gp - 0x7BFA, halved and rounded to 0x80) whose
// pointers and cursors go to 0x6B3EC0..0x6B3F12. Four DMA chain heads at 0x703670..0x7036A0 point at the packet, the
// data cache over it is written back (0x321B90), and the remaining state (0x6B3EA8..0x6B4164) reset. Returns 1.
#include "ps2x_decomp.h"
#include "ps2x_pkt_12408.h" // port 12408
#include <cstring>

PS2X_DECOMP(0x22FFD0, InitDmaBuffers, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    static const uint32_t kAt[3] = {0x30, 0x20, 0x10}; // s0-s2
    for (int i = 0; i < 3; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        for (int i = 0; i < 3; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
        ret(ctx, v0);
    };
    auto sq = [&](uint32_t a, uint64_t lo, uint64_t hi) { st<uint64_t>(rdram, a & ~15u, lo); st<uint64_t>(rdram, (a & ~15u) + 8u, hi); };
    const uint32_t gp = reg(ctx, 28);
    const uint32_t bufferAt = gp - 0x7BF8u, sizeAt = gp - 0x7BF4u, packetAt = gp - 0x7C04u;

    uint32_t size = g.ld32(sizeAt) != 0 ? g.ld32(sizeAt) : 0x100000u;
    if (g.ld32(bufferAt) == 0)
    {
        const uint32_t buffer = call(rdram, ctx, runtime, g.ld32(0x7310D0u), {size + 0x80u, 0x40411u});
        g.st32(bufferAt, buffer);
        if (buffer == 0)
            return finish(0);
        g.st32(sizeAt, 0);
    }
    uint32_t base = (g.ld32(bufferAt) + 0x7Fu) & 0xFFFFFF80u;
    if (call(rdram, ctx, runtime, 0x22FC60u) == 0)
    {
        if (g.ld32(sizeAt) == 0) // our own buffer
            call(rdram, ctx, runtime, g.ld32(0x7310D4u), {g.ld32(bufferAt)});
        return finish(0);
    }

    const uint32_t reserved = static_cast<uint32_t>(g.ld16(gp - 0x7BFAu)) << 2;
    g.st32(packetAt, base);
    base += 0x800u;
    size = size - 0x800u - reserved;
    g.st32(0x6B3EC0u, base);
    const uint32_t half = (size >> 1) & 0xFFFFFF80u;
    g.st8(0x6B3ECCu, 0);
    g.st16(0x6B3F10u, 0);
    const uint32_t second = base + half;
    g.st32(0x6B3EC8u, half);
    g.st32(0x6B3EC4u, second);
    g.st32(0x6B3F0Cu, second + half);
    g.st16(0x6B3F12u, 0);
    g.st32(0x6B3EE4u, base);
    g.st32(0x6B412Cu, 0);
    g.st32(0x6B3EE0u, base + 0x78u);
    g.st32(0x6B3EDCu, base + 0x80u);
    g.st32(0x6B3ED0u, second);
    g.st32(0x6B3ED8u, second);
    g.st32(0x6B4160u, 0);
    g.st32(0x6B3EE8u, 0);
    g.st32(0x6B3EF0u, 0);
    g.st32(0x6B3EF4u, 0);
    for (uint32_t i = 0; i < 0x80u; ++i) // the fixed packet cleared
        sq((i << 4) + g.ld32(packetAt), 0, 0);
    const uint64_t kTags = 0x1300000011000000ull; // two GS register descriptors (the pair used below)
    sq(g.ld32(packetAt) + 0x70u, 0x11000000u, 0x0600000000000000ull);
    sq(g.ld32(packetAt) + 0x200u, 0x06008000u, 0);
    sq(g.ld32(packetAt) + 0x210u, kTags, kTags);
    sq(g.ld32(packetAt) + 0x3F0u, 0x60000040u, 0);
    for (uint32_t i = 0x40; i < 0x80u; ++i)
        sq((i << 4) + g.ld32(packetAt), 0, 0x7Fu);
    const uint64_t packet = static_cast<uint64_t>(g.ld32(packetAt)) << 32; // lwu
    sq(0x703670u, packet | 0x30000021u, kTags);
    const uint32_t halfNow = g.ld32(0x6B3EC8u);
    sq(0x703690u, packet | 0x30000022u, kTags);
    sq(0x703680u, 0x10000000u, kTags);
    const uint32_t start = g.ld32(packetAt);
    sq(0x7036A0u, 0x10000000u, 0);
    setReg64(ctx, 6, kTags); // a2 / a3 / t0 as the game leaves them for the (faked) cache call
    setReg(ctx, 7, 0x10000000u);
    {
        const uint64_t t0[2] = {0x10000000u, 0};
        std::memcpy(&ctx->r[8], t0, 16);
    }
    call(rdram, ctx, runtime, 0x321B90u, {start, (halfNow << 1) + start + 0x7FFu});
    g.st8(0x6B3EF8u, 0);
    g.st32(0x6B3EA8u, ps2x_pkt_12408::setUpHalves(rdram, ctx, runtime)); // port 12408 (was the scratchpad 0x70000000)
    g.st32(0x6B3EACu, 0);
    g.st32(0x6B3EB0u, 0);
    g.st32(0x6B3EB4u, 0);
    g.st32(0x6B3EB8u, 0);
    g.st8(0x6B415Cu, 0);
    g.st32(0x6B4164u, 0);
    g.st8(0x6B3F08u, 0);
    finish(1);
}
