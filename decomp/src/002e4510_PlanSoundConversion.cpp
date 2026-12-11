// 0x2E4510 PlanSoundConversion(fromFormat, fromKey, toFormat, toKey, chain, path, maxSteps, depth; stack: best):
// finds the shortest chain of converters (the 51-entry table at 0x685518, 8 bytes each; *entry = {from format +0,
// to format +4, flags +8 (bit 0: any key)}) from one sound format to another, depth first, never using an entry twice
// (path[0..depth) holds the entries tried so far) and going no deeper than maxSteps or the best depth found yet.
// At depth 0 it first looks in the five-entry cache at 0x7083E8 (0x4C each: from description +0, to description +0x1C,
// count +0x38, entries +0x3C; matched with SameRecord2DDAC0 0x2DDAC0 against descriptions made by 0x2DDC80 in the
// frame), then for a single entry that does it (returns 1). A found chain is copied to *chain (0x1D7F70); at depth
// 0 it is also put in the cache (round robin at gp-0x73B4). Returns the chain's length: at depth 0 the best depth + 1,
// deeper the depth that reached the target (or 1 at depth 0 itself), or 0 when there is none.
// The recursion runs this body directly (nested frames save the game's s0-s7 / fp, ra 0x2E478C).
// 0x100-byte frame: best for the nested call +0, from description +0x10, to description +0x30, fromFormat +0x50,
// fromKey +0x54, maxSteps +0x58, ra +0x60, fp +0x70, s7..s0 +0x80..+0xF0; best is the caller's +0 (+0x100).
#include "ps2x_decomp.h"

