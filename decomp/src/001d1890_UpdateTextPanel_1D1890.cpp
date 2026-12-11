// 0x1D1890 UpdateTextPanel_1D1890(buttons, f12 dt): runs the open text panel *0x339B18 (300-byte pages). While it is
// not yet shown (*0x339A68 = 0) and the fade speed *0x339A64 is 0 or more it asks 0x180F90() and, when allowed,
// starts it (0x180E70(), *0x339A68 = 1). The fade *0x339A60 += dt * rate *0x339A5C * speed: at 1 or more it stays 1
// and the speed stops; at 0 or less the panel closes (0x1D1110(), the page and text buffers *0x339B18 / *0x339B20
// freed with 0x2022E0, *0x339B1C cleared, the texture *0x339B10 released with 0x228388). Else buttons 1 / 2 turn
// the page *0x339B34 back / on (of 10, by remainder) and print it (0x314E00(text *0x339B20 with its first halfword
// cleared, 0x6A0CB0, page)); unless *0x339B48 is set, 0x20 = 0x1D11C8(page) and 0x80 = 0x1D1770(0).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1D1890, UpdateTextPanel_1D1890, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t buttons = arg(ctx, 0);
    const float dt = ctx->f[12];
    const uint32_t panel = 0x339B18u, shown = 0x339A68u, speed = 0x339A64u, fade = 0x339A60u, page = 0x339B34u;
    if (g.ld32(panel) == 0)
    {
        ret(ctx, 0x340000u);
        return;
    }
    if (g.ld32(shown) == 0)
    {
        const float s = g.ldf(speed);
        ctx->f[0] = 0.0f;
        ctx->f[1] = s;
        if (setCC(ctx, FPU_C_LE_S(0.0f, s)) && call(rdram, ctx, runtime, 0x180F90u, {}) != 0)
        {
            g.st32(shown, 1);
            call(rdram, ctx, runtime, 0x180E70u, {});
        }
    }
    {
        const float s = g.ldf(speed);
        const float sum = FPU_ADD_S(g.ldf(fade), FPU_MUL_S(FPU_MUL_S(dt, g.ldf(0x339A5Cu)), s));
        g.stf(fade, sum);
        ctx->f[0] = sum;
        ctx->f[2] = s;
        ctx->f[3] = 1.0f;
        if (setCC(ctx, FPU_C_LE_S(1.0f, sum)))
        {
            g.stf(fade, 1.0f);
            g.st32(speed, 0);
        }
        else
        {
            ctx->f[1] = 0.0f;
            if (setCC(ctx, FPU_C_LE_S(sum, 0.0f)))
            {
                const uint32_t open = g.ld32(panel);
                g.stf(speed, 0.0f);
                g.stf(fade, 0.0f);
                if (open == 0)
                {
                    ret(ctx, 0);
                    return;
                }
                call(rdram, ctx, runtime, 0x1D1110u, {});
                call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(panel)});
                g.st32(0x339B1Cu, 0);
                g.st32(panel, 0);
                call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(0x339B20u)});
                g.st32(0x339B20u, 0);
                call(rdram, ctx, runtime, 0x228388u, {g.ld32(0x339B10u)});
                g.st32(0x339B10u, 0);
                retVoid(ctx);
                return;
            }
        }
    }
    auto turn = [&](int32_t by)
    {
        const int32_t next = (static_cast<int32_t>(g.ld32(page)) + by) % 10;
        g.st32(page, static_cast<uint32_t>(next));
        g.st16(g.ld32(0x339B20u), 0);
        const uint32_t at = g.ld32(panel) + g.ld32(page) * 300u;
        setReg(ctx, 8, 0x340000u);
        setReg(ctx, 9, 300u);
        call(rdram, ctx, runtime, 0x314E00u, {g.ld32(0x339B20u), 0x6A0CB0u, at});
    };
    setReg(ctx, 7, 0x340000u);
    if (buttons & 1u)
        turn(9);
    setReg(ctx, 7, 0x340000u);
    if (buttons & 2u)
        turn(11);
    uint32_t busy = g.ld32(0x339B48u);
    if (busy != 0)
    {
        ret(ctx, busy);
        return;
    }
    if (buttons & 0x20u)
        call(rdram, ctx, runtime, 0x1D11C8u, {g.ld32(page)});
    busy = g.ld32(0x339B48u);
    if (busy != 0)
    {
        ret(ctx, busy);
        return;
    }
    if (!(buttons & 0x80u))
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1D1770u, {0});
    retVoid(ctx);
}
