// 0x1AFA18 Close_1AFA18(menu, keep, release): 0x1D7588(menu, keep, release) with f12 = 1.0 and f13 = 0.01. With
// release: 0x1D75F8() and the two handles *0x6CBCC8 and *0x6B4338 go through 0x1FF460 unless they are the global
// *0x701A70 or empty. With an owner item +0x158: its method +0x38/+0x3C, then +0x154 = 0x1AF240(owner) and, when
// set, its method +0x28/+0x2C(0). Without keep 0x1B23A0(menu). When +0x150 is 1 it plays the sounds 0x6B4710 and
// 0x6B4718 (0x1FF260(menu, name, 0, 0x8000)).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AFA18, Close_1AFA18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const uint64_t keep = reg64(ctx, 5), release = reg64(ctx, 6);
    Frame f(ctx, 0x50);
    g.st64(f.at(0x10u), reg64(ctx, 31)); // the prologue's saves, which 0x1FF460 sees next to the handle
    {
        uint64_t q[6];
        std::memcpy(q, &ctx->r[16], 48);
        g.st64(f.at(0x40u), q[0]);
        g.st64(f.at(0x48u), q[1]);
        g.st64(f.at(0x30u), q[2]);
        g.st64(f.at(0x38u), q[3]);
        g.st64(f.at(0x20u), q[4]);
        g.st64(f.at(0x28u), q[5]);
    }
    ctx->f[12] = 1.0f;
    ctx->f[13] = 0.01f;
    call(rdram, ctx, runtime, 0x1D7588u, {});
    if (release != 0)
    {
        call(rdram, ctx, runtime, 0x1D75F8u, {});
        const uint32_t handles[2] = {0x6CBCC8u, 0x6B4338u};
        for (uint32_t h : handles)
        {
            const uint32_t obj = g.ld32(h);
            setReg(ctx, 3, g.ld32(0x701A70u));
            if (obj != g.ld32(0x701A70u) && g.ld32(obj) != 0)
            {
                g.st32(f.at(0), obj);
                g.st32(f.at(4u), 0);
                call(rdram, ctx, runtime, 0x1FF460u, {f.at(0)});
            }
        }
    }
    const uint32_t owner = g.ld32(menu + 0x158u);
    setReg(ctx, 5, owner);
    if (owner != 0)
    {
        const uint32_t vt = g.ld32(owner + 0x258u);
        call(rdram, ctx, runtime, g.ld32(vt + 0x3Cu), {owner + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x38u))), owner});
        const uint32_t item = call(rdram, ctx, runtime, 0x1AF240u, {g.ld32(menu + 0x158u)});
        g.st32(menu + 0x154u, item);
        setReg(ctx, 6, item);
        if (item != 0)
        {
            const uint32_t ivt = g.ld32(item + 0x258u);
            call(rdram, ctx, runtime, g.ld32(ivt + 0x2Cu), {item + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(ivt + 0x28u))), 0, item});
        }
    }
    if (keep == 0)
        call(rdram, ctx, runtime, 0x1B23A0u, {menu});
    if (g.ld32(menu + 0x150u) != 1u)
    {
        ret(ctx, 1);
        return;
    }
    call(rdram, ctx, runtime, 0x1FF260u, {menu, 0x6B4710u, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FF260u, {menu, 0x6B4718u, 0, 0x8000u});
    retVoid(ctx);
}
