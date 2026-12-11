// 0x1C3228 InitOptions_1C3228(menu): sets up its 27 option rows (0x34 bytes from +0x290: +0 float, +4 hidden,
// +8 type, +0x30 shown). Rows 0-9 and 10-12 take the default value +0x26C, 0x1C3838(menu, i) and their values
// 0x1C33D0(menu, i, type) with f12 = 0x17E428(i) (i + 3 for rows 10-12); types 0 (2 for rows 7 and 8; row 6 sets
// 3) and 1. Rows 13-26 are hidden type 4 and only shown when 0x180720(i - 13) has them: 0x1C3838(menu, i) and
// value +0x280; else their value and shown word are cleared.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C3228, InitOptions_1C3228, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xA0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    for (int32_t i = 0; i < 27; ++i)
    {
        const uint32_t off = static_cast<uint32_t>(i) * 0x34u;
        const uint32_t row = menu + 0x298u + off; // the type word; value at -8, hidden at -4, shown at +0x28
        const uint32_t idx = static_cast<uint32_t>(i);
        if (i < 13)
        {
            if (i >= 10)
                g.st32(row, 1);
            g.st32(row - 4u, 0);
            const float def = g.ldf(menu + 0x26Cu);
            g.st32(row + 0x28u, 1);
            g.stf(row - 8u, def);
            ctx->f[0] = def;
            call(rdram, ctx, runtime, 0x1C3838u, {menu, idx});
            call(rdram, ctx, runtime, 0x17E428u, {i < 10 ? idx : idx + 3u});
            if (i < 10)
            {
                if (i == 7 || i == 8)
                    g.st32(row, 2);
                else if (i == 6)
                    g.st32(menu + 0x3D0u, 3);
                else
                    g.st32(row, 0);
                setReg(ctx, 3, menu + 0x298u);
            }
            ctx->f[12] = ctx->f[0];
            call(rdram, ctx, runtime, 0x1C33D0u, {menu, idx, g.ld32(row)});
            continue;
        }
        g.st32(row - 4u, 1);
        g.st32(row, 4);
        setReg(ctx, 5, idx);
        if (call(rdram, ctx, runtime, 0x180720u, {idx - 13u}) == 0)
        {
            g.st32(menu + 0x2C0u + off, 0);
            g.st32(menu + 0x290u + off, 0);
        }
        else
        {
            g.st32(row + 0x28u, 1);
            call(rdram, ctx, runtime, 0x1C3838u, {menu, idx});
            ctx->f[0] = g.ldf(menu + 0x280u);
            g.stf(row - 8u, ctx->f[0]);
        }
    }
    ret(ctx, 0);
}
