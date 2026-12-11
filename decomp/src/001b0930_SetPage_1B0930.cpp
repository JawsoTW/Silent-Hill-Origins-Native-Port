// 0x1B0930 SetPage_1B0930(menu, page, item, keep, release): unless page is set and the menu is not on page 0x1C,
// runs 0x18B320(*0x338ACC), 0x190260(*0x338B2C) and 0x17EA18(), then each of the 29 pages (+0x15C..) that exists
// gets its method +0x80/+0x84. Only on page 0x1B or 0x1C it goes on: the handle *0x6BF050 goes through 0x1FF460
// unless it is the global *0x701A70 or empty, +0x150 = page and +0x158 = that page; with keep 0x1B2808(menu, 1)
// and on page 1 0x1B2BD8(menu); 0x1AFA18(menu, keep, release); and with item the current item +0x154 gets its
// method +0xC8/+0xCC(item).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B0930, SetPage_1B0930, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), page = arg(ctx, 1);
    const uint64_t pageSet = reg64(ctx, 5), keep = reg64(ctx, 7), release = reg64(ctx, 8);
    const uint64_t itemSet = reg64(ctx, 6);
    Frame f(ctx, 0x90);
    g.st64(f.at(0x10u), reg64(ctx, 31)); // the prologue's saves, which 0x1FF460 sees next to the handle
    {
        uint64_t q[14];
        std::memcpy(q, &ctx->r[16], 112);
        const uint32_t at[7] = {0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s6
        for (uint32_t k = 0; k < 7; ++k)
        {
            g.st64(f.at(at[k]), q[k * 2]);
            g.st64(f.at(at[k] + 8u), q[k * 2 + 1]);
        }
    }
    if (pageSet == 0 || g.ld32(menu + 0x150u) == 0x1Cu)
    {
        call(rdram, ctx, runtime, 0x18B320u, {g.ld32(0x338ACCu)});
        call(rdram, ctx, runtime, 0x190260u, {g.ld32(0x338B2Cu)});
        call(rdram, ctx, runtime, 0x17EA18u, {});
        for (uint32_t k = 0; k < 29; ++k)
        {
            const uint32_t p = g.ld32(menu + 0x15Cu + k * 4u);
            setReg(ctx, 5, p);
            if (p == 0)
                continue;
            const uint32_t vt = g.ld32(p + 0x258u);
            call(rdram, ctx, runtime, g.ld32(vt + 0x84u), {p + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x80u))), p});
        }
    }
    if (g.ld32(menu + 0x150u) - 0x1Bu >= 2u)
    {
        ret(ctx, 0x6C0000u);
        return;
    }
    const uint32_t handle = g.ld32(0x6BF050u);
    setReg(ctx, 5, handle);
    if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
    {
        g.st32(f.at(0), handle);
        g.st32(f.at(4u), 0);
        call(rdram, ctx, runtime, 0x1FF460u, {f.at(0)});
    }
    const uint32_t shown = g.ld32(menu + (page << 2) + 0x15Cu);
    g.st32(menu + 0x150u, page);
    g.st32(menu + 0x158u, shown);
    if (keep != 0)
    {
        call(rdram, ctx, runtime, 0x1B2808u, {menu, 1});
        if (pageSet == 1)
        {
            setReg64(ctx, 5, keep);
            call(rdram, ctx, runtime, 0x1B2BD8u, {menu});
        }
    }
    setReg64(ctx, 5, keep);
    setReg64(ctx, 6, release);
    call(rdram, ctx, runtime, 0x1AFA18u, {menu});
    const uint32_t current = itemSet != 0 ? g.ld32(menu + 0x154u) : 0u;
    if (current != 0)
    {
        const uint32_t vt = g.ld32(current + 0x258u);
        setReg64(ctx, 5, itemSet);
        setReg(ctx, 6, current);
        call(rdram, ctx, runtime, g.ld32(vt + 0xCCu), {current + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0xC8u)))});
    }
    retVoid(ctx);
}