static void planSoundConversion(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t toFormat = reg64(ctx, 6), toKey = reg64(ctx, 7), chain = reg64(ctx, 8), path = reg64(ctx, 9);
    uint64_t depth = reg64(ctx, 11); // s2
    const uint64_t maxSteps = reg64(ctx, 10);
    Frame f(ctx, 0x100);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[9] = {0xF0, 0xE0, 0xD0, 0xC0, 0xB0, 0xA0, 0x90, 0x80, 0x70}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x60u, ra);
    g.st32(sp + 0x58u, static_cast<uint32_t>(maxSteps));
    g.st32(sp + 0x50u, reg(ctx, 4));
    g.st32(sp + 0x54u, reg(ctx, 5));
    uint64_t best = sext(g.ld32(sp + 0x100u)); // s3
    const auto finish = [&](uint64_t result) {
        std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, result);
        retVoid(ctx);
    };
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg64(ctx, 2); };
    const auto makeDesc = [&](uint64_t format, uint32_t desc) {
        setReg64(ctx, 4, format);
        setReg(ctx, 5, desc);
        setReg(ctx, 6, 1);
        fn(0x2DDC80u);
    };
    constexpr uint32_t kTable = 0x685518u, kCache = 0x7083E8u, kCacheSize = 0x4Cu;
    const uint32_t chainAt = static_cast<uint32_t>(chain), pathAt = static_cast<uint32_t>(path);

    if (depth == maxSteps)
        return finish(0);
    if (depth == 0)
    {
        // the cache
        makeDesc(sext(g.ld32(sp + 0x50u)), sp + 0x10u);
        g.st32(sp + 0x10u, g.ld32(sp + 0x54u));
        makeDesc(toFormat, sp + 0x30u);
        g.st32(sp + 0x30u, static_cast<uint32_t>(toKey));
        for (uint32_t i = 0; i < 5; ++i)
        {
            const uint32_t entry = kCache + i * kCacheSize;
            if (g.ld32(entry + 0x38u) == 0)
                continue;
            setReg(ctx, 4, sp + 0x10u);
            setReg(ctx, 5, entry);
            if (fn(0x2DDAC0u) == 0)
                continue;
            setReg(ctx, 4, sp + 0x30u);
            setReg(ctx, 5, entry + 0x1Cu);
            if (fn(0x2DDAC0u) == 0)
                continue;
            for (uint32_t k = 0; k < g.ld32(entry + 0x38u); ++k)
                g.st32(chainAt + k * 4u, g.ld32(entry + 0x3Cu + k * 4u));
            return finish(sext(g.ld32(entry + 0x38u)));
        }
        // a single converter
        for (uint32_t i = 0; i < 0x33u; ++i)
        {
            const uint32_t entry = kTable + i * 8u, conv = g.ld32(entry);
            if (g.ld32(sp + 0x50u) != g.ld32(conv) || toFormat != sext(g.ld32(conv + 4u)))
                continue;
            if (sext(g.ld32(sp + 0x54u)) == toKey || (g.ld32(conv + 8u) & 1u))
            {
                g.st32(chainAt, entry);
                return finish(1);
            }
        }
    }
    // depth first
    const uint32_t slot = static_cast<uint32_t>(depth) * 4u + pathAt; // s1
    for (uint32_t i = 0; i < 0x33u; ++i)
    {
        const uint32_t entry = kTable + i * 8u; // s0
        if (g.ld32(g.ld32(entry)) != g.ld32(sp + 0x50u))
            continue;
        bool unused = true;
        for (uint64_t k = 0; k < depth; ++k)
            if (g.ld32(pathAt + static_cast<uint32_t>(k) * 4u) == entry)
            {
                unused = false;
                break;
            }
        if (!unused)
            continue;
        const uint32_t conv = g.ld32(entry);
        const uint64_t fromKey = sext(g.ld32(sp + 0x54u));
        if (toFormat == sext(g.ld32(conv + 4u)) && (fromKey == toKey || (g.ld32(conv + 8u) & 1u)))
        {
            g.st32(slot, entry);
            setReg64(ctx, 4, chain);
            setReg64(ctx, 5, path);
            setReg(ctx, 6, (static_cast<uint32_t>(depth) + 1u) << 2);
            fn(0x1D7F70u);
            return finish(depth != 0 ? depth : 1u);
        }
        g.st32(slot, entry);
        if (depth == best)
            return finish(0);
        // one step further
        depth = sext(static_cast<uint32_t>(depth) + 1u);
        g.st32(sp, static_cast<uint32_t>(best));
        setReg(ctx, 4, g.ld32(conv + 4u));
        setReg64(ctx, 5, (g.ld32(conv + 8u) & 1u) ? toKey : fromKey);
        setReg64(ctx, 6, toFormat);
        setReg64(ctx, 7, toKey);
        setReg64(ctx, 8, chain);
        setReg64(ctx, 9, path);
        setReg(ctx, 10, g.ld32(sp + 0x58u));
        setReg64(ctx, 11, depth);
        // the game's s0-s7 / fp, as the nested frame saves them
        setReg(ctx, 16, entry);
        setReg(ctx, 17, slot + 4u);
        setReg64(ctx, 18, depth);
        setReg64(ctx, 19, best);
        setReg(ctx, 20, i);
        setReg64(ctx, 21, path);
        setReg64(ctx, 22, toKey);
        setReg64(ctx, 23, toFormat);
        setReg64(ctx, 30, chain);
        setReg(ctx, 31, 0x2E478Cu); // the jal's return address
        planSoundConversion(rdram, ctx, runtime);
        if (const uint64_t got = reg64(ctx, 2); got != 0)
            best = got;
        depth = sext(static_cast<uint32_t>(depth) - 1u);
    }
    if (best == ~0ull)
        return finish(0);
    if (depth != 0)
        return finish(best);
    // into the cache
    const uint32_t entry = kCache + g.ld32(reg(ctx, 28) - 0x73B4u) * kCacheSize;
    best = sext(static_cast<uint32_t>(best) + 1u);
    makeDesc(sext(g.ld32(sp + 0x50u)), entry);
    makeDesc(toFormat, entry + 0x1Cu);
    g.st32(entry + 0x1Cu, static_cast<uint32_t>(toKey));
    g.st32(entry, g.ld32(sp + 0x54u));
    g.st32(entry + 0x38u, static_cast<uint32_t>(best));
    for (uint64_t k = 0; k < best; ++k)
        g.st32(entry + 0x3Cu + static_cast<uint32_t>(k) * 4u, g.ld32(chainAt + static_cast<uint32_t>(k) * 4u));
    const uint32_t next = g.ld32(reg(ctx, 28) - 0x73B4u) + 1u;
    g.st32(reg(ctx, 28) - 0x73B4u, next == 5u ? 0u : next);
    finish(best);
}

PS2X_DECOMP(0x2E4510, PlanSoundConversion, ps2x_decomp::Calls)
{
    planSoundConversion(rdram, ctx, runtime);
}
