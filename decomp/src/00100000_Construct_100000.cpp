// 0x100000 Construct_100000(obj, clump): the animated object's constructor: the base (Construct_13B6A8
// (0x13B6A8)), the vtables (+0x3C 0x689548, +0x48 0x689330, +0x84 0x689508, +0x34 0x689450), a short busy loop, then
// the
// fields: +0x1C0 / +0x1C4 = 1, +0x290 = +0xDC = +0xE0 = 1, +0x1A0 .. +0x1AC and +0x260 = -1, +0x218 = clump, the rest
// 0.
// The clump's hierarchy (Query2266F0_206F90 (0x206F90)(+0xC4), kept in +0xEC; Call255168_206FC0 (0x206FE8)) gets two
// animation players (CreateElementArray_276380 (0x276380), SetFields18_276450 (0x276450) with the callback 0x1023E8)
// in
// the blocks +0x100 / +0x140 (their words cleared, +0x188 / +0x18C = 0), SetFlag4000_1018D8 (0x1018D8)(obj, 0) before
// and
// FlipBuffersDC_101890 (0x101890) after; the hierarchy's own player gets 0x1023E0; every bone matrix is reset to the
// identity (+0xC |= 0x20003). +0x26C / +0x270 are the first two entries of the table at 0x338658
// (GetTable338658Entry44_1620A8
// (0x1620A8)), +0x214 a new record (NewRecord_108298 (0x108298)(+0xC4)), +0x1D0 = 1, +0x198 the hierarchy's player
// (with
// 0x1023E8 again), +0x2B0 = 0, +0x300 = 1. Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x100000, Construct_100000, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), clump = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    call(rdram, ctx, runtime, 0x13B6A8u, {obj, clump});
    g.st32(obj + 0x3C, 0x689548u);
    g.st32(obj + 0x48, 0x689330u);
    g.st32(obj + 0x84, 0x689508u);
    g.st32(obj + 0x34, 0x689450u);
    g.st32(obj + 0xD8, 0);
    // (the game spins in an empty loop twice here; it touches nothing)
    const float one = 1.0f;
    g.stf(obj + 0x1C4, one);
    g.st32(obj + 0x290, 1);
    g.stf(obj + 0x1C0, one);
    g.st32(obj + 0x1AC, 0xFFFFFFFFu);
    g.st32(obj + 0x218, clump);
    for (uint32_t o : {0x260u, 0x1A0u, 0x1A4u, 0x1A8u})
        g.st32(obj + o, 0xFFFFFFFFu);
    for (uint32_t o : {0x25Cu, 0x264u, 0x268u, 0x26Cu, 0x28Cu, 0x2ACu, 0xE4u, 0x1C8u, 0x1CCu, 0x1E0u, 0x1E4u, 0x1D8u,
                       0x1DCu, 0x29Cu, 0x210u, 0x1F4u, 0x1F8u, 0x1F0u, 0x204u, 0x208u, 0x200u, 0x1B4u, 0x1B0u, 0x1BCu,
                       0x1B8u, 0x2A4u, 0x2A0u, 0xF0u, 0x2A8u, 0x294u, 0x298u})
        g.st32(obj + o, 0);
    g.st32(obj + 0xE0, 1);
    g.st32(obj + 0xDC, 1);
    // a1 / a2: the store base and the loop's end mark, still in their registers
    setReg(ctx, 5, obj + 0x200);
    setReg(ctx, 6, 0xFFFFFFFFu);
    const uint32_t tree = call(rdram, ctx, runtime, 0x206F90u, {g.ld32(obj + 0xC4)});
    g.st32(obj + 0xEC, tree);
    call(rdram, ctx, runtime, 0x206FE8u, {g.ld32(obj + 0xC4), tree});
    call(rdram, ctx, runtime, 0x1018D8u, {obj, 0});
    for (uint32_t k = 0; k < 2; ++k)
    {
        const uint32_t block = obj + 0x110 + 0x40 * k;
        const uint32_t hierarchy = g.ld32(obj + 0xEC);
        const uint32_t players = call(rdram, ctx, runtime, 0x276380u,
                                      {g.ld32(hierarchy + 4), g.ld32(g.ld32(hierarchy + 0x20) + 0x20)});
        g.st32(block + 0x18, players);
        call(rdram, ctx, runtime, 0x276450u, {players, 0x1023E8u, obj});
        for (int32_t o : {-8, -0xC, -0x10, 8, 4, 0, 0x10, 0x14, 0x1C, 0x20, 0x24})
            g.st32(block + o, 0);
        g.st32(obj + 0x188 + 4 * k, 0);
    }
    call(rdram, ctx, runtime, 0x101890u, {obj});
    call(rdram, ctx, runtime, 0x276450u, {g.ld32(g.ld32(obj + 0xEC) + 0x20), 0x1023E0u, obj});
    int32_t i = 0;
    for (; i < static_cast<int32_t>(g.ld32(g.ld32(obj + 0xEC) + 4)); ++i)
    {
        auto bone = [&]() { return g.ld32(g.ld32(obj + 0xEC) + 8) + 0x40 * i; };
        uint32_t m = bone();
        g.stf(m + 0, one);
        g.stf(m + 0x28, one);
        g.stf(m + 0x14, one);
        m = bone();
        for (uint32_t o : {4u, 0x10u, 8u})
            g.stf(m + o, 0.0f);
        m = bone();
        for (uint32_t o : {0x18u, 0x24u, 0x20u})
            g.stf(m + o, 0.0f);
        m = bone();
        for (uint32_t o : {0x30u, 0x38u, 0x34u})
            g.stf(m + o, 0.0f);
        m = bone();
        g.st32(m + 0xC, g.ld32(m + 0xC) | 0x20003u);
        // a1 / a3: the bone and the flags, left in their registers
        setReg(ctx, 5, m);
        setReg(ctx, 7, 0x20003u);
    }
    setReg(ctx, 6, static_cast<uint32_t>(i)); // a2: the loop count
    g.st32(obj + 0x26C, call(rdram, ctx, runtime, 0x1620A8u, {0}));
    g.st32(obj + 0x270, call(rdram, ctx, runtime, 0x1620A8u, {1}));
    g.st32(obj + 0x214, call(rdram, ctx, runtime, 0x108298u, {g.ld32(obj + 0xC4)}));
    g.st32(obj + 0x1D0, 1);
    const uint32_t player = g.ld32(g.ld32(obj + 0xEC) + 0x20);
    g.st32(obj + 0x198, player);
    call(rdram, ctx, runtime, 0x276450u, {player, 0x1023E8u, obj});
    ctx->f[0] = one;
    g.st32(obj + 0x2B0, 0);
    g.stf(obj + 0x300, ctx->f[0]);
    ret(ctx, obj);
}
