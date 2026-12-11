// 0x2E4898 ConvertSoundData(from, data, to, size, outSize): converts sound data from one description to another.
// When SameRecord2DDAC0 0x2DDAC0 says they match, nothing is done: *outSize = size and from's +8 is returned.
// Else the formats are looked up in the 51-entry converter table at 0x685518 (8 bytes each; *entry = {from key +0,
// to key +4}, matched by 0x2DDD08), a chain of up to four converters is planned (0x2E4510(from format, from +0,
// to format, to +0, chain, scratch, 4, 0) into the frame +0x10, -1 at +0) and run one after another: each step's
// description (a copy of the current one, its +0 the step's own when the step's format +8 bit 0 says so, else the
// current one's; 0x2DDC80(format +4, desc, 1)) is filled in by the step's +4 handler(current desc, data, size, step
// desc, 0, &outSize) and becomes the current one. Returns the last step's result (0 when one fails), and stores
// the last size into *outSize. With no chain the game returns, and stores, what its frame +0x58 / +0x70 happen to
// hold.
// 0x120-byte frame: -1 +0, the chain +0x10, scratch +0x20, current desc +0x30, step desc +0x50 (its result +0x58),
// outSize +0x70, data +0x74, ra +0x80, fp +0x90, s7..s0 +0xA0..+0x110.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2E4898, ConvertSoundData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t from = reg(ctx, 4), to = reg(ctx, 6);
    const uint64_t from64 = reg64(ctx, 4), to64 = reg64(ctx, 6);
    uint64_t size = reg64(ctx, 7);
    const uint32_t outSize = reg(ctx, 8);
    Frame f(ctx, 0x120);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[9] = {0x110, 0x100, 0xF0, 0xE0, 0xD0, 0xC0, 0xB0, 0xA0, 0x90}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x80u, ra);
    g.st32(sp + 0x74u, reg(ctx, 5));
    const auto finish = [&](uint64_t result) {
        std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, result);
        retVoid(ctx);
    };
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg64(ctx, 2); };
    const uint32_t kTable = 0x685518u;

    setReg64(ctx, 4, from64);
    setReg64(ctx, 5, to64);
    if (fn(0x2DDAC0u) != 0)
    {
        if (outSize != 0)
            g.st32(outSize, static_cast<uint32_t>(size));
        return finish(sext(g.ld32(from + 8u)));
    }
    // the two formats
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
    const uint32_t fromFormat = findFormat(0, from64); // s6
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
    const uint64_t steps = fn(0x2E4510u); // s2
    // the current description: a copy of from's (loads first, as the game's ldl / ldr)
    uint8_t bytes[0x1C];
    for (uint32_t k = 0; k < 0x1Cu; ++k)
        bytes[k] = static_cast<uint8_t>(g.ld8(from + k));
    for (uint32_t k = 0; k < 0x1Cu; ++k)
        g.st8(sp + 0x30u + k, bytes[k]);
    for (uint32_t i = 0; i < steps; ++i)
    {
        const uint32_t step = g.ld32(sp + 0x10u + i * 4u);
        setReg(ctx, 4, g.ld32(g.ld32(step) + 4u));
        setReg(ctx, 5, sp + 0x50u);
        setReg(ctx, 6, 1);
        fn(0x2DDC80u);
        const uint32_t format = g.ld32(g.ld32(sp + 0x10u + i * 4u));
        g.st32(sp + 0x50u, (g.ld32(format + 8u) & 1u) ? g.ld32(to) : g.ld32(sp + 0x30u));
        setReg(ctx, 4, sp + 0x30u);
        setReg(ctx, 5, g.ld32(sp + 0x74u));
        setReg64(ctx, 6, size);
        setReg(ctx, 7, sp + 0x50u);
        setReg(ctx, 8, 0);
        setReg(ctx, 9, sp + 0x70u);
        const uint64_t result = fn(g.ld32(g.ld32(sp + 0x10u + i * 4u) + 4u));
        g.st32(sp + 0x58u, static_cast<uint32_t>(result));
        if (result == 0)
            return finish(0);
        // the step's description becomes the current one
        const uint64_t lo = g.ld64(sp + 0x50u), hi = g.ld64(sp + 0x58u), next = g.ld64(sp + 0x60u);
        const uint32_t last = g.ld32(sp + 0x68u);
        g.st64(sp + 0x30u, lo);
        g.st64(sp + 0x38u, hi);
        g.st64(sp + 0x40u, next);
        g.st32(sp + 0x48u, last);
        size = sext(g.ld32(sp + 0x70u));
    }
    if (outSize != 0)
        g.st32(outSize, g.ld32(sp + 0x70u));
    finish(sext(g.ld32(sp + 0x58u)));
}
