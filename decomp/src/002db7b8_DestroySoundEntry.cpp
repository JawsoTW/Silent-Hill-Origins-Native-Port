// 0x2DB7B8 DestroySoundEntry(entry, recursive): destroys a sound entry and the ones that refer to it. While
// FindInRingByKey18 0x2DC0D0 finds an entry keyed to this one in the ring 0x707C98, it is destroyed too (when
// recursive is 1; otherwise the search just runs again). Then the entry goes back to the pool 0x707CA8 (unless
// flag 1 of +0x1C), off the ring (RingRemove 0x2DC010) and through 0x2DF5D8. Without flag 2 its two buffers
// (+0xC and +0x10) are freed to the pool of their size class (SizeClassCode 0x2DC348 of +0x14) in the five
// {pool, code} pairs at 0x6840E8, when one matches. v0 is what the last call or search left.
// 0x50-byte frame: ra +0, s3 +0x10, s2 +0x20, s1 +0x30, s0 +0x40.
#include "ps2x_decomp.h"

// The body, also run directly for the referring entries (as the game's jal to itself: the nested run saves the
// return address 0x2DB80C in its frame, which call() would not give it).
static void destroySoundEntry(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t entry64 = reg64(ctx, 4), recursive = reg64(ctx, 5);
    const uint32_t entry = static_cast<uint32_t>(entry64);
    Frame f(ctx, 0x50);
    const uint32_t sp = f.at(0);
    uint64_t s[8]; // s0-s3
    std::memcpy(s, &ctx->r[16], sizeof s);
    g.st64(sp + 0x40u, s[0]);
    g.st64(sp + 0x48u, s[1]);
    g.st64(sp + 0x30u, s[2]);
    g.st64(sp + 0x38u, s[3]);
    g.st64(sp + 0x20u, s[4]);
    g.st64(sp + 0x28u, s[5]);
    g.st64(sp + 0x10u, s[6]);
    g.st64(sp + 0x18u, s[7]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    constexpr uint32_t kRing = 0x707C98u, kPool = 0x707CA8u, kClasses = 0x6840E8u;
    // the game's s0-s3 (a nested run saves them in its frame)
    setReg64(ctx, 16, entry64);
    setReg64(ctx, 17, recursive);
    setReg(ctx, 18, 0x700000u);
    setReg(ctx, 19, 1);
    for (;;)
    {
        setReg(ctx, 4, kRing);
        setReg64(ctx, 5, entry64);
        call(rdram, ctx, runtime, 0x2DC0D0u);
        const uint64_t child = reg64(ctx, 2);
        if (child == 0)
            break;
        if (recursive == 1)
        {
            setReg64(ctx, 4, child);
            setReg(ctx, 5, 1);
            setReg(ctx, 31, 0x2DB80Cu); // the jal's return address
            destroySoundEntry(rdram, ctx, runtime);
        }
    }
    if ((g.ld32(entry + 0x1Cu) & 1u) == 0)
    {
        setReg(ctx, 4, kPool);
        setReg64(ctx, 5, entry64);
        call(rdram, ctx, runtime, 0x2E07A8u);
    }
    setReg(ctx, 4, kRing);
    setReg64(ctx, 5, entry64);
    call(rdram, ctx, runtime, 0x2DC010u);
    setReg64(ctx, 4, entry64);
    call(rdram, ctx, runtime, 0x2DF5D8u);
    // the buffers, to the pool of their size class
    const auto release = [&](uint32_t buffer) {
        setReg(ctx, 4, g.ld32(entry + 0x14u));
        call(rdram, ctx, runtime, 0x2DC348u);
        const uint64_t code = reg64(ctx, 2);
        for (uint32_t i = 0; i < 5; ++i)
            if (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(kClasses + 4u + i * 8u)))) == code)
            {
                setReg(ctx, 4, g.ld32(kClasses + i * 8u));
                setReg(ctx, 5, buffer);
                setReg64(ctx, 6, code);
                setReg(ctx, 7, kClasses);
                call(rdram, ctx, runtime, 0x2E07A8u);
                return;
            }
        setReg(ctx, 2, 0); // the search as it ends: its last test, index * 8, the pair pointer and the table
        setReg(ctx, 4, 0x20);
        setReg(ctx, 5, kClasses + 4u + 5u * 8u);
        setReg64(ctx, 6, code);
        setReg(ctx, 7, kClasses);
    };
    if ((g.ld32(entry + 0x1Cu) & 2u) == 0)
    {
        if (const uint32_t a = g.ld32(entry + 0xCu); a != 0)
            release(a);
        if (const uint32_t b = g.ld32(entry + 0x10u); b != 0)
            release(b);
    }
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}

PS2X_DECOMP(0x2DB7B8, DestroySoundEntry, ps2x_decomp::Calls)
{
    destroySoundEntry(rdram, ctx, runtime);
}
