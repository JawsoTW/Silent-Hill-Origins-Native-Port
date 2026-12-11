// 0x1B07B8 LeaveMenu_1B07B8(menu): only on page 0x1B (+0x150). When 0x180F90() is set, 0x180E70() and +0x244 = 1;
// 0x1B0930(menu, 3, 0, 0, 1), 0x1CFCD8(), and unless 0x1EF8E0() is set 0x1D0488(menu, +0x240) and
// 0x1D04D8(menu, +0x244). The handles *0x6B4328, *0x6B4338, *0x6F86B8 and *0x6B43B8 go through 0x1FF460 unless
// they are the global *0x701A70 or empty; then 0x1D81A0(1, 1) and +0x2C = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B07B8, LeaveMenu_1B07B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const uint32_t page = g.ld32(menu + 0x150u) ^ 0x1Bu;
    if (page != 0)
    {
        ret(ctx, page);
        return;
    }
    Frame f(ctx, 0x40);
    g.st64(f.at(0x10u), reg64(ctx, 31)); // the prologue's saves, which 0x1FF460 sees next to the handle
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x30u), q[0]);
        g.st64(f.at(0x38u), q[1]);
        g.st64(f.at(0x20u), q[2]);
        g.st64(f.at(0x28u), q[3]);
    }
    if (call(rdram, ctx, runtime, 0x180F90u, {}) != 0)
    {
        call(rdram, ctx, runtime, 0x180E70u, {menu});
        g.st32(menu + 0x244u, 1);
    }
    call(rdram, ctx, runtime, 0x1B0930u, {menu, 3, 0, 0, 1});
    call(rdram, ctx, runtime, 0x1CFCD8u, {});
    if (call(rdram, ctx, runtime, 0x1EF8E0u, {}) == 0)
    {
        call(rdram, ctx, runtime, 0x1D0488u, {menu, g.ld32(menu + 0x240u)});
        call(rdram, ctx, runtime, 0x1D04D8u, {menu, g.ld32(menu + 0x244u)});
    }
    static const uint32_t kHandles[] = {0x6B4328u, 0x6B4338u, 0x6F86B8u, 0x6B43B8u};
    for (uint32_t h : kHandles)
    {
        const uint32_t obj = g.ld32(h);
        if (obj != g.ld32(0x701A70u) && g.ld32(obj) != 0)
        {
            g.st32(f.at(0), obj);
            g.st32(f.at(4u), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {f.at(0)});
        }
    }
    call(rdram, ctx, runtime, 0x1D81A0u, {1, 1});
    g.st32(menu + 0x2Cu, 0);
    retVoid(ctx);
}
