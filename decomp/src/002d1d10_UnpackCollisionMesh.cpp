// 0x2D1D10 UnpackCollisionMesh(object, planes, words): builds an object's collision mesh from the word stream that
// PackCollisionMesh (0x2D1870) writes. Returns the number of words read.
//   0x2AA1C8(object, 0x6AEB90, words) first. The mesh (0xB0 bytes) comes from the alloc hook +0x114 (1, 0xB0,
//   0x30900) and goes to object +0x40, with object +0x44 = 0x2D26B0; mesh +0xC gets a cleared 0x60-byte matrix
//   (0x2B4AD0(0x60, 0x10, 0x30900), 0x3124F4(m, 0, 0x60)), +0x10 / +0x74 = 1, +0x70 = 0, +0x80 / +0x84 = -1.0f.
//   0x2B4B40(the matrix), and mesh +0xC = planes.
//   The header: word 0 goes to +0x10; with its bit 28 set word 1 replaces it and the rest of word 0 is the version.
//   Then object +0x44 = 0x2D26B0 or 0 (the next word), +0x0 (3 words), +0x1C, +0x2C, +0x30 / +0x32 / +0x34 / +0x36
//   (16 bits from each word), +0x3C (3), +0x48, +0x50 (3), +0x60 (3), +0x70, +0x74, +0x78 (edges), +0x7C (planes);
//   from version 1 also +0x80, +0x84, +0x88 (3), +0x94 (3), +0xA0 (4). A version of 2 or more stops there.
//   Arrays from the alloc hook +0x108 (size, 0x30900): +0x18 and +0x14 (+0x1C + 1 words each), +0x20 (edges * 0xC),
//   +0x24 (planes * 4), +0x28 ((+0x10 + 31) / 32 words). +0x18 gets the next words; +0x14 entries are +0x20 + word *
//   0xC; each edge (0xC) four 16-bit values and +0x24 + word * 4; each plane entry +0xC + word * 0x60. +0x38 = +0x24.
// The game copies the arrays four (the edges two) at a time; a count with its top bit set runs on, as there.
// 0x90-byte frame: ra +0, s7..s0 +0x10..+0x80.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2D1D10, UnpackCollisionMesh, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t object = reg(ctx, 4), planes = reg(ctx, 5), words = reg(ctx, 6);
    Frame f(ctx, 0x90);
    const uint32_t sp = f.at(0);
    uint64_t saved[16]; // s0-s7
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    const int slotOf[8] = {0x80, 0x70, 0x60, 0x50, 0x40, 0x30, 0x20, 0x10}; // s0..s7
    for (int i = 0; i < 8; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg(ctx, 2); };
    constexpr uint32_t kHooks = 0x730FC8u; // +0x108 alloc, +0x114 alloc (count, size, tag)
    constexpr uint32_t kHasMesh = 0x2D26B0u;
    const auto finish = [&](uint32_t result) {
        std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg(ctx, 2, result);
        retVoid(ctx);
    };

    setReg(ctx, 5, 0x6AEB90u);
    fn(0x2AA1C8u);
    setReg(ctx, 4, 1);
    setReg(ctx, 5, 0xB0u);
    setReg(ctx, 6, 0x30900u);
    const uint32_t made = fn(g.ld32(kHooks + 0x114u));
    g.st32(object + 0x40u, made);
    g.st32(object + 0x44u, kHasMesh);
    setReg(ctx, 4, 0x60u);
    setReg(ctx, 5, 0x10u);
    setReg(ctx, 6, 0x30900u);
    fn(0x2B4AD0u);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0x60u);
    g.st32(made + 0xCu, reg(ctx, 2));
    fn(0x3124F4u);
    g.st32(made + 0x74u, 1);
    g.stf(made + 0x84u, -1.0f);
    g.st32(made + 0x10u, 1);
    g.st32(made + 0x70u, 0);
    g.stf(made + 0x80u, -1.0f);
    const uint32_t mesh = g.ld32(object + 0x40u);
    setReg(ctx, 4, g.ld32(mesh + 0xCu));
    fn(0x2B4B40u);

    uint32_t at = 1; // words read
    const auto word = [&](uint32_t k) { return g.ld32(words + k * 4u); };
    const auto next = [&]() { return word(at++); };
    const auto copyWords = [&](uint32_t to, uint32_t n) { // (the game reads the first two words together)
        for (uint32_t w = 0; w < n; ++w)
            g.st32(mesh + to + w * 4u, word(at + w));
        at += n;
    };
    const uint32_t head = word(0);
    g.st32(mesh + 0xCu, planes);
    g.st32(mesh + 0x10u, head);
    uint32_t version = 0;
    if ((head & 0x10000000u) != 0)
    {
        g.st32(mesh + 0x10u, word(1));
        at = 2;
        version = head & 0xEFFFFFFFu;
    }
    const uint32_t k = at; // the record after the header
    g.st32(object + 0x44u, next() != 0 ? kHasMesh : 0u);
    copyWords(0x0, 3);
    g.st32(mesh + 0x1Cu, next());
    g.st32(mesh + 0x2Cu, next());
    g.st16(mesh + 0x30u, g.ld16(words + at++ * 4u));
    g.st16(mesh + 0x32u, g.ld16(words + at++ * 4u));
    g.st16(mesh + 0x34u, g.ld16(words + at++ * 4u));
    g.st16(mesh + 0x36u, g.ld16(words + at++ * 4u));
    copyWords(0x3C, 3);
    g.st32(mesh + 0x48u, next());
    copyWords(0x50, 3);
    copyWords(0x60, 3);
    {
        const uint32_t w70 = next(), w74 = next();
        g.st32(mesh + 0x74u, w74);
        g.st32(mesh + 0x70u, w70);
    }
    g.st32(mesh + 0x78u, next());
    g.st32(mesh + 0x7Cu, next());
    if (version != 0)
    {
        g.st32(mesh + 0x80u, next());
        g.st32(mesh + 0x84u, next());
        copyWords(0x88, 3);
        copyWords(0x94, 3);
        copyWords(0xA0, 4);
    }
    if (version >= 2u)
    {
        ctx->f[0] = g.ldf(mesh + 0x84u); // (the last word the game moved through f0)
        return finish(at);
    }
    // what the reading left in a2-t3 (seen by the first alloc)
    const auto at4 = [&](uint32_t i) { return words + i * 4u; };
    setReg(ctx, 6, at4(k + 20u));
    if (version != 0)
    {
        setReg64(ctx, 7, g.ld64(at4(k + 29u)));
        setReg(ctx, 8, word(k + 31u));
    }
    else
    {
        setReg(ctx, 7, at4(k + 17u));
        setReg(ctx, 8, word(k + 19u));
    }
    setReg(ctx, 9, word(k + 16u));
    setReg(ctx, 10, at4(k + 14u));
    setReg(ctx, 11, version);

    // count elements through the game's unrolled loop (by: 4 or 2; exactly count for a count below 0x80000000)
    const auto unrolled = [&](uint32_t count, uint32_t by, const auto &body) {
        uint32_t k = 0;
        if (static_cast<int32_t>(count) <= 0)
            body(k++);
        else
        {
            for (uint32_t r = count % by; r != 0; --r)
                body(k++);
            if (count % by == 0)
                for (uint32_t q = 0; q < by; ++q)
                    body(k++);
        }
        while (k < count)
            for (uint32_t q = 0; q < by; ++q)
                body(k++);
    };
    const auto alloc = [&](uint32_t size, bool inA2 = false) {
        const uint32_t hook = g.ld32(kHooks + 0x108u);
        if (inA2)
            setReg(ctx, 6, hook);
        setReg(ctx, 4, size);
        setReg(ctx, 5, 0x30900u);
        return fn(hook);
    };
    const uint32_t verts = g.ld32(mesh + 0x1Cu) + 1u;
    g.st32(mesh + 0x18u, alloc(verts << 2));
    g.st32(mesh + 0x14u, alloc(verts << 2, true));
    g.st32(mesh + 0x20u, alloc(g.ld32(mesh + 0x78u) * 0xCu, true));
    g.st32(mesh + 0x24u, alloc(g.ld32(mesh + 0x7Cu) << 2));
    g.st32(mesh + 0x28u, alloc(((g.ld32(mesh + 0x10u) + 0x1Fu) >> 5) << 2));
    if (verts != 0)
    {
        const uint32_t to = g.ld32(mesh + 0x18u), from = at;
        unrolled(verts, 4, [&](uint32_t k) { g.st32(to + k * 4u, word(from + k)); ++at; });
    }
    if (verts != 0)
    {
        const uint32_t to = g.ld32(mesh + 0x14u), from = at;
        unrolled(verts, 4, [&](uint32_t k) {
            g.st32(to + k * 4u, g.ld32(mesh + 0x20u) + word(from + k) * 0xCu);
            ++at;
        });
    }
    const uint32_t edges = g.ld32(mesh + 0x78u);
    if (edges != 0)
    {
        const uint32_t to = g.ld32(mesh + 0x20u), from = at;
        unrolled(edges, 2, [&](uint32_t k) {
            const uint32_t edge = to + k * 0xCu, w = from + k * 5u;
            const uint32_t base = g.ld32(mesh + 0x24u);
            for (uint32_t c = 0; c < 4; ++c)
                g.st16(edge + c * 2u, g.ld16(words + (w + c) * 4u));
            g.st32(edge + 8u, base + (word(w + 4u) << 2));
            at += 5;
        });
    }
    const uint32_t planeCount = g.ld32(mesh + 0x7Cu);
    if (planeCount != 0)
    {
        const uint32_t to = g.ld32(mesh + 0x24u), from = at;
        unrolled(planeCount, 4, [&](uint32_t k) {
            g.st32(to + k * 4u, g.ld32(mesh + 0xCu) + word(from + k) * 0x60u);
            ++at;
        });
    }
    g.st32(mesh + 0x38u, g.ld32(mesh + 0x24u));
    finish(at);
}
