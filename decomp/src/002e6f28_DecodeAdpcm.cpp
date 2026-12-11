// 0x2E6F28 DecodeAdpcm(block, data, out): decodes 4-bit ADPCM data with the big-endian header made by
// MakeAdpcmHeader 0x2E6728 (block +0x10): count +0 (minus 2), coefficient pairs +0x1C (copied into the frame,
// byte-swapped), the two starting samples +0x40 / +0x42 (written first). Each frame of up to 14 samples starts with
// a byte (high nibble: coefficient pair, low nibble: shift) followed by the nibbles, high one first. A sample is
// (nibble << shift) + (coef1 * s1 >> 11) + (coef2 * s2 >> 11), but the game's clamp only ever stores 0x7FFF (when
// that is above 0x7FFF) or 0x8000 (otherwise), and that stored value becomes the previous sample; copied as is.
// 0x90-byte frame: the coefficients +0, s6..s0 +0x20..+0x80 (no calls, no ra).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2E6F28, DecodeAdpcm, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t data = reg(ctx, 5); // t5
    uint32_t out = reg(ctx, 6);  // t4
    Frame f(ctx, 0x90);
    const uint32_t sp = f.at(0);
    uint64_t saved[14]; // s0-s6
    std::memcpy(saved, &ctx->r[16], 14 * sizeof(uint64_t));
    const int slotOf[7] = {0x80, 0x70, 0x60, 0x50, 0x40, 0x30, 0x20}; // s0..s6
    for (int i = 0; i < 7; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const auto swap16 = [](uint32_t x) { return ((x & 0xFFu) << 8) | ((x & 0xFF00u) >> 8); };
    const auto sext16 = [](uint32_t x) { return static_cast<int32_t>(static_cast<int16_t>(x)); };
    const uint32_t header = g.ld32(reg(ctx, 4) + 0x10u);
    const uint32_t word = g.ld32(header);
    uint32_t left = ((word >> 24) | ((word >> 8) & 0xFF00u) | ((word & 0xFF00u) << 8) | (word << 24)) - 2u; // s2
    for (uint32_t i = 0; i < 16; ++i)
        g.st16(sp + i * 2u, swap16(g.ld16(header + 0x1Cu + i * 2u)));
    const uint32_t frames = (left + 13u) / 14u; // s5
    int32_t older = sext16(swap16(g.ld16(header + 0x40u))); // t7
    int32_t last = sext16(swap16(g.ld16(header + 0x42u)));  // t3
    g.st16(out, static_cast<uint32_t>(older));
    g.st16(out + 2u, static_cast<uint32_t>(last));
    out += 4u;
    for (uint32_t frame = 0; frame < frames; ++frame)
    {
        const uint32_t head = g.ld8(data);
        const uint32_t shift = head & 0xFu;
        const uint32_t samples = 13u < left ? 14u : left; // s1
        const uint32_t pair = head >> 4;
        ++data;
        left -= samples;
        const int32_t coef1 = sext16(g.ld16(sp + pair * 4u)), coef2 = sext16(g.ld16(sp + (pair * 4u | 2u)));
        for (uint32_t n = 0; n < samples; ++n)
        {
            const uint32_t byte = g.ld8(data);
            int32_t nibble;
            if ((n & 1u) == 0)
                nibble = static_cast<int32_t>(byte << 24) >> 28;
            else
            {
                nibble = static_cast<int32_t>(byte << 28) >> 28;
                ++data;
            }
            const int32_t a = static_cast<int32_t>(static_cast<uint32_t>(coef1) * static_cast<uint32_t>(last)) >> 11;
            const int32_t b = static_cast<int32_t>(static_cast<uint32_t>(coef2) * static_cast<uint32_t>(older)) >> 11;
            const int32_t value = static_cast<int32_t>(static_cast<uint32_t>(nibble) << shift) + a + b;
            const uint32_t stored = value > 0x7FFF ? 0x7FFFu : 0x8000u; // (as the game's clamp works out)
            older = last;
            g.st16(out, stored);
            last = static_cast<int32_t>(stored);
            out += 2u;
        }
    }
    std::memcpy(&ctx->r[16], saved, 14 * sizeof(uint64_t));
    retVoid(ctx);
}
