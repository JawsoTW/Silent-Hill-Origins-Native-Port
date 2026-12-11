// 0x1E0830 ReadSlot33E6D4Triple(stream, unused, obj): copies the three words at obj + (word at 0x33E6D4) to a record
// on the stack (0x40-byte frame: return address at +0x20, s0 at +0x30), then reads three 4-byte values with
// 0x249E08(stream, dst, 4) over that copy (each only if the one before worked; the object itself is not changed).
// Returns stream (whole register) if all three worked, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E0830, ReadSlot33E6D4Triple, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    Frame f(ctx, 0x40);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], 16);
    g.st64(f.at(0x30), s0[0]);
    g.st64(f.at(0x38), s0[1]);
    g.st64(f.at(0x20), reg64(ctx, 31));
    const uint32_t off = g.ld32(0x33E6D4u);
    const uint32_t src = arg(ctx, 2) + off;
    setReg(ctx, 8, off);
    setReg(ctx, 7, src);
    for (uint32_t i = 0; i < 3; ++i)
        g.st32(f.at(i * 4u), g.ld32(src + i * 4u));
    setReg(ctx, 2, g.ld32(src + 4u));
    setReg(ctx, 3, g.ld32(src + 8u));
    for (uint32_t i = 0; i < 3; ++i)
    {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, f.at(0) | (i * 4u));
        setReg(ctx, 6, 4);
        call(rdram, ctx, runtime, 0x249E08u);
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    setReg64(ctx, 2, stream);
    retVoid(ctx);
}
