// 0x178AC8 BeginCameraAt_178AC8(obj, view): puts obj->+0x5C (when set) and obj->+0x58 at the position of the camera
// view->+0xC (its frame ->+4, position at +0x40; func_252B00 (0x252B00)(it, &position)), AttachToCAtGp7A08
// (0x25E440)(obj->+0x58, camera), then returns RwCameraBeginUpdate (0x224E88)(camera) != 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x178AC8, BeginCameraAt_178AC8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), view = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cameraFrame = g.ld32(g.ld32(view + 0xC) + 4);
    const uint32_t other = g.ld32(obj + 0x5C);
    const uint64_t xy = g.ldu64(cameraFrame + 0x40); // ldl / ldr
    const uint32_t z = g.ld32(cameraFrame + 0x48);
    g.stu64(frame.at(0), xy); // sdl / sdr
    g.st32(frame.at(8), z);
    if (other != 0)
        call(rdram, ctx, runtime, 0x252B00u, {other, frame.at(0)});
    call(rdram, ctx, runtime, 0x252B00u, {g.ld32(obj + 0x58), frame.at(0)});
    call(rdram, ctx, runtime, 0x25E440u, {g.ld32(obj + 0x58), g.ld32(view + 0xC)});
    const uint32_t ok = call(rdram, ctx, runtime, 0x224E88u, {g.ld32(view + 0xC)});
    ret(ctx, ok != 0 ? 1u : 0u);
}
