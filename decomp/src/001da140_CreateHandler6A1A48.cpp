// 0x1DA140 CreateHandler6A1A48(a0, a1, name, a3, t0, t1, t2): when the engine's name test (the function in the word
// at 0x7310B0, called with (name, 0x6A1A48)) gives non-zero, passes all seven arguments on to 0x200C70 and returns its
// result; otherwise builds a temporary handler on the stack (+0..+0xC = 0, table +0x10 = 0x6A1AF8), returns
// 0x1DA448(&it, t0, t1) and then sets its table to 0x69AC60. 0xA0-byte frame: return address at +0x20, s6..s0 at
// +0x30..+0x90.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DA140, CreateHandler6A1A48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint64_t a[7];
    for (int i = 0; i < 7; ++i)
        a[i] = reg64(ctx, 4 + i);
    Frame f(ctx, 0xA0);
    uint64_t s[14];
    std::memcpy(s, &ctx->r[16], 112);
    for (int i = 0; i < 7; ++i)
    {
        g.st64(f.at(0x90u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x98u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x20), reg64(ctx, 31));
    // s0 = name, s1 = a3, s2 = t0, s3 = t2, s4 = t1, s5 = a0, s6 = a1
    setReg64(ctx, 16, a[2]);
    setReg64(ctx, 17, a[3]);
    setReg64(ctx, 18, a[4]);
    setReg64(ctx, 19, a[6]);
    setReg64(ctx, 20, a[5]);
    setReg64(ctx, 21, a[0]);
    setReg64(ctx, 22, a[1]);
    setReg(ctx, 3, 0x730000u);
    const uint32_t test = g.ld32(0x7310B0u);
    setReg(ctx, 2, test);
    setReg64(ctx, 4, a[2]);
    setReg(ctx, 5, 0x6A1A48u);
    call(rdram, ctx, runtime, test);
    if (reg64(ctx, 2) != 0)
    {
        for (int i = 0; i < 7; ++i)
            setReg64(ctx, 4 + i, a[i]);
        call(rdram, ctx, runtime, 0x200C70u);
    }
    else
    {
        setReg64(ctx, 4, a[0]);
        g.st32(f.at(0x10), 0x6A1AF8u);
        for (uint32_t off = 0; off < 0x10u; off += 4)
            g.st32(f.at(off), 0);
        setReg(ctx, 2, 0x6A1AF8u);
        setReg(ctx, 4, f.at(0));
        setReg64(ctx, 5, a[4]);
        setReg64(ctx, 6, a[5]);
        call(rdram, ctx, runtime, 0x1DA448u);
        g.st32(f.at(0x10), 0x69AC60u);
    }
    std::memcpy(&ctx->r[16], s, 112);
    retVoid(ctx);
}
