// 0x2DBD70 ShutDownSoundEntries(): marks the shutdown (gp-0x7020 = 1), destroys every sound entry still on the ring
// 0x707C98 (taken off one at a time with 0x2DC108(ring, 0), DestroySoundEntry 0x2DB7B8(entry, 1)), clears the ring
// (0x2DBFB8) and frees the entry pool 0x707CA8 and the five buffer pools of the size classes at 0x6840E8 (last
// first, 0x2E0B40), then clears gp-0x7498. v0 is what the last call left.
// 0x30-byte frame: ra +0, s1 +0x10, s0 +0x20. Reached only through a pointer; its funcs2 entry 0x2DBD48 starts with
// ten dead instructions of the functions before.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2DBD70, ShutDownSoundEntries, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x30);
    const uint32_t sp = f.at(0);
    uint64_t s[4]; // s0, s1 (all 16 bytes each, as the game's sq)
    std::memcpy(s, &ctx->r[16], sizeof s);
    g.st64(sp + 0x20u, s[0]);
    g.st64(sp + 0x28u, s[1]);
    g.st64(sp + 0x10u, s[2]);
    g.st64(sp + 0x18u, s[3]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    constexpr uint32_t kRing = 0x707C98u, kClasses = 0x6840E8u;
    const uint32_t gp = reg(ctx, 28);
    g.st32(gp - 0x7020u, 1);
    for (;;)
    {
        setReg(ctx, 4, kRing);
        setReg(ctx, 5, 0);
        call(rdram, ctx, runtime, 0x2DC108u);
        const uint64_t entry = reg64(ctx, 2);
        if (entry == 0)
            break;
        setReg64(ctx, 4, entry);
        setReg(ctx, 5, 1);
        call(rdram, ctx, runtime, 0x2DB7B8u);
    }
    setReg(ctx, 4, kRing);
    call(rdram, ctx, runtime, 0x2DBFB8u);
    setReg(ctx, 4, 0x707CA8u);
    call(rdram, ctx, runtime, 0x2E0B40u);
    for (int i = 4; i >= 0; --i)
    {
        setReg(ctx, 4, g.ld32(kClasses + static_cast<uint32_t>(i) * 8u));
        call(rdram, ctx, runtime, 0x2E0B40u);
    }
    g.st32(gp - 0x7498u, 0);
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
