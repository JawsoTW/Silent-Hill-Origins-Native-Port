// 0x1BB078 ShowGauge_1BB078(gauge, src): 0x1BB1D8(gauge, src) with f12 = src+4, f13 = the current value and f14 =
// the maximum (+0xBDC / +0xBD8 of src+0x14); then sets the colour of its sprite (+0x284, method +0xD0/+0xD4 of
// its vtable +0x258): 0x69D7D0 when it is full (max - current < 0.01), else 0x69D7D8 with its alpha raised by up
// to half when the current value is at most half of the maximum, else 0x69D780.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1BB078, ShowGauge_1BB078, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gauge = arg(ctx, 0), src = arg(ctx, 1);
    Frame f(ctx, 0x40);
    g.st64(f.at(0x10u), reg64(ctx, 31)); // the prologue's saves, which the colour method sees next to the colour
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x20u), q[0]);
        g.st64(f.at(0x28u), q[1]);
    }
    g.stf(f.at(0x38u), ctx->f[21]);
    g.stf(f.at(0x30u), ctx->f[20]);
    const uint32_t values = g.ld32(src + 0x14u);
    const float max = g.ldf(values + 0xBD8u), cur = g.ldf(values + 0xBDCu);
    ctx->f[12] = g.ldf(src + 4u);
    ctx->f[14] = max;
    ctx->f[13] = cur;
    call(rdram, ctx, runtime, 0x1BB1D8u, {gauge, src});
    auto setColour = [&](uint32_t colour)
    {
        const uint32_t sprite = g.ld32(gauge + 0x284u);
        const uint32_t vt = g.ld32(sprite + 0x258u);
        const uint32_t self = sprite + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0xD0u)));
        call(rdram, ctx, runtime, g.ld32(vt + 0xD4u), {self, colour, sprite});
    };
    const float gap = FPU_SUB_S(max, cur);
    if (FPU_C_OLT_S(gap, 0.01f))
    {
        setColour(0x69D7D0u);
        retVoid(ctx);
        return;
    }
    const float percent = FPU_MUL_S(FPU_DIV_S(cur, max), 100.0f);
    ctx->f[13] = 50.0f;
    if (!FPU_C_OLE_S(percent, 50.0f))
    {
        setColour(0x69D780u);
        retVoid(ctx);
        return;
    }
    g.st32(f.at(0), g.ld32(0x69D7D8u));
    const float boost = FPU_DIV_S(FPU_SUB_S(50.0f, percent), 50.0f);
    const float half = FPU_MUL_S(static_cast<float>(static_cast<int32_t>(g.ld8(f.at(3u)))), 0.5f);
    const float alpha = FPU_ADD_S(half, FPU_MUL_S(half, boost));
    g.st8(f.at(3u), static_cast<uint8_t>(cvtWS(alpha)));
    setColour(f.at(0));
    retVoid(ctx);
}
