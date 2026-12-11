// 0x2466F0 UploadClut2466F0(owner) (queues a texture's palette upload): returns 0 unless the owner's record (owner +
// *(0x6B416C)) has a slot (+0x58), the owner has a palette (+0x21 bit 0x40) and the record wants one (+0x36 bit 0).
// The DMA chain gets room (0x22FA28(0, record +0x2C / 16 + 8)), then at *(0x6B4160) go: the last 64-byte transfer
// header of the owner's list (owner +0x24: count at +0, headers from +0x10), its third quad's address word moved by
// the slot's address (rounded down to 64) << 26, then the 5 quads at that header's +4 pointer, then the palette
// itself (owner +8): 2 quads when the record's size less 0x50 is under 0x40, else that size in 64-byte steps
// (a size that is not a multiple of 0x40 never ends, in the game too). Three closing quads (GIF tag 0x10000002 /
// 0x5000000200000000, TEXFLUSH-style A+D 0x1000000000008001 / 0xE, a 0x7F end) follow and the pointer is kept.
// When the owner is the ring's current one (0x5C1180 +0x24) and its slot is the ring's marked entry (+0x30 while +0x28
// is set, else +0x2C), the GS is told to wait (0x22EF58(0x80000000, 3)) and TEX0 (record +8 / +0xC, register 6, or
// 7 when +0x28 is set) is queued at *(0x6B412C) behind an A+D tag. Returns 1.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x2466F0, UploadClut2466F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    static const uint32_t kAt[4] = {0x40, 0x30, 0x20, 0x10}; // s0-s3
    for (int i = 0; i < 4; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        for (int i = 0; i < 4; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
        ret(ctx, v0);
    };
    struct Quad { uint64_t lo, hi; };
    auto lq = [&](uint32_t a) { return Quad{ld<uint64_t>(rdram, a & ~15u), ld<uint64_t>(rdram, (a & ~15u) + 8u)}; };
    auto sq = [&](uint32_t a, Quad q) { st<uint64_t>(rdram, a & ~15u, q.lo); st<uint64_t>(rdram, (a & ~15u) + 8u, q.hi); };

    const uint64_t owner64 = reg64(ctx, 4);
    const uint32_t owner = static_cast<uint32_t>(owner64);
    const uint32_t record = owner + g.ld32(0x6B416Cu);
    if (g.ld32(record + 0x58u) == 0 || (g.ld8(owner + 0x21u) & 0x40u) == 0 || (g.ld8(record + 0x36u) & 1u) == 0)
        return finish(0);

    const uint32_t list = g.ld32(owner + 0x24u);
    uint32_t from = list + 0x10u + ((g.ld32(list) - 1u) << 6); // the last header
    call(rdram, ctx, runtime, 0x22FA28u, {0u, (g.ld32(record + 0x2Cu) >> 4) + 8u});
    const uint64_t moved = static_cast<uint64_t>(g.ld32(g.ld32(record + 0x58u) + 4u) & 0xFFFFFFC0u) << 26;
    uint32_t to = g.ld32(0x6B4160u);
    auto put = [&](Quad q) { sq(to, q); to += 0x10u; };
    put(lq(from));
    from += 0x10u;
    put(lq(from));
    from += 0x10u;
    put(Quad{ld<uint64_t>(rdram, from) + moved, ld<uint64_t>(rdram, from + 8u)});
    from += 0x10u;
    put(lq(from));
    uint32_t left = g.ld32(record + 0x2Cu);
    uint32_t data = g.ld32(from + 4u);
    for (int i = 0; i < 4; ++i, data += 0x10u)
        put(lq(data));
    put(lq(data)); // the fifth quad (+0x40)
    left -= 0x50u;
    uint32_t palette = g.ld32(owner + 8u);
    if (left < 0x40u)
    {
        const Quad b = lq(palette + 0x10u), a = lq(palette);
        put(a);
        put(b);
    }
    else
    {
        while (left != 0)
        {
            const Quad a = lq(palette), b = lq(palette + 0x10u), c = lq(palette + 0x20u), d = lq(palette + 0x30u);
            palette += 0x40u;
            put(a);
            put(b);
            put(c);
            put(d);
            left -= 0x40u;
        }
    }
    put(Quad{0x10000002u, 0x5000000200000000ull});
    put(Quad{0x1000000000008001ull, 0xEu});
    put(Quad{0u, 0x7Fu});
    g.st32(0x6B4160u, to);

    const uint32_t ring = 0x5C1180u;
    if (sext(g.ld32(ring + 0x24u)) != owner64) // bne on the whole registers
        return finish(1);
    const uint32_t base = g.ld32(ring + 0x14u);
    const uint32_t slot = g.ld32(record + 0x58u);
    const uint32_t marked = g.ld32(ring + 0x28u) != 0 ? g.ld32(ring + 0x30u) : g.ld32(ring + 0x2Cu);
    if (slot != base + marked * 12u)
        return finish(1);
    setReg(ctx, 6, to); // a2 / a3 as the game leaves them
    setReg(ctx, 7, left);
    call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, 3u});
    uint32_t q = g.ld32(0x6B412Cu);
    sq(q, Quad{0x1000000000008002ull, 0xEu});
    q += 0x10u;
    g.st32(0x6B412Cu, q);
    sq(q, Quad{0u, 0x3Fu});
    g.st32(0x6B412Cu, q + 0x10u);
    const uint64_t tex0 = static_cast<uint64_t>(g.ld32(record + 8u)) | (static_cast<uint64_t>(g.ld32(record + 0xCu)) << 32);
    sq(q + 0x10u, Quad{tex0, g.ld32(ring + 0x28u) != 0 ? 7u : 6u});
    g.st32(0x6B412Cu, q + 0x20u);
    finish(1);
}
