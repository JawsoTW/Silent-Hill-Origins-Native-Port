// 0x1D1770 EndScene_1D1770(freeAll): sets *0x339B48 = 1; in mode 2 (*0x339B30) it calls method 0xC (vtable at +0x24,
// with 3) of the handle 0x1F4F58(0x1F48D0(), *0x339A3C, 0) when there is one and 0x1D2E38(0, 0). Then 0x1D1110 and
// 0x1D2D10, *0x339A64 = -1.0; with freeAll and a buffer at *0x339B18: 0x1D1110 again, frees *0x339B18 and *0x339B20
// (0x2022E0) and *0x339B10 (0x228388) and clears them and *0x339B1C. Finally 0x180ED8 when *0x339A68 is set
// (cleared first).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D1770, EndScene_1D1770, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t freeAll = arg(ctx, 0);
    g.st32(0x339B48u, 1);
    const uint32_t mode = g.ld32(0x339B30u);
    if (mode == 2)
    {
        const uint32_t name = g.ld32(0x339A3Cu);
        setReg(ctx, 5, 0x340000u);
        setReg(ctx, 6, 2);
        uint32_t h = call(rdram, ctx, runtime, 0x1F48D0u, {});
        setReg(ctx, 6, 0);
        if (h != 0)
        {
            h = call(rdram, ctx, runtime, 0x1F4F58u, {h, name, 0});
            setReg(ctx, 6, h);
            setReg(ctx, 5, 3);
            if (h != 0)
            {
                const uint32_t vt = g.ld32(h + 0x24u);
                const uint32_t off = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 8u))));
                const uint32_t fn = g.ld32(vt + 0xCu);
                setReg(ctx, 2, vt);
                setReg(ctx, 3, fn);
                call(rdram, ctx, runtime, fn, {h + off, 3, h});
            }
        }
        call(rdram, ctx, runtime, 0x1D2E38u, {0, 0});
    }
    else
    {
        setReg(ctx, 2, 2);
        setReg(ctx, 3, 0x340000u);
        setReg(ctx, 5, 0x340000u);
        setReg(ctx, 6, mode);
    }
    call(rdram, ctx, runtime, 0x1D1110u, {});
    call(rdram, ctx, runtime, 0x1D2D10u, {});
    g.stf(0x339A64u, -1.0f);
    ctx->f[0] = -1.0f;
    if (freeAll != 0 && g.ld32(0x339B18u) != 0)
    {
        call(rdram, ctx, runtime, 0x1D1110u, {});
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(0x339B18u)});
        g.st32(0x339B1Cu, 0);
        const uint32_t b = g.ld32(0x339B20u);
        g.st32(0x339B18u, 0);
        call(rdram, ctx, runtime, 0x2022E0u, {b});
        g.st32(0x339B20u, 0);
        call(rdram, ctx, runtime, 0x228388u, {g.ld32(0x339B10u)});
        g.st32(0x339B10u, 0);
    }
    setReg(ctx, 3, 0x340000u);
    const uint32_t pending = g.ld32(0x339A68u);
    setReg(ctx, 2, pending);
    if (pending != 0)
    {
        g.st32(0x339A68u, 0);
        call(rdram, ctx, runtime, 0x180ED8u, {});
    }
    retVoid(ctx);
}
