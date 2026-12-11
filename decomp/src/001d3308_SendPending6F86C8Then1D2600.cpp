// 0x1D3308 SendPending6F86C8Then1D2600(a, b): if the object at 0x6F86C8 is not the one at 0x701A70 and its first word
// is set, 0x1FF460(&{obj, 0}, b, obj) with the record on the stack (0x40-byte frame: return address at +0x10, s1 at
// +0x20, s0 at +0x30); then 0x1D2600(a, b, 1).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D3308, SendPending6F86C8Then1D2600, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5);
    Frame f(ctx, 0x40);
    uint64_t s[4];
    std::memcpy(&s[0], &ctx->r[16], 16);
    std::memcpy(&s[2], &ctx->r[17], 16);
    g.st64(f.at(0x30), s[0]);
    g.st64(f.at(0x38), s[1]);
    g.st64(f.at(0x20), s[2]);
    g.st64(f.at(0x28), s[3]);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint32_t obj = g.ld32(0x6F86C8u);
    const uint32_t none = g.ld32(0x701A70u);
    setReg(ctx, 6, obj);
    setReg(ctx, 3, 0x700000u);
    setReg(ctx, 2, none);
    if (obj != none)
    {
        const uint32_t first = g.ld32(obj);
        setReg(ctx, 2, first);
        setReg(ctx, 4, f.at(0));
        if (first != 0)
        {
            g.st32(f.at(0), obj);
            g.st32(f.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u);
        }
    }
    setReg64(ctx, 4, a);
    setReg64(ctx, 5, b);
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x1D2600u);
    retVoid(ctx);
}
