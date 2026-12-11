// 0x225158 RwCameraSetViewWindow(camera, xy): copies the two floats at xy (any alignment) to camera+0x68 and their
// inverses to +0x70 / +0x74; then, if camera->+4 is set, 0x2264B8 RwFrameUpdateObjects(camera->+4). Returns camera.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x225158, RwCameraSetViewWindow, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t camera = arg(ctx, 0);
    g.stu64(camera + 0x68, g.ldu64(arg(ctx, 1)));
    const float ix = div_s(1.0f, g.ldf(camera + 0x68)), iy = div_s(1.0f, g.ldf(camera + 0x6C));
    const uint32_t frame = g.ld32(camera + 4);
    g.stf(camera + 0x70, ix);
    g.stf(camera + 0x74, iy);
    ctx->f[0] = iy;
    if (frame != 0)
        call(rdram, ctx, runtime, 0x2264B8u, {frame});
    ret(ctx, camera);
}
