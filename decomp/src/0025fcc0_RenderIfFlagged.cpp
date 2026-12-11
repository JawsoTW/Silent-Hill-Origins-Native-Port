// 0x25FCC0 RenderIfFlagged(obj, frame): when the object's flag byte (+2) shares a bit with the current camera's
// byte +0x62 (camera at 0x6B3630), or, with no camera, has bit 0 set, calls 0x261F38(obj, frame + 0x10) with
// f12 / f13 = the frame's floats +0x50 / +0x54. Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25FCC0, RenderIfFlagged, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj), frame = arg(ctx, 1);
    const uint32_t camera = g.ld32(0x6B3630u);
    const bool draw = camera != 0 ? (g.ld8(o + 2) & g.ld8(camera + 0x62)) != 0 : (g.ld8(o + 2) & 1) != 0;
    if (draw)
    {
        ctx->f[13] = g.ldf(frame + 0x54);
        ctx->f[12] = g.ldf(frame + 0x50);
        setReg64(ctx, 4, obj);
        call(rdram, ctx, runtime, 0x261F38u, {o, frame + 0x10});
    }
    setReg64(ctx, 2, obj);
    ctx->pc = reg(ctx, 31);
}
