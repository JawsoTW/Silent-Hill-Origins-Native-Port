// 0x1E0628 CopySlot33E6D4(dst, src): copies words +0, +4, +8 of src's slot (obj + word at 0x33E6D4, the offset re-read
// each time) to dst's, clears dst slot+0x10; when src slot+0xC is set, dst slot+0xC = 0x276380(0x276338(its first
// word), 0x18) and, when that is not 0, 0x276460(it, src slot+0xC); otherwise dst slot+0xC = 0. Returns dst (whole
// register). 0x40-byte frame: return address at +0, s2 at +0x10, s1 at +0x20, s0 at +0x30.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E0628, CopySlot33E6D4, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t dst64 = reg64(ctx, 4), src64 = reg64(ctx, 5);
    const uint32_t dst = static_cast<uint32_t>(dst64), src = static_cast<uint32_t>(src64);
    Frame f(ctx, 0x40);
    uint64_t s[6];
    std::memcpy(s, &ctx->r[16], 48);
    g.st64(f.at(0x30), s[0]);
    g.st64(f.at(0x38), s[1]);
    g.st64(f.at(0x20), s[2]);
    g.st64(f.at(0x28), s[3]);
    g.st64(f.at(0x10), s[4]);
    g.st64(f.at(0x18), s[5]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg64(ctx, 16, dst64);
    setReg(ctx, 17, 0x340000u);
    setReg64(ctx, 18, src64);
    const auto off = [&] { return g.ld32(0x33E6D4u); };
    for (const uint32_t w : {0u, 4u, 8u})
    {
        const uint32_t o = off();
        g.st32(dst + o + w, g.ld32(src + o + w));
    }
    g.st32(dst + off() + 0x10u, 0);
    uint32_t o = off();
    const uint32_t from = g.ld32(src + o + 0xCu);
    setReg(ctx, 4, from);
    setReg(ctx, 3, o);
    if (from == 0)
    {
        g.st32(dst + o + 0xCu, 0);
    }
    else
    {
        call(rdram, ctx, runtime, 0x276338u, {g.ld32(from)});
        setReg64(ctx, 4, reg64(ctx, 2));
        setReg(ctx, 5, 0x18u);
        call(rdram, ctx, runtime, 0x276380u);
        g.st32(dst + off() + 0xCu, reg(ctx, 2));
        o = off();
        setReg(ctx, 3, o);
        const uint32_t copy = g.ld32(dst + o + 0xCu);
        setReg(ctx, 4, copy);
        setReg(ctx, 2, src + o);
        if (copy != 0)
        {
            setReg(ctx, 5, g.ld32(src + o + 0xCu));
            call(rdram, ctx, runtime, 0x276460u);
        }
    }
    std::memcpy(&ctx->r[16], s, 48);
    setReg64(ctx, 2, dst64);
    retVoid(ctx);
}
