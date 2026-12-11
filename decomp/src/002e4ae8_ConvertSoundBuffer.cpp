// 0x2E4AE8 ConvertSoundBuffer(from, data, size, to, out): converts a whole buffer of sound data from one description
// to another into out. When SameRecord2DDAC0 0x2DDAC0 says they match, it is a plain copy (0x1D7F70) of from's +8
// bytes, which is returned. Else the formats are found in the converter table 0x685518 (as ConvertSoundData 0x2E4898
// does), a chain of up to four steps planned (PlanSoundConversion 0x2E4510) and the data copied into a work buffer
// (CallAllocHook2 0x2DC230(from +8, 1, 0x10806)). Each step is asked first for the size it needs (its +4
// handler(current desc, data, size, step desc, 0, &outSize)), a second buffer grown to that (freed 0x2DC200 and
// allocated again), and then run (handler(current desc, buffer, 0, step desc, second buffer, 0)), which must give
// that size. The step's description takes to's +0 when the step's format +8 bit 0 says so, its data range +0x10 /
// +0x14 from to (written back into to after the last step, else released 0x2DDDA0 when to had none), and becomes the
// current one, and the two buffers swap. The result is copied to out, both buffers freed, and its size returned (0
// on any failure).
// 0x130-byte frame: -1 +0, the chain +0x10, scratch +0x20, current desc +0x30, step desc +0x50 (its size +0x58,
// range +0x60), outSize +0x70, data +0x74, size +0x78, out +0x7C, steps +0x80, first buffer size +0x84, ra +0x90,
// fp +0xA0, s7..s0 +0xB0..+0x120.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2E4AE8, ConvertSoundBuffer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t from = reg(ctx, 4), to = reg(ctx, 7);
    const uint64_t from64 = reg64(ctx, 4), to64 = reg64(ctx, 7);
    Frame f(ctx, 0x130);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[9] = {0x120, 0x110, 0x100, 0xF0, 0xE0, 0xD0, 0xC0, 0xB0, 0xA0}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x90u, ra);
    g.st32(sp + 0x74u, reg(ctx, 5));
    g.st32(sp + 0x78u, reg(ctx, 6));
    g.st32(sp + 0x7Cu, reg(ctx, 8));
    const auto finish = [&](uint64_t result) {
        std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, result);
        retVoid(ctx);
    };
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg64(ctx, 2); };
    const auto fn1 = [&](uint32_t target, uint64_t a0) { setReg64(ctx, 4, a0); return fn(target); };
    const auto copy = [&](uint32_t dst, uint64_t src, uint64_t n) {
        setReg(ctx, 4, dst);
        setReg64(ctx, 5, src);
        setReg64(ctx, 6, n);
        fn(0x1D7F70u);
    };
    const auto alloc = [&](uint32_t size) {
        setReg(ctx, 4, size);
        setReg(ctx, 5, 1);
        setReg(ctx, 6, 0x10806u);
        return fn(0x2DC230u);
    };
    const uint32_t kTable = 0x685518u;

    setReg64(ctx, 4, from64);
    setReg64(ctx, 5, to64);
    if (fn(0x2DDAC0u) != 0)
    {
        copy(g.ld32(sp + 0x7Cu), sext(g.ld32(sp + 0x74u)), sext(g.ld32(from + 8u)));
        return finish(sext(g.ld32(from + 8u)));
    }
    const auto findFormat = [&](uint32_t keyOffset, uint64_t desc) -> uint32_t {
        for (uint32_t i = 0; i < 0x33u; ++i)
        {
            const uint32_t entry = kTable + i * 8u;
            setReg(ctx, 4, g.ld32(g.ld32(entry) + keyOffset));
            setReg64(ctx, 5, desc);
            if (fn(0x2DDD08u) != 0)
                return g.ld32(g.ld32(entry) + keyOffset);
        }
        return 0;
    };
    const uint32_t fromFormat = findFormat(0, from64);
    const uint32_t toFormat = findFormat(4, to64);
    g.st32(sp, 0xFFFFFFFFu);
    setReg(ctx, 4, fromFormat);
    setReg(ctx, 5, g.ld32(from));
    setReg(ctx, 6, toFormat);
    setReg(ctx, 7, g.ld32(to));
    setReg(ctx, 8, sp + 0x10u);
    setReg(ctx, 9, sp + 0x20u);
    setReg(ctx, 10, 4);
    setReg(ctx, 11, 0);
    g.st32(sp + 0x80u, static_cast<uint32_t>(fn(0x2E4510u)));
    // the current description (loads first, as the game's ldl / ldr) and an empty step description
    uint8_t bytes[0x1C];
    for (uint32_t k = 0; k < 0x1Cu; ++k)
        bytes[k] = static_cast<uint8_t>(g.ld8(from + k));
    for (uint32_t k = 0; k < 0x1Cu; ++k)
        g.st8(sp + 0x30u + k, bytes[k]);
    g.st32(sp + 0x50u, 0);
    g.st32(sp + 0x54u, 0);
    g.st32(sp + 0x58u, 0);
    g.st8(sp + 0x5Cu, 0);
    g.st8(sp + 0x5Du, 0);
    g.st8(sp + 0x68u, 0);
    g.st8(sp + 0x69u, 0);
    g.st32(sp + 0x60u, 0);
    g.st32(sp + 0x64u, 0);
    uint64_t work = alloc(g.ld32(from + 8u)); // s1
    if (work == 0)
        return finish(0);
    const uint64_t size = sext(g.ld32(from + 8u));
    g.st32(sp + 0x84u, static_cast<uint32_t>(size));
    copy(static_cast<uint32_t>(work), sext(g.ld32(sp + 0x74u)), size);
    uint64_t other = 0;         // s2
    uint64_t otherCapacity = 0; // fp
    for (uint32_t i = 0; i < g.ld32(sp + 0x80u); ++i)
    {
        const uint32_t chainAt = sp + 0x10u + i * 4u; // s3
        setReg(ctx, 4, g.ld32(g.ld32(g.ld32(chainAt)) + 4u));
        setReg(ctx, 5, sp + 0x50u);
        setReg(ctx, 6, 1);
        fn(0x2DDC80u);
        g.st32(sp + 0x50u, (g.ld32(g.ld32(g.ld32(chainAt)) + 8u) & 1u) ? g.ld32(to) : g.ld32(sp + 0x30u));
        // the size it needs
        setReg(ctx, 4, sp + 0x30u);
        setReg(ctx, 5, g.ld32(sp + 0x74u));
        setReg(ctx, 6, g.ld32(sp + 0x78u));
        setReg(ctx, 7, sp + 0x50u);
        setReg(ctx, 8, 0);
        setReg(ctx, 9, sp + 0x70u);
        const uint64_t needed = fn(g.ld32(g.ld32(chainAt) + 4u));
        g.st32(sp + 0x58u, static_cast<uint32_t>(needed));
        if (otherCapacity < needed)
        {
            if (other != 0)
                fn1(0x2DC200u, other);
            other = alloc(g.ld32(sp + 0x58u));
            otherCapacity = sext(g.ld32(sp + 0x58u));
            if (other == 0)
            {
                if (work != 0)
                    fn1(0x2DC200u, work);
                return finish(0);
            }
        }
        // the step itself
        const uint32_t start = g.ld32(to + 0x10u), end = g.ld32(to + 0x14u);
        g.st32(sp + 0x60u, start);
        g.st32(sp + 0x64u, end);
        const bool noRange = start == 0; // s5
        const uint64_t expect = sext(g.ld32(sp + 0x58u));
        setReg(ctx, 4, sp + 0x30u);
        setReg64(ctx, 5, work);
        setReg(ctx, 6, 0);
        setReg(ctx, 7, sp + 0x50u);
        setReg64(ctx, 8, other);
        setReg(ctx, 9, 0);
        if (fn(g.ld32(g.ld32(chainAt) + 4u)) != expect)
        {
            if (other != 0)
                fn1(0x2DC200u, other);
            if (work != 0)
                fn1(0x2DC200u, work);
            return finish(0);
        }
        if (i == g.ld32(sp + 0x80u) - 1u)
        {
            g.st32(to + 0x10u, g.ld32(sp + 0x60u));
            g.st32(to + 0x14u, g.ld32(sp + 0x64u));
        }
        else if (noRange)
        {
            setReg(ctx, 4, sp + 0x50u);
            setReg64(ctx, 5, work);
            fn(0x2DDDA0u);
        }
        // the step's description becomes the current one; the buffers swap
        const uint32_t last = g.ld32(sp + 0x68u);
        const uint64_t lo = g.ld64(sp + 0x50u), hi = g.ld64(sp + 0x58u), range = g.ld64(sp + 0x60u);
        const uint32_t capacity = g.ld32(sp + 0x84u), outSize = g.ld32(sp + 0x70u);
        std::swap(work, other);
        g.st32(sp + 0x48u, last);
        g.st32(sp + 0x84u, static_cast<uint32_t>(otherCapacity));
        g.st64(sp + 0x30u, lo);
        g.st64(sp + 0x38u, hi);
        otherCapacity = sext(capacity);
        g.st64(sp + 0x40u, range);
        g.st32(sp + 0x78u, outSize);
    }
    const uint64_t result = sext(g.ld32(sp + 0x58u));
    copy(g.ld32(sp + 0x7Cu), work, result);
    fn1(0x2DC200u, work);
    fn1(0x2DC200u, other);
    finish(result);
}
