// 0x2D1870 PackCollisionMesh(object, out): packs the object's collision mesh (object +0x40) into one block of words
// from the game's alloc hook (*(0x730FC8 +0x108)(4 * (2 * (verts + 1) + 5 * edges + 0x26 + planes), 0x30900),
// verts = mesh +0x1C, edges +0x78, planes +0x7C; *out = the block):
//   0x26 header words: 0x10000001, mesh +0x10, whether object +0x44 is 0x2D26B0, mesh +0..+8, +0x1C, +0x2C, the
//   halfwords +0x30 / +0x32 / +0x34 (signed) and +0x36, then mesh +0x3C..+0x48, +0x50..+0x58, +0x60..+0x68,
//   +0x70..+0x84, +0x88..+0x90, +0x94..+0x9C and +0xA0..+0xAC;
//   verts + 1 words copied from mesh +0x18; as many word offsets from mesh +0x14 turned into indexes
//   ((p - mesh +0x20) / 12); per edge (12 bytes from mesh +0x20) its three signed halfwords, the fourth and
//   (word +8 - mesh +0x24) / 4; per plane (words from mesh +0x24) (p - mesh +0xC) / 48.
// The divisions are the game's multiply-by-inverse (0xAAAAAAAB) and arithmetic shifts. Returns the word count.
// (The copy loops are unrolled by four in the game; a count with the top bit set would run on, as in the game.)
// 0x50-byte frame: ra +0, s3 +0x10, s2 +0x20, s1 +0x30, s0 +0x40.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2D1870, PackCollisionMesh, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t object = reg(ctx, 4), out = reg(ctx, 5);
    Frame f(ctx, 0x50);
    const uint32_t sp = f.at(0);
    uint64_t saved[8]; // s0-s3
    std::memcpy(saved, &ctx->r[16], 8 * sizeof(uint64_t));
    const int slotOf[4] = {0x40, 0x30, 0x20, 0x10}; // s0..s3
    for (int i = 0; i < 4; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    const uint32_t mesh = g.ld32(object + 0x40u);
    const uint32_t edges = g.ld32(mesh + 0x78u), planes = g.ld32(mesh + 0x7Cu);
    const uint32_t verts = g.ld32(mesh + 0x1Cu) + 1u;
    setReg(ctx, 5, 0x30900u);
    setReg(ctx, 6, edges);
    setReg(ctx, 7, planes);
    setReg(ctx, 4, ((verts * 2u + (edges * 5u + 0x26u)) + planes) << 2);
    call(rdram, ctx, runtime, g.ld32(0x730FC8u + 0x108u));
    const uint32_t block = reg(ctx, 2);
    // the header
    g.st32(block, 0x10000001u);
    g.st32(block + 4u, g.ld32(mesh + 0x10u));
    g.st32(block + 8u, g.ld32(object + 0x44u) == 0x2D26B0u ? 1u : 0u);
    const auto copy = [&](uint32_t to, uint32_t from, uint32_t words) {
        for (uint32_t w = 0; w < words; ++w)
            g.st32(block + to + w * 4u, g.ld32(mesh + from + w * 4u));
    };
    copy(0xC, 0x0, 3);
    g.st32(block + 0x18u, g.ld32(mesh + 0x1Cu));
    g.st32(block + 0x1Cu, g.ld32(mesh + 0x2Cu));
    g.st32(block + 0x20u, static_cast<uint32_t>(static_cast<int16_t>(g.ld16(mesh + 0x30u))));
    g.st32(block + 0x24u, static_cast<uint32_t>(static_cast<int16_t>(g.ld16(mesh + 0x32u))));
    const uint32_t h36 = g.ld16(mesh + 0x36u);
    g.st32(block + 0x2Cu, h36);
    g.st32(block + 0x28u, static_cast<uint32_t>(static_cast<int16_t>(g.ld16(mesh + 0x34u))));
    copy(0x30, 0x3C, 4);
    copy(0x40, 0x50, 3);
    copy(0x4C, 0x60, 3);
    copy(0x58, 0x70, 6);
    copy(0x70, 0x88, 3);
    copy(0x7C, 0x94, 3);
    copy(0x88, 0xA0, 4);
    uint32_t at = 0x26; // words written
    const auto put = [&](uint32_t v) { g.st32(block + at * 4u, v); ++at; };
    // count words through the game's unrolled loop (exactly count for a count below 0x80000000)
    const auto unrolled = [&](uint32_t count, const auto &body) {
        uint32_t k = 0;
        if (static_cast<int32_t>(count) <= 0)
            body(k++);
        else
            for (uint32_t r = count & 3u; r != 0; --r)
                body(k++);
        if (static_cast<int32_t>(count) > 0 && (count & 3u) == 0)
            for (int q = 0; q < 4; ++q)
                body(k++);
        while (k < count)
            for (int q = 0; q < 4; ++q)
                body(k++);
    };
    if (verts != 0)
    {
        const uint32_t from = g.ld32(mesh + 0x18u);
        unrolled(verts, [&](uint32_t k) { put(g.ld32(from + k * 4u)); });
        const uint32_t offsets = g.ld32(mesh + 0x14u), base = g.ld32(mesh + 0x20u);
        unrolled(verts, [&](uint32_t k) {
            put(static_cast<uint32_t>(static_cast<int32_t>((g.ld32(offsets + k * 4u) - base) * 0xAAAAAAABu) >> 2));
        });
    }
    if (g.ld32(mesh + 0x78u) != 0)
    {
        const uint32_t base = g.ld32(mesh + 0x24u);
        uint32_t edge = g.ld32(mesh + 0x20u);
        for (uint32_t k = 0; k == 0 || k < g.ld32(mesh + 0x78u); ++k, edge += 12u)
        {
            put(static_cast<uint32_t>(static_cast<int16_t>(g.ld16(edge))));
            put(static_cast<uint32_t>(static_cast<int16_t>(g.ld16(edge + 2u))));
            put(static_cast<uint32_t>(static_cast<int16_t>(g.ld16(edge + 4u))));
            put(g.ld16(edge + 6u));
            put(static_cast<uint32_t>(static_cast<int32_t>(g.ld32(edge + 8u) - base) >> 2));
        }
    }
    if (g.ld32(mesh + 0x7Cu) != 0)
    {
        const uint32_t base = g.ld32(mesh + 0xCu);
        uint32_t plane = g.ld32(mesh + 0x24u);
        for (uint32_t k = 0; k == 0 || k < g.ld32(mesh + 0x7Cu); ++k, plane += 4u)
            put(static_cast<uint32_t>(static_cast<int32_t>((g.ld32(plane) - base) * 0xAAAAAAABu) >> 5));
    }
    g.st32(out, block);
    std::memcpy(&ctx->r[16], saved, 8 * sizeof(uint64_t));
    setReg64(ctx, 31, ra);
    setReg(ctx, 2, at);
    retVoid(ctx);
}
