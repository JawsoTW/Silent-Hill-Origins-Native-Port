// 0x1DF838 ReadSlot33E6C8(stream, unused, obj): reads four 4-byte values into a record on the stack (0x50-byte frame:
// return address at +0x20, s1 at +0x30, s0 at +0x40): the first with 0x249EF8(stream, dst, 4), the others with
// 0x249EA8 (each only if the one before worked; 0 is returned when one fails). Into the slot at obj + (word at
// 0x33E6C8): +0 = the first value when it is below 4, +4..+0xF = the other three. Returns stream (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DF838, ReadSlot33E6C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t obj = arg(ctx, 2);
    Frame f(ctx, 0x50);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0x40), s[0]);
    g.st64(f.at(0x48), s[1]);
    g.st64(f.at(0x30), s[2]);
    g.st64(f.at(0x38), s[3]);
    g.st64(f.at(0x20), reg64(ctx, 31));
    for (uint32_t i = 0; i < 4; ++i)
    {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, f.at(0) | (i * 4u));
        setReg(ctx, 6, 4);
        call(rdram, ctx, runtime, i == 0 ? 0x249EF8u : 0x249EA8u);
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    const uint32_t kind = g.ld32(f.at(0));
    if (kind < 4u)
        g.st32(obj + g.ld32(0x33E6C8u), kind);
    const uint32_t slot = obj + g.ld32(0x33E6C8u);
    const uint64_t mid = g.ldu64(f.at(4));
    const uint32_t last = g.ld32(f.at(0xC));
    g.stu64(slot + 4u, mid);
    g.st32(slot + 0xCu, last);
    setReg64(ctx, 2, stream);
    retVoid(ctx);
}
