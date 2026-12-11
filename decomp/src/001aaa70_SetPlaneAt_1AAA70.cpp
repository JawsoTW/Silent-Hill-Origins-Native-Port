// 0x1AAA70 SetPlaneAt_1AAA70(self, step): for step 0..400 sets the plane at self +0x90 from self with step / 400
// (SetPathPlane_1AA7F0) and returns self +0x90 when that succeeds, else 0; returns 0 for a step over 400.
// (funcs2 starts it 6 words early, dead tails.)
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x1AAA70, SetPlaneAt_1AAA70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const uint32_t self = arg(ctx, 0);
    const uint32_t step = arg(ctx, 1);
    const Frame frame(ctx, 0x20);
    if (!(step < 0x191u))
        return ret(ctx, 0u);
    setReg(ctx, 3, step >> 1);
    // PS2RECOMP-QUIRK: cvt.s.w, add.s and div.s go through the PS2 float helpers
    if (static_cast<int32_t>(step) < 0)
    {
        // unsigned to float: halve (keeping the low bit), convert, double; not reached for steps up to 400
        setReg(ctx, 2, (step & 1u) | (step >> 1));
        ctx->f[0] = cvtsw(static_cast<int32_t>(reg(ctx, 2)));
        ctx->f[0] = add_s(ctx->f[0], ctx->f[0]);
    }
    else
    {
        setReg(ctx, 2, 1u);
        ctx->f[0] = cvtsw(static_cast<int32_t>(step));
    }
    ctx->f[12] = div_s(ctx->f[0], 400.0f);
    const uint32_t plane = self + 0x90u;
    call(rdram, ctx, runtime, 0x1AA7F0u, {self, plane});
    ret(ctx, reg(ctx, 2) != 0u ? plane : 0u);
}
