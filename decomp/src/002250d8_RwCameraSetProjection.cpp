// 0x2250D8 RwCameraSetProjection(camera, mode): mode 1 or 2: camera+0x14 = mode, then 0x2264B8
// RwFrameUpdateObjects(camera->+4) when that is set and 0x223938 UpdateCameraZScale(camera); returns camera. Other
// modes: the error report (0x24A120 DebugPrintf(0x80000003, 0x6AA748) and 0x24A068 FillCurrentSlot of {1, its result}
// on the stack); returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2250D8, RwCameraSetProjection, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t camera = arg(ctx, 0), mode = arg(ctx, 1);
    if (mode < 3 && mode != 0)
    {
        g.st32(camera + 0x14, mode);
        if (const uint32_t frame = g.ld32(camera + 4); frame != 0)
            call(rdram, ctx, runtime, 0x2264B8u, {frame});
        call(rdram, ctx, runtime, 0x223938u, {camera});
        return ret(ctx, camera);
    }
    const Frame f(ctx, 0x30);
    setReg(ctx, 2, 1);
    g.st32(f.at(0), 1);
    const uint32_t r = call(rdram, ctx, runtime, 0x24A120u, {0x80000003u, 0x6AA748u});
    g.st32(f.at(4), r);
    call(rdram, ctx, runtime, 0x24A068u, {f.at(0)});
    ret(ctx, 0);
}
