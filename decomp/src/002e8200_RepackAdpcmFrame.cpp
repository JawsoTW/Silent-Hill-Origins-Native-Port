// 0x2E8200 RepackAdpcmFrame(codec, src, offset, header, out, outOffset): with an output buffer, clears a word and
// the output (the block size codec+8 bytes at out + *outOffset; *outOffset is first set to offset, outOffset being
// a word on the frame when 0), makes the header (MakeAdpcmHeader 0x2E6728(&word, size - offset, codec, header)) and,
// when that succeeds, repacks the blocks (RepackAdpcmBlocks 0x2E82F0(src + offset, size - offset, the output)).
// Returns size * the channel count (codec+0xD; 0 when the header fails). 0x3124F4 clears.
// 0xC0-byte frame: the word +0, the offset word +0x10, ra +0x20, fp +0x30, s7..s0 +0x40..+0xB0. Reached only
// through a pointer.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2E8200, RepackAdpcmFrame, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t codec = reg64(ctx, 4), src = reg64(ctx, 5), offset = reg64(ctx, 6), header = reg64(ctx, 7);
    const uint64_t out = reg64(ctx, 8), outOffset = reg64(ctx, 9);
    Frame f(ctx, 0xC0);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[9] = {0xB0, 0xA0, 0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x20u, reg64(ctx, 31));
    const uint64_t offsetWord = outOffset != 0 ? outOffset : sext(sp + 0x10u);
    const uint32_t c = static_cast<uint32_t>(codec);
    const uint32_t size = g.ld32(c + 8u);
    g.st32(static_cast<uint32_t>(offsetWord), static_cast<uint32_t>(offset));
    const uint32_t result = size * g.ld8(c + 0xDu); // (mult: the low word)
    const uint64_t s5 = sext(size - static_cast<uint32_t>(offset)), s1 = sext(static_cast<uint32_t>(src + offset));
    // the registers as the game keeps them
    setReg64(ctx, 16, offsetWord);
    setReg64(ctx, 17, offset);
    setReg(ctx, 18, size);
    setReg64(ctx, 19, codec);
    setReg64(ctx, 20, out);
    setReg64(ctx, 22, src);
    setReg64(ctx, 23, header);
    setReg(ctx, 30, result);
    uint32_t v0 = result;
    if (out != 0)
    {
        setReg64(ctx, 4, reg64(ctx, 29));
        setReg(ctx, 5, 0);
        setReg(ctx, 6, 4);
        setReg64(ctx, 21, s5);
        call(rdram, ctx, runtime, 0x3124F4u);
        setReg64(ctx, 17, s1);
        const uint64_t at = sext(static_cast<uint32_t>(out) + g.ld32(static_cast<uint32_t>(offsetWord)));
        setReg64(ctx, 16, at);
        setReg64(ctx, 4, at);
        setReg(ctx, 5, 0);
        setReg(ctx, 6, size);
        call(rdram, ctx, runtime, 0x3124F4u);
        setReg64(ctx, 4, reg64(ctx, 29));
        setReg64(ctx, 5, s5);
        setReg64(ctx, 6, codec);
        setReg64(ctx, 7, header);
        call(rdram, ctx, runtime, 0x2E6728u);
        const bool made = reg(ctx, 2) != 0;
        setReg64(ctx, 4, s1);
        if (!made)
            v0 = 0;
        else
        {
            setReg64(ctx, 5, s5);
            setReg64(ctx, 6, at);
            call(rdram, ctx, runtime, 0x2E82F0u);
        }
    }
    setReg(ctx, 2, v0);
    for (int i = 0; i < 9; ++i)
    {
        saved[2 * i] = g.ld64(sp + slotOf[i]);
        saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
    }
    std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
    std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
    setReg64(ctx, 31, g.ld64(sp + 0x20u));
    retVoid(ctx);
}
