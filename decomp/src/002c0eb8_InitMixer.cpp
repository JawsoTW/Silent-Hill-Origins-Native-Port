// 0x2C0EB8 InitMixer(obj, p, n, value): sets the sizes of a buffer of n bytes (n/4 words, n/2 halves) in p and obj
// and zeroes p's counters; returns n/2.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2C0EB8, InitMixer, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1), n = arg(ctx, 2), value = arg(ctx, 3);
    g.st32(p + 0x7C, value);
    // n / 4 rounded toward 0 (the sign test looks at the whole 64-bit register, as the code does)
    const uint32_t rounded = static_cast<int64_t>(reg64(ctx, 6)) > -1 ? n : n + 3;
    g.st32(p + 0x20, 0);
    const uint32_t words = static_cast<uint32_t>(static_cast<int32_t>(rounded) >> 2);
    g.st32(p + 0x2C, 0);
    g.st32(p + 0x84, words);
    g.st32(p + 0x80, words << 1);
    g.st32(p + 0x38, 0);
    g.st32(p + 0x14, 0);
    g.st32(p + 0x44, 0);
    g.st32(p + 8, 0);
    g.st32(p + 0x50, 0);
    g.st32(p + 0x74, 0);
    g.st32(p + 0x68, 0);
    g.st32(p + 0x8C, words);
    g.st32(p + 0x98, words);
    g.st32(obj + 0x10, words);
    g.st32(obj + 4, words);
    ret(ctx, words << 1);
}
