// 0x224EA8 RwCameraSetViewOffset(camera, xy): copies the two floats at xy (any alignment) to camera+0x78. Then, if the
// camera has a frame (+4), 0x2264B8 RwFrameUpdateObjects(frame). Returns camera.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x224EA8, RwCameraSetViewOffset, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t camera = arg(ctx, 0);
    g.stu64(camera + 0x78, g.ldu64(arg(ctx, 1)));
    if (const uint32_t frame = g.ld32(camera + 4); frame != 0)
        call(rdram, ctx, runtime, 0x2264B8u, {frame});
    ret(ctx, camera);
}
