// 0x2D4BE8 CopyPairToWorkBlock(pair): when both objects of the pair (+0, +4) have geometry (+8) whose type (+0x5C)
// is 7, copies them into the scratchpad (0x70000000) for the collision code: the two object pointers at +0, then
// for each object its 0x60-byte geometry (the object's +8 now points at the copy), the block the copy's +0x40
// points at (size in its first word; copied by 0x1D7F70(to, block, size), then its six pointers +4..+0x18 moved by
// how far the block moved, and the copy's +0x40 pointed at it; the next free place is rounded up to 16 bytes) and
// the object's 0x40-byte +0x10 record (the object's +0x10 now points at the copy). The first object's parts go
// from +0x10, the second's after them. Returns 0x70000000, or pair when the types differ or something would end
// past 0x70003FFF (what was already copied stays).
// The quadword copies (lq / sq) ignore the low four address bits, as the hardware does; a3 keeps the last
// geometry quadword (+0x50) at the copy calls, as in the game.
// 0x70-byte frame: ra +0, s5..s0 +0x10..+0x60.
#include "ps2x_decomp.h"
#include "ps2x_work_12409.h" // port 12409

PS2X_DECOMP(0x2D4BE8, CopyPairToWorkBlock, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pair = reg(ctx, 4);
    Frame f(ctx, 0x70);
    const uint32_t sp = f.at(0);
    uint64_t saved[12]; // s0-s5
    std::memcpy(saved, &ctx->r[16], 12 * sizeof(uint64_t));
    const int slotOf[6] = {0x60, 0x50, 0x40, 0x30, 0x20, 0x10}; // s0..s5
    for (int i = 0; i < 6; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    const auto finish = [&](uint32_t result) {
        std::memcpy(&ctx->r[16], saved, 12 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg(ctx, 2, result);
        retVoid(ctx);
    };
    // port 12409: the collision work block in game memory (was the scratchpad 0x70000000 .. 0x70003FFF)
    const uint32_t kSpr = ps2x_work_12409::setUpCollisionWorkBlock(rdram, ctx, runtime), kSprEnd = kSpr + 0x3FFFu; // PS2-LIMIT-KEPT: same 16 KB, so the same pairs fit as before
    // lq / sq of whole quadwords; the last one read is kept for a3
    uint32_t lastQ[4] = {};
    const auto copyQ = [&](uint32_t to, uint32_t from, uint32_t bytes) {
        for (uint32_t q = 0; q < bytes; q += 16u)
            for (uint32_t w = 0; w < 4; ++w)
            {
                lastQ[w] = g.ld32(((from + q) & ~0xFu) + w * 4u);
                g.st32(((to + q) & ~0xFu) + w * 4u, lastQ[w]);
            }
    };
    // copies the block the geometry copy's +0x40 points at to `to` and moves its six pointers; returns the end
    const auto copyBlock = [&](uint32_t geometry, uint32_t to) {
        setReg(ctx, 4, to);
        call(rdram, ctx, runtime, 0x1D7F70u);
        const uint32_t moved = to - g.ld32(geometry + 0x40u);
        for (uint32_t k = 4; k <= 0x18u; k += 4u)
            g.st32(to + k, g.ld32(to + k) + moved);
        g.st32(geometry + 0x40u, to);
        return moved;
    };
    const auto type = [&](uint32_t object) { return g.ld16(g.ld32(g.ld32(object + 8u) + 0x5Cu)); };
    if (type(g.ld32(pair)) != 7u || type(g.ld32(pair + 4u)) != 7u)
        return finish(pair);
    g.st32(kSpr, g.ld32(pair));
    g.st32(kSpr + 4u, g.ld32(pair + 4u));
    // the first object
    uint32_t geometry = kSpr + 0x10u;
    copyQ(geometry, g.ld32(g.ld32(pair) + 8u), 0x60u);
    g.st32(g.ld32(kSpr) + 8u, geometry);
    uint32_t block = g.ld32(geometry + 0x40u);
    uint32_t to = kSpr + 0x70u;
    uint32_t end = g.ld32(block) + to;
    setReg(ctx, 10, to); // t2
    if (kSprEnd < end)
        return finish(pair);
    setReg(ctx, 5, block);
    setReg(ctx, 6, g.ld32(block));
    std::memcpy(&ctx->r[7], lastQ, 16); // a3
    const uint32_t moved1 = copyBlock(geometry, to);
    uint32_t at = (end + 0xFu) & ~0xFu;
    const uint32_t next = at + 0x40u;
    if (kSprEnd < next)
        return finish(pair);
    copyQ(at, g.ld32(g.ld32(pair) + 0x10u), 0x40u);
    g.st32(g.ld32(kSpr) + 0x10u, at);
    at = (next | 0xFu) & ~0xFu;
    // the second object
    if (kSprEnd < at + 0x60u)
        return finish(pair);
    geometry = at;
    copyQ(geometry, g.ld32(g.ld32(pair + 4u) + 8u), 0x60u);
    g.st32(g.ld32(kSpr + 4u) + 8u, geometry);
    to = at + 0x60u;
    block = g.ld32(geometry + 0x40u);
    end = to + g.ld32(block);
    if (kSprEnd < end)
        return finish(pair);
    setReg(ctx, 5, block);
    setReg(ctx, 6, g.ld32(block));
    std::memcpy(&ctx->r[7], lastQ, 16); // a3
    setReg(ctx, 8, next);   // t0
    setReg(ctx, 9, moved1); // t1
    setReg(ctx, 10, to);    // t2
    copyBlock(geometry, to);
    at = (end + 0xFu) & ~0xFu;
    if (kSprEnd < at + 0x40u)
        return finish(pair);
    copyQ(at, g.ld32(g.ld32(pair + 4u) + 0x10u), 0x40u);
    g.st32(g.ld32(kSpr + 4u) + 0x10u, at);
    finish(kSpr);
}
