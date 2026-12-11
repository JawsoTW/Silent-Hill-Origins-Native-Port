// 0x183A90 StepCamera_183A90(cam): by state +0x9C: 1 and 2 update the camera's clump (func_275930 (0x275930) on
// cam->+0xA0->+0x20, func_250BC8 (0x250BC8)(cam->+0xA0)) and its view angle (UpdateFov_183F20 (0x183F20)); 1 also
// selects it (Select_113D00 (0x113D00)(cam->+0x4C, cam, 0)) and moves on to state 2 (returns 2). State 3 sends the
// sound handle at 0x6CBCF8 the message {handle, cam + 0x8C} (NotifyAndRelease (0x1FF460), unless it is the null one at
// 0x701A70 or empty), goes back to state 0 and leaves the list 0x6F8880 (ReleaseRef (0x1FEC30)(cam + 0x38, list)).
// States below 1 return 1; others return 0x6D0000 (what the game leaves in v0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x183A90, StepCamera_183A90, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t camWhole = reg64(ctx, 4);
    const uint32_t cam = static_cast<uint32_t>(camWhole);
    const Frame frame(ctx, 0x30);
    const int32_t state = static_cast<int32_t>(g.ld32(cam + 0x9C));
    if (state == 1 || state == 2)
    {
        call(rdram, ctx, runtime, 0x275930u, {g.ld32(g.ld32(cam + 0xA0) + 0x20)});
        call(rdram, ctx, runtime, 0x250BC8u, {g.ld32(cam + 0xA0)});
        setReg64(ctx, 4, camWhole);
        call(rdram, ctx, runtime, 0x183F20u);
        if (state == 2)
            return retVoid(ctx);
        setReg(ctx, 4, g.ld32(cam + 0x4C));
        setReg64(ctx, 5, camWhole);
        setReg(ctx, 6, 0);
        call(rdram, ctx, runtime, 0x113D00u);
        g.st32(cam + 0x9C, 2);
        return ret(ctx, 2u);
    }
    if (state < 2)
        return ret(ctx, 1u);
    if (state != 3)
        return ret(ctx, 0x6D0000u);
    const uint32_t handle = g.ld32(0x6CBCF8u);
    if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
    {
        const uint32_t pair = frame.at(0);
        g.st32(pair, handle);
        g.st32(pair + 4, cam + 0x8C);
        call(rdram, ctx, runtime, 0x1FF460u, {pair});
    }
    g.st32(cam + 0x9C, 0);
    call(rdram, ctx, runtime, 0x1FEC30u, {cam + 0x38, 0x6F8880u});
    retVoid(ctx);
}
