// 0x2EA1F8 SetFixedValue (obj, unused, &value): unless obj->+0xF40 is 9: r = 0x1F8088(f12 = value * 65536), then
// 0x2EDD08(obj + 0x2C0, obj + 0xF00, f12 = the bits of r); returns obj (f0 = value when it was 9)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2EA1F8, SetFixedValue, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float value = g.ldf(arg(ctx, 2));
    ctx->f[0] = value;
    if (g.ld32(obj + 0xF40) == 9)
    {
        ret(ctx, obj);
        return;
    }
    ctx->f[12] = mul_s(value, fbits(0x47800000u));
    const uint32_t r = jal(rdram, ctx, runtime, 0x1F8088u);
    ctx->f[12] = fbits(r);
    jal(rdram, ctx, runtime, 0x2EDD08u, {obj + 0x2C0, obj + 0xF00});
    ret(ctx, obj);
}
