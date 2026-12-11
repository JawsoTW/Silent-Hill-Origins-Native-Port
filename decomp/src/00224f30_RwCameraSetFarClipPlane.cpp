// 0x224F30 RwCameraSetFarClipPlane(camera, f12): camera+0x84 (far) = f12, then 0x223938 UpdateCameraZScale(camera).
// Then, if the camera has a frame (+4), 0x2264B8 RwFrameUpdateObjects(frame). Returns camera.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x224F30, RwCameraSetFarClipPlane, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t camera = arg(ctx, 0);
    g.stf(camera + 0x84, farg(ctx, 0));
    call(rdram, ctx, runtime, 0x223938u, {camera});
    if (const uint32_t frame = g.ld32(camera + 4); frame != 0)
        call(rdram, ctx, runtime, 0x2264B8u, {frame});
    ret(ctx, camera);
}
