// 0x1C7EE8 Start_1C7EE8(obj): 0x1B40B8(obj+0x284, obj+0x288) with f13/f14/f15 from 0x339908/0x339914/0x339918; when
// that returns 0 it reads a flag (0 unless set) through 0x1F48D0, 0x1F4F58(h, *0x3398F0, 0) and 0x1F4D20(h,
// 0x69F5A8, &flag). With the flag set: +0x268/+0x26C/+0x27C = 1, +0x270/+0x274/+0x278 = 0 and method 0x54 (vtable at
// +0x34) of *(+0x264) with 2. Without it: the same method with 1, then +0x280 = 1, +0x274 = 2, +0x284 and +0x268 = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C7EE8, Start_1C7EE8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x50);
    {
        uint64_t q[6];
        std::memcpy(q, &ctx->r[16], 48);
        g.st64(f.at(0x40u), q[0]); // the prologue's saves, which 0x1F4D20 sees next to the flag
        g.st64(f.at(0x48u), q[1]);
        g.st64(f.at(0x30u), q[2]);
        g.st64(f.at(0x38u), q[3]);
        g.st64(f.at(0x20u), q[4]);
        g.st64(f.at(0x28u), q[5]);
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    ctx->f[15] = g.ldf(0x339918u);
    ctx->f[13] = g.ldf(0x339908u);
    ctx->f[14] = g.ldf(0x339914u);
    if (call(rdram, ctx, runtime, 0x1B40B8u, {obj + 0x284u, obj + 0x288u}) != 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t flag = f.at(0);
    const uint32_t name = g.ld32(0x3398F0u);
    g.st32(flag, 0);
    uint32_t h = call(rdram, ctx, runtime, 0x1F48D0u, {});
    if (h != 0)
    {
        h = call(rdram, ctx, runtime, 0x1F4F58u, {h, name, 0});
        if (h != 0)
            call(rdram, ctx, runtime, 0x1F4D20u, {h, 0x69F5A8u, flag});
    }
    const bool set = g.ld32(flag) != 0;
    if (set)
    {
        g.st32(obj + 0x274u, 0);
        g.st32(obj + 0x27Cu, 1);
        g.st32(obj + 0x26Cu, 1);
        g.st32(obj + 0x278u, 0);
        g.st32(obj + 0x270u, 0);
        g.st32(obj + 0x268u, 1);
    }
    const uint32_t self = g.ld32(obj + 0x264u);
    const uint32_t vt = g.ld32(self + 0x34u);
    const uint32_t off = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x50u))));
    const uint32_t fn = g.ld32(vt + 0x54u);
    setReg(ctx, 3, fn);
    call(rdram, ctx, runtime, fn, {self + off, set ? 2u : 1u, self});
    if (!set)
    {
        g.st32(obj + 0x280u, 1);
        g.st32(obj + 0x274u, 2);
        g.st32(obj + 0x284u, 0);
        g.st32(obj + 0x268u, 0);
        setReg(ctx, 2, 1);
        setReg(ctx, 3, 2);
    }
    retVoid(ctx);
}
