// 0x1D1668 OpenTitle_1D1668(mode): *0x339A68 = 1 and 0x180E70() when 0x180F90() is set; 0x1D1598(); *0x339B34 = 0,
// *0x339B30 = mode, 0x1D2DD0(0x339B38, 0x339B3C), 0x1D2E90(0x339B40, 0x339B44), 0x1D12C8(), 0x1D2CC0(), *0x339A64 =
// 1.0f; mode 1 sets *0x339B14 = 0x6A0D38 and runs 0x1D2FF8(0x1D2018, 0), mode 2 sets 0x6A0D48 and runs
// 0x1D3048(0x1D2018, 0); then *0x339B48 = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D1668, OpenTitle_1D1668, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mode = arg(ctx, 0);
    if (call(rdram, ctx, runtime, 0x180F90u, {}) != 0)
    {
        setReg(ctx, 2, 1);
        setReg(ctx, 3, 0x340000u);
        g.st32(0x339A68u, 1);
        call(rdram, ctx, runtime, 0x180E70u, {});
    }
    call(rdram, ctx, runtime, 0x1D1598u, {});
    g.st32(0x339B34u, 0);
    g.st32(0x339B30u, mode);
    call(rdram, ctx, runtime, 0x1D2DD0u, {0x339B38u, 0x339B3Cu});
    call(rdram, ctx, runtime, 0x1D2E90u, {0x339B40u, 0x339B44u});
    call(rdram, ctx, runtime, 0x1D12C8u, {});
    call(rdram, ctx, runtime, 0x1D2CC0u, {});
    ctx->f[0] = 1.0f;
    setReg(ctx, 3, 0x340000u);
    g.stf(0x339A64u, 1.0f);
    const uint32_t now = g.ld32(0x339B30u);
    setReg(ctx, 4, now);
    setReg(ctx, 2, 1);
    if (now == 1)
    {
        g.st32(0x339B14u, 0x6A0D38u);
        call(rdram, ctx, runtime, 0x1D2FF8u, {0x1D2018u, 0});
    }
    else if (now == 2)
    {
        g.st32(0x339B14u, 0x6A0D48u);
        call(rdram, ctx, runtime, 0x1D3048u, {0x1D2018u, 0});
    }
    setReg(ctx, 2, 0x340000u);
    g.st32(0x339B48u, 0);
    retVoid(ctx);
}
