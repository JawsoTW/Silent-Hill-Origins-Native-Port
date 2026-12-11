// 0x2CB858 CollidePairList(self, pairs, count, slots, records32, records4, go): runs the collision tests for the
// count pairs (0x14 bytes each: object +0 with its id +4, object +8 with its id +0xC, +0x10 passed on). Nothing
// when count or go is 0. First the state at self +0x37C gets the world's (*(self +0x70)) tolerance (*world +
// 0xC014) at +0x70 and the world's +0xC at +0x74, and LoadVu0CollisionData 0x2D4778(self, world) runs. Then for each
// pair while the state's +0x78 stays 0:
//   each object's slot (the halfword at slots + 2 * (object +0x20)) picks its records (slot * 32 into records32,
//     slot * 4 into records4; none for slot 0 or an id of 0xFFFF);
//   the boxes: 0x2AD2E0(world, object, box) or, for an id of 0xFFFF, 0x2A9CC0(object, 0, 0, box) (+0 / +0x20);
//   state +4, +0x1C, +0x10, +0x5C cleared; a = 0x2C5C88(state, pair, A's record32, box A, box B, pair +8) and, when
//     that gives something, b = 0x2C5C88(state, pair +8, B's record32, box B, box A, pair);
//   with both, n = 0x2C6138(state, a, b, pair +0x10, *world + 0xC018), and 0x2CAA38(self, state +0 entry k (8
//     bytes each), A's record4, B's record4) for k < n, whose results are summed.
// Returns the sum. (The game's loop over the n contacts is unrolled by four; a negative n would run on, as in
// the game.)
// 0x110-byte frame: box A +0, box B +0x20, pairs +0x40, count +0x44, slots +0x48, records32 +0x4C, records4
// +0x50, world +0x54, the world's +0xC018 +0x58, A's record4 +0x5C, B's record32 +0x60, ra +0x70, fp +0x80,
// s7..s0 +0x90..+0x100.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2CB858, CollidePairList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = reg(ctx, 4);
    Frame f(ctx, 0x110);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[8] = {0x100, 0xF0, 0xE0, 0xD0, 0xC0, 0xB0, 0xA0, 0x90}; // s0..s7
    for (int i = 0; i < 8; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x80u, saved[16]);
    g.st64(sp + 0x88u, saved[17]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x70u, ra);
    const auto finish = [&](uint64_t result) {
        std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, result);
        retVoid(ctx);
    };
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg64(ctx, 2); };
    g.st32(sp + 0x44u, reg(ctx, 6));
    g.st32(sp + 0x40u, reg(ctx, 5));
    g.st32(sp + 0x48u, reg(ctx, 7));
    g.st32(sp + 0x4Cu, reg(ctx, 8));
    g.st32(sp + 0x50u, reg(ctx, 9));
    if (reg(ctx, 6) == 0 || reg(ctx, 10) == 0)
        return finish(0);
    const uint32_t state = self + 0x37Cu, boxA = sp, boxB = sp + 0x20u;
    const uint32_t world = g.ld32(g.ld32(self + 0x70u));
    g.st32(sp + 0x54u, world);
    g.st32(sp + 0x58u, g.ld32(g.ld32(world) + 0xC018u));
    g.st32(state + 0x70u, g.ld32(g.ld32(world) + 0xC014u));
    g.st32(state + 0x74u, g.ld32(world + 0xCu));
    setReg(ctx, 4, self);
    setReg(ctx, 5, world);
    fn(0x2D4778u);
    uint64_t total = 0;
    const auto pairAt = [&](uint32_t i) { return g.ld32(sp + 0x40u) + i * 0x14u; };
    // the slot of an object reference (object, id): 0 when there is none
    const auto slotOfRef = [&](uint32_t ref) -> uint32_t {
        if (g.ld16(ref + 4u) == 0xFFFFu)
            return 0;
        return g.ld16(g.ld32(sp + 0x48u) + g.ld16(g.ld32(ref) + 0x20u) * 2u);
    };
    const auto box = [&](uint32_t ref, uint32_t to) {
        if (g.ld16(ref + 4u) == 0xFFFFu)
        {
            setReg(ctx, 4, g.ld32(ref));
            setReg(ctx, 5, 0);
            setReg(ctx, 6, 0);
            setReg(ctx, 7, to);
            fn(0x2A9CC0u);
        }
        else
        {
            setReg(ctx, 6, to);
            setReg(ctx, 5, g.ld32(ref));
            setReg(ctx, 4, g.ld32(sp + 0x54u));
            fn(0x2AD2E0u);
        }
    };
    for (uint32_t i = 0; i < g.ld32(sp + 0x44u) && g.ld32(state + 0x78u) == 0; ++i)
    {
        g.st32(sp + 0x5Cu, 0);
        uint32_t recordA = 0, recordB4 = 0;
        if (const uint32_t slot = slotOfRef(pairAt(i)); slot != 0)
        {
            g.st32(sp + 0x5Cu, g.ld32(sp + 0x50u) + slot * 4u);
            recordA = g.ld32(sp + 0x4Cu) + slot * 32u;
        }
        g.st32(sp + 0x60u, 0);
        if (const uint32_t slot = slotOfRef(pairAt(i) + 8u); slot != 0)
        {
            g.st32(sp + 0x60u, g.ld32(sp + 0x4Cu) + slot * 32u);
            recordB4 = g.ld32(sp + 0x50u) + slot * 4u;
        }
        box(pairAt(i), boxA);
        box(pairAt(i) + 8u, boxB);
        const uint32_t pair = pairAt(i);
        g.st32(state + 4u, 0);
        g.st32(state + 0x1Cu, 0);
        g.st32(state + 0x10u, 0);
        g.st32(state + 0x5Cu, 0);
        setReg(ctx, 4, state);
        setReg(ctx, 5, pair);
        setReg(ctx, 6, recordA);
        setReg(ctx, 7, boxA);
        setReg(ctx, 8, boxB);
        setReg(ctx, 9, pair + 8u);
        const uint64_t a = fn(0x2C5C88u);
        if (a == 0)
            continue;
        setReg(ctx, 5, pair + 8u);
        setReg(ctx, 6, g.ld32(sp + 0x60u));
        setReg(ctx, 7, boxB);
        setReg(ctx, 9, pair);
        setReg(ctx, 4, state);
        setReg(ctx, 8, boxA);
        const uint64_t b = fn(0x2C5C88u);
        if (b == 0)
            continue;
        setReg64(ctx, 6, b);
        setReg(ctx, 8, g.ld32(sp + 0x58u));
        setReg64(ctx, 5, a);
        setReg(ctx, 4, state);
        setReg(ctx, 7, g.ld32(pairAt(i) + 0x10u));
        const uint64_t n = fn(0x2C6138u);
        if (n == 0)
            continue;
        const auto contact = [&](uint64_t k) {
            setReg(ctx, 4, self);
            setReg(ctx, 6, g.ld32(sp + 0x5Cu));
            setReg(ctx, 7, recordB4);
            setReg(ctx, 5, g.ld32(state) + static_cast<uint32_t>(k) * 8u);
            total = sext(static_cast<uint32_t>(total) + static_cast<uint32_t>(fn(0x2CAA38u)));
        };
        uint64_t k = 0;
        if (static_cast<int64_t>(n) <= 0) // (the game starts in the middle of its unrolled loop)
            contact(k++);
        else
            for (uint64_t r = n & 3u; r != 0; --r)
                contact(k++);
        if (static_cast<int64_t>(n) > 0 && (n & 3u) == 0)
            for (int q = 0; q < 4; ++q)
                contact(k++);
        while (k < n)
            for (int q = 0; q < 4; ++q)
                contact(k++);
    }
    finish(total);
}
