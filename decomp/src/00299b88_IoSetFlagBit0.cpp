// 0x299B88 IoSetFlagBit0(stream, on): sets (on) or clears bit 0 of the 64-bit flags at +0x10 of the stream's object
// (+0); returns the bit as it was.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x299B88, IoSetFlagBit0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = g.ld32(arg(ctx, 0));
    const uint64_t flags = g.ld64(obj + 0x10u);
    const uint64_t old = flags & 1u;
    const uint64_t updated = reg64(ctx, 5) == 0 ? (flags & ~1ull) : (flags | 1u);
    g.st64(obj + 0x10u, updated);
    setReg(ctx, 4, obj);
    setReg64(ctx, 3, flags);
    setReg64(ctx, 6, old);
    setReg64(ctx, 2, old);
    ctx->pc = reg(ctx, 31);
}
