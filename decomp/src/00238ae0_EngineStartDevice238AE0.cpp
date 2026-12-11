// 0x238AE0 EngineStartDevice(): 0x244908(); when 0x23B490() works, ok = 0x23A9F8() != 0. If ok, installs the
// matrix routines (0x24B0B8(0x23B248), 0x24E940(0x23B2C0, 0x23B320, 0x23B3B0, 0x23B408)), else 0x244958().
// Either way resets the identity matrix at 0x735580 (1.0 on the diagonal at +0 / +0x14 / +0x28, 0 elsewhere,
// flags |= 0x20003) and marks 0x6B4174 with 0xDEADDEAD. Returns ok.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x238AE0, EngineStartDevice238AE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    uint32_t ok = 0;
    call(rdram, ctx, runtime, 0x244908u);
    if (call(rdram, ctx, runtime, 0x23B490u) != 0)
        ok = call(rdram, ctx, runtime, 0x23A9F8u) != 0 ? 1 : 0;
    if (ok) {
        call(rdram, ctx, runtime, 0x24B0B8u, {0x23B248u});
        call(rdram, ctx, runtime, 0x24E940u, {0x23B2C0u, 0x23B320u, 0x23B3B0u, 0x23B408u});
    } else {
        call(rdram, ctx, runtime, 0x244958u);
    }
    const uint32_t m = 0x735580u;
    ctx->f[0] = 0.0f;
    ctx->f[1] = 1.0f;
    const uint32_t flags = g.ld32(m + 0xCu) | 0x20003u;
    g.stf(m + 0x30u, 0.0f);
    g.stf(m, 1.0f);
    g.st32(m + 0xCu, flags);
    g.stf(m + 0x28u, 1.0f);
    g.stf(m + 0x14u, 1.0f);
    for (const uint32_t zero : {0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
        g.stf(m + zero, 0.0f);
    g.st32(0x6B4174u, 0xDEADDEADu);
    return ret(ctx, ok);
}
