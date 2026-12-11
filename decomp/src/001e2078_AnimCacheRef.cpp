// 0x1E2078 AnimCacheRef(anim, acquire): reference-counts an animation's decoded-key buffer in the cache.
// Cache globals: used entries 0x33E6D8, free entries 0x33E6DC, entries in use 0x33E6E0, bytes in use 0x33E6E4, a use
// clock 0x33E6E8. Entry: {next +0, anim +4, in use +8, last use +0xC, buffer +0x10, own allocation +0x14}. The
// anim's count is at *(anim+0x14); its size is anim+4 keys of (header anim+0)+8 bytes; its buffer pointer is +0x10.
// acquire, first reference: clock++, in use++, bytes += size. If the anim already has an entry its buffer is checked
// with 0x203478(buffer, size); when that moved it, the entry and the anim get the new one and the keys are decoded
// again (0x1E0D70 for header type 0x1101, 0x1E11E0 for 0x1102). Otherwise (no free entry: 0x1E1DD8() first) a
// buffer comes from the pool 0x203420(size, 0x1E1F10), or, when 0x1E1DD8() frees nothing more, from the engine's
// malloc (0x730FC8+0x108)(size, 0x40000) after 0x203470() (own allocation = 1), retried until one is got; a free
// entry takes it, the keys are decoded into it and it goes on the used list. Then the count goes up.
// release: the count goes down; at 0 clock++, in use--, bytes -= size, the anim's entry (searched without an end
// check, as the original does) is marked unused (+8 = 0, +0xC = clock) and the anim's buffer cleared. If it owns its
// allocation, the used list is rebuilt without it (reversed), its buffer freed (engine free +0x10C, else 0x203448)
// and it goes on the free list; with no used entry left the clock restarts at 0. Returns anim.
// 0xA0-byte frame: ra at +0, fp at +0x10, s7 +0x20, s6 +0x30, s5 +0x40, s4 +0x50, s3 +0x60, s2 +0x70, s1 +0x80, s0 +0x90.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E2078, AnimCacheRef, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kUsed = 0x33E6D8u, kFree = 0x33E6DCu, kCount = 0x33E6E0u, kBytes = 0x33E6E4u, kClock = 0x33E6E8u;
    constexpr uint32_t kEngine = 0x730FC8u;
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const uint64_t anim64 = reg64(ctx, 4), acquire = reg64(ctx, 5);
    const uint32_t anim = static_cast<uint32_t>(anim64);
    Frame f(ctx, 0xA0);
    uint64_t s[18]; // s0-s7, then fp
    std::memcpy(s, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(s + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    static const uint32_t kSlot[8] = {0x90u, 0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u};
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(kSlot[i]), s[2 * i]);
        g.st64(f.at(kSlot[i] + 8u), s[2 * i + 1]);
    }
    g.st64(f.at(0x10u), s[16]);
    g.st64(f.at(0x18u), s[17]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0), ra);
    const auto finish = [&]() {
        std::memcpy(&ctx->r[16], s, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], s + 16, 2 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, anim64);
        retVoid(ctx);
    };
    setReg64(ctx, 19, anim64);
    const uint32_t refs = g.ld32(anim + 0x14u);
    setReg(ctx, 21, refs);
    const auto addRef = [&]() { g.st32(refs, g.ld32(refs) + 1u); };
    // the anim's keys into a buffer: 0x1E0D70 / 0x1E11E0 by the header type; v1 / a0 as the type test leaves them
    const auto decode = [&](uint64_t buffer, bool passBuffer) {
        const uint32_t type = g.ld32(g.ld32(anim));
        setReg(ctx, 3, 0x1101u);
        setReg(ctx, 4, type);
        if (type == 0x1101u || type == 0x1102u)
        {
            if (passBuffer)
                setReg64(ctx, 5, buffer);
            setReg64(ctx, 4, anim64);
            call(rdram, ctx, runtime, type == 0x1101u ? 0x1E0D70u : 0x1E11E0u);
        }
    };
    if (acquire != 0)
    {
        if (g.ld32(refs) != 0)
        {
            addRef();
            finish();
            return;
        }
        g.st32(kClock, g.ld32(kClock) + 1u);
        g.st32(kCount, g.ld32(kCount) + 1u);
        const uint32_t size = g.ld32(anim + 4u) * g.ld32(g.ld32(anim) + 8u);
        const uint32_t bytes = g.ld32(kBytes) + size;
        g.st32(kBytes, bytes);
        setReg(ctx, 4, g.ld32(anim + 4u));
        setReg(ctx, 5, bytes);
        setReg(ctx, 6, 0x340000u);
        setReg(ctx, 7, 0x340000u);
        setReg(ctx, 8, 0x340000u);
        setReg(ctx, 30, 0x340000u);
        setReg(ctx, 18, size);
        // the anim's entry on the used list
        uint32_t entry = g.ld32(kUsed);
        while (entry != 0 && sx(g.ld32(entry + 4u)) != anim64)
            entry = g.ld32(entry);
        setReg(ctx, 16, entry);
        if (entry != 0)
        {
            call(rdram, ctx, runtime, 0x203478u, {g.ld32(entry + 0x10u), size});
            const uint64_t buffer = reg64(ctx, 2);
            setReg64(ctx, 5, buffer);
            if (sx(g.ld32(entry + 0x10u)) != buffer)
            {
                g.st32(entry + 0x10u, static_cast<uint32_t>(buffer));
                g.st32(anim + 0x10u, static_cast<uint32_t>(buffer));
                if (anim64 != 0)
                    decode(buffer, false);
            }
            g.st32(anim + 0x10u, g.ld32(entry + 0x10u));
            g.st32(entry + 8u, 1u);
            setReg(ctx, 3, 0x340000u);
            g.st32(entry + 0xCu, g.ld32(kClock));
            addRef();
            finish();
            return;
        }
        setReg(ctx, 3, 0x340000u);
        setReg(ctx, 23, 0x340000u);
        if (g.ld32(kFree) == 0)
            call(rdram, ctx, runtime, 0x1E1DD8u);
        setReg(ctx, 20, 0);
        setReg(ctx, 22, kEngine);
        setReg(ctx, 16, 0x1E0000u);
        uint32_t own = 0;
        uint64_t buffer = 0;
        for (;;)
        {
            call(rdram, ctx, runtime, 0x203420u, {size, 0x1E1F10u});
            buffer = reg64(ctx, 2);
            setReg64(ctx, 17, buffer);
            if (buffer != 0)
                break;
            call(rdram, ctx, runtime, 0x1E1DD8u);
            if (reg64(ctx, 2) != 0)
                continue;
            own = 1;
            setReg(ctx, 20, own);
            call(rdram, ctx, runtime, 0x203470u);
            call(rdram, ctx, runtime, g.ld32(kEngine + 0x108u), {size, 0x40000u});
            buffer = reg64(ctx, 2);
            setReg64(ctx, 17, buffer);
            if (buffer != 0)
                break;
        }
        const uint32_t fresh = g.ld32(kFree);
        setReg(ctx, 16, fresh);
        setReg(ctx, 3, g.ld32(fresh));
        g.st32(kFree, g.ld32(fresh));
        g.st32(fresh + 8u, 1u);
        setReg(ctx, 3, 0x340000u);
        g.st32(fresh + 0x10u, static_cast<uint32_t>(buffer));
        g.st32(fresh + 4u, anim);
        g.st32(fresh + 0x14u, own);
        g.st32(fresh + 0xCu, g.ld32(kClock));
        g.st32(anim + 0x10u, static_cast<uint32_t>(buffer));
        if (anim64 != 0)
            decode(buffer, true);
        g.st32(fresh, g.ld32(kUsed));
        g.st32(kUsed, fresh);
        addRef();
        finish();
        return;
    }
    // release
    const uint32_t left = g.ld32(refs) - 1u;
    g.st32(refs, left);
    if (left != 0)
    {
        finish();
        return;
    }
    g.st32(kClock, g.ld32(kClock) + 1u);
    g.st32(kCount, g.ld32(kCount) - 1u);
    const uint32_t header = g.ld32(anim);
    const uint32_t bytes = g.ld32(kBytes) - g.ld32(anim + 4u) * g.ld32(header + 8u);
    g.st32(kBytes, bytes);
    setReg(ctx, 4, header);
    setReg(ctx, 5, bytes);
    setReg(ctx, 6, 0x340000u);
    setReg(ctx, 7, 0x340000u);
    setReg(ctx, 8, 0x340000u);
    setReg(ctx, 30, 0x340000u);
    uint32_t entry = g.ld32(kUsed); // no end check
    while (sx(g.ld32(entry + 4u)) != anim64)
        entry = g.ld32(entry);
    setReg(ctx, 18, entry);
    g.st32(entry + 8u, 0);
    setReg(ctx, 3, 0x340000u);
    g.st32(entry + 0xCu, g.ld32(kClock));
    g.st32(anim + 0x10u, 0);
    uint32_t rest = g.ld32(kUsed);
    setReg(ctx, 17, rest);
    if (g.ld32(entry + 0x14u) == 0)
    {
        finish();
        return;
    }
    g.st32(kUsed, 0);
    if (rest != 0)
    {
        setReg(ctx, 21, 0x340000u);
        setReg(ctx, 22, kEngine);
        setReg(ctx, 20, 0x340000u);
        for (uint32_t e = rest; e != 0; e = rest)
        {
            setReg(ctx, 16, e);
            rest = g.ld32(rest);
            setReg(ctx, 17, rest);
            if (e == entry)
            {
                if (g.ld32(e + 0x14u) != 0)
                    call(rdram, ctx, runtime, g.ld32(kEngine + 0x10Cu), {g.ld32(e + 0x10u)});
                else
                    call(rdram, ctx, runtime, 0x203448u, {g.ld32(e + 0x10u)});
                g.st32(e, g.ld32(kFree));
                g.st32(kFree, e);
            }
            else
            {
                g.st32(e, g.ld32(kUsed));
                g.st32(kUsed, e);
            }
        }
    }
    if (g.ld32(kUsed) == 0)
        g.st32(kClock, 0);
    finish();
}
