// 0x1DFB58 ReadWordToSlot33E6D0(stream, ?, obj): reads 4 bytes with 0x249EF8(stream, &w, 4) (w on the stack: 0x40-byte
// frame, return address at +0x10, s1 at +0x20, s0 at +0x30); if that returned 0 returns 0, else the word at obj +
// (offset at 0x33E6D0) = w and returns stream (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DFB58, ReadWordToSlot33E6D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t obj = arg(ctx, 2);
    Frame f(ctx, 0x40);
    uint64_t s[4];
    std::memcpy(&s[0], &ctx->r[16], 16);
    std::memcpy(&s[2], &ctx->r[17], 16);
    g.st64(f.at(0x30), s[0]);
    g.st64(f.at(0x38), s[1]);
    g.st64(f.at(0x20), s[2]);
    g.st64(f.at(0x28), s[3]);
    g.st64(f.at(0x10), reg64(ctx, 31));
    setReg(ctx, 5, f.at(0));
    setReg(ctx, 6, 4);
    call(rdram, ctx, runtime, 0x249EF8u);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t w = g.ld32(f.at(0));
    g.st32(obj + g.ld32(0x33E6D0u), w);
    setReg64(ctx, 2, stream);
    retVoid(ctx);
}
