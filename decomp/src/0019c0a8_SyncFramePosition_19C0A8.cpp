// 0x19C0A8 SyncFramePosition_19C0A8(obj, matrix): when matrix is set, RwFrameTransform (0x2267A0)(the frame
// obj->+0x3C->+4, matrix, 0 = replace); copies the frame's position (its +0x40 .. +0x4B) to obj->+0x40's +0x70 ..
// +0x7B; then CallHandlerEntry (0x2D9BE8)(obj->+0x40->+0x48, 0, 1, frame + 0x40) when that is set
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19C0A8, SyncFramePosition_19C0A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (reg64(ctx, 5) != 0)
    {
        setReg(ctx, 4, g.ld32(g.ld32(obj + 0x3C) + 4));
        setReg(ctx, 6, 0);
        call(rdram, ctx, runtime, 0x2267A0u); // a1 = matrix as it came
    }
    const uint32_t target = g.ld32(obj + 0x40);
    const uint32_t frame = g.ld32(g.ld32(obj + 0x3C) + 4);
    const uint64_t xy = g.ldu64(frame + 0x40); // ldl / ldr: any alignment
    const uint32_t z = g.ld32(frame + 0x48);
    g.stu64(target + 0x70, xy); // sdl / sdr
    g.st32(target + 0x78, z);
    setReg(ctx, 2, frame);
    setReg64(ctx, 3, xy);
    const uint32_t handler = g.ld32(g.ld32(obj + 0x40) + 0x48);
    setReg(ctx, 5, 0);
    if (handler != 0)
        call(rdram, ctx, runtime, 0x2D9BE8u, {handler, 0, 1, g.ld32(g.ld32(obj + 0x3C) + 4) + 0x40});
    retVoid(ctx);
}
