// 0x1DF8F8 ReadSlot33E6C8Quad(stream, unused, obj): copies the 16 bytes at obj + (word at 0x33E6C8) to a record on the
// stack (0x50-byte frame: return address at +0x20, s1 at +0x30, s0 at +0x40), then reads four 4-byte values over that
// copy: the first with 0x249E08(stream, dst, 4), the others with 0x249D70 (each only if the one before worked; the
// object itself is not changed). Returns stream (whole register) if all four worked, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DF8F8, ReadSlot33E6C8Quad, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    Frame f(ctx, 0x50);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0x40), s[0]);
    g.st64(f.at(0x48), s[1]);
    g.st64(f.at(0x30), s[2]);
    g.st64(f.at(0x38), s[3]);
    g.st64(f.at(0x20), reg64(ctx, 31));
    const uint32_t src = arg(ctx, 2) + g.ld32(0x33E6C8u);
    setReg(ctx, 3, src);
    g.st32(f.at(0), g.ld32(src));
    const uint64_t mid = g.ldu64(src + 4u);
    const uint32_t last = g.ld32(src + 0xCu);
    g.stu64(f.at(4), mid);
    g.st32(f.at(0xC), last);
    setReg64(ctx, 2, mid);
    setReg(ctx, 7, last);
    for (uint32_t i = 0; i < 4; ++i)
    {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, i == 1 ? f.at(4) : (f.at(0) | (i * 4u)));
        setReg(ctx, 6, 4);
        call(rdram, ctx, runtime, i == 0 ? 0x249E08u : 0x249D70u);
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    setReg64(ctx, 2, stream);
    retVoid(ctx);
}
