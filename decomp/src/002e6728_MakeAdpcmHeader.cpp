// 0x2E6728 MakeAdpcmHeader(state, size, desc, block): fills a 0x60-byte big-endian ADPCM header in the block record
// (+0x10 buffer, +0x14 capacity; released 0x2DDDA0 when under 0x60, made with CallAllocHook 0x2DC1D8(0x60, 0x30806)
// when there is none), cleared first (0x3124F4). The sample count is size * 7 / 4 when the format key (+4) is
// 0x6AF0F0 (keys compared with 0x2DF450, 0 = equal), 0 when it is 0x6AF100, else size / 2 for 16-bit samples, size
// for 8-bit ones and 0 otherwise. +0 gets the count, +4 the nibble count (count / 14 * 16 + count % 14 + 1, made
// even), +0x1C the eight coefficient pairs of the table at 0x685400 times 2048 (as halfwords), +0x40 / +0x42 the
// state's two halfwords; all byte-swapped. Returns 0x60 (0 when the block cannot be made); f0 = the last
// coefficient * 2048.
// 0x60-byte frame: ra +0, s4..s0 +0x10..+0x50.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x2E6728, MakeAdpcmHeader, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t state = reg(ctx, 4), size = reg(ctx, 5), desc = reg(ctx, 6), block = reg(ctx, 7);
    Frame f(ctx, 0x60);
    const uint32_t sp = f.at(0);
    uint64_t saved[10]; // s0-s4
    std::memcpy(saved, &ctx->r[16], 10 * sizeof(uint64_t));
    const int slotOf[5] = {0x50, 0x40, 0x30, 0x20, 0x10}; // s0..s4
    for (int i = 0; i < 5; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    const auto finish = [&](uint32_t result) {
        std::memcpy(&ctx->r[16], saved, 10 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg(ctx, 2, result);
        retVoid(ctx);
    };
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg64(ctx, 2); };
    const auto swap32 = [](uint32_t x) { return (x >> 24) | ((x & 0xFF0000u) >> 8) | ((x & 0xFF00u) << 8) | (x << 24); };
    const auto swap16 = [](uint32_t x) { return ((x & 0xFFu) << 8) | ((x & 0xFF00u) >> 8); };

    if (g.ld32(block + 0x14u) < 0x60u)
    {
        setReg(ctx, 4, block);
        fn(0x2DDDA0u);
    }
    if (g.ld32(block + 0x10u) == 0)
    {
        setReg(ctx, 4, 0x60);
        setReg(ctx, 5, 0x30806u);
        const uint32_t made = static_cast<uint32_t>(fn(0x2DC1D8u));
        g.st32(block + 0x10u, made);
        if (made == 0)
            return finish(0);
        g.st32(block + 0x14u, 0x60);
    }
    const uint32_t header = g.ld32(block + 0x10u);
    setReg(ctx, 4, header);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0x60);
    fn(0x3124F4u);
    // the sample count
    uint32_t count = 0;
    setReg(ctx, 4, g.ld32(desc + 4u));
    setReg(ctx, 5, 0x6AF0F0u);
    if (fn(0x2DF450u) == 0)
        count = (size * 7u) >> 2;
    else
    {
        setReg(ctx, 4, g.ld32(desc + 4u));
        setReg(ctx, 5, 0x6AF100u);
        if (fn(0x2DF450u) == 0)
        {
            const uint32_t bits = g.ld8(desc + 0xCu);
            count = bits == 16u ? size >> 1 : (bits == 8u ? size : 0u);
        }
    }
    g.st32(header, swap32(count));
    const uint32_t nibbles = (count / 14u) * 16u + count % 14u + 1u;
    g.st32(header + 4u, swap32(nibbles & ~1u));
    float f0 = 0.0f;
    for (uint32_t i = 0; i < 8; ++i)
        for (uint32_t k = 0; k < 2; ++k)
        {
            f0 = mul_s(g.ldf(0x685400u + i * 8u + k * 4u), fbits(0x45000000u)); // * 2048
            g.st16(header + 0x1Cu + i * 4u + k * 2u, swap16(static_cast<uint32_t>(cvtws(f0))));
        }
    ctx->f[0] = f0;
    g.st16(header + 0x40u, swap16(g.ld16(state)));
    g.st16(header + 0x42u, swap16(g.ld16(state + 2u)));
    finish(0x60);
}
