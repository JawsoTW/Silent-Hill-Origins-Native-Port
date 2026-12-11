// 0x1A9368 SumParts_1A9368(parts, a, b): the sum of method 0xC (vtable at +0) of each of the parts+0x20 items at parts
// (with a, b), as a float.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A9368, SumParts_1A9368, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t parts = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    float sum = 0.0f;
    const uint32_t count = g.ld32(parts + 0x20u);
    setReg(ctx, 2, static_cast<int32_t>(count) <= 0 ? count : 0u); // what the loop test leaves in v0
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(parts + 0x20u)); ++i)
    {
        const uint32_t item = g.ld32(parts + static_cast<uint32_t>(i) * 4u);
        const uint32_t vt = g.ld32(item);
        call(rdram, ctx, runtime, g.ld32(vt + 0xCu),
             {item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 8u)))), a, b, item});
        sum = FPU_ADD_S(sum, ctx->f[0]);
        setReg(ctx, 2, 0);
    }
    fret(ctx, sum);
}
