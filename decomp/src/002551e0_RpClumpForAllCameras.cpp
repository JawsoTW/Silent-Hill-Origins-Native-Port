// 0x2551E0 RpClumpForAllCameras(clump, callBack, data) (RenderWare): calls callBack(camera, data) for each camera on
// the clump's camera list (head at clump+0x18; a camera's link sits at the camera plugin offset (gp-0x7A48) + 4 into
// it, next read before each call), stopping when it returns NULL. Returns clump.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2551E0, RpClumpForAllCameras, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint64_t clump = reg64(ctx, 4), callBack = reg64(ctx, 5), data = reg64(ctx, 6);
    const uint32_t head = static_cast<uint32_t>(clump) + 0x18u;
    uint32_t link = g.ld32(head);
    while (link != head)
    {
        const uint32_t next = g.ld32(link);
        const uint32_t linkOffset = g.ld32(reg(ctx, 28) - 0x7A48u) + 4u;
        setReg(ctx, 4, link - linkOffset);
        setReg64(ctx, 5, data);
        call(rdram, ctx, runtime, static_cast<uint32_t>(callBack));
        if (reg64(ctx, 2) == 0)
            break;
        link = next;
    }
    setReg64(ctx, 2, clump);
    ctx->pc = reg(ctx, 31);
}
