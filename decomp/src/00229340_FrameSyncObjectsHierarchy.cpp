// 0x229340 FrameSyncObjectsHierarchy(frame) (RenderWare): for the frame and each of its siblings (+0x9C): calls the
// sync callback of every object attached to it (object list head frame+0x90, an object's link at object+8, its
// callback at object+0x10; next read after each call), clears the frame's bit 8 (rwFRAMEPRIVATESUBTREESYNCOBJ) in
// +3, then does the same for its children (+0x98).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x229340, FrameSyncObjectsHierarchy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    for (uint32_t frame = arg(ctx, 0); frame != 0; frame = g.ld32(frame + 0x9Cu))
    {
        const uint32_t head = frame + 0x90u;
        for (uint32_t link = g.ld32(head); link != head; link = g.ld32(link))
        {
            const uint32_t object = link - 8u;
            const uint32_t sync = g.ld32(object + 0x10u);
            setReg(ctx, 4, object);
            call(rdram, ctx, runtime, sync);
        }
        const uint8_t flags = g.ld8(frame + 3u) & 0xF7u;
        setReg(ctx, 2, flags);
        g.st8(frame + 3u, flags);
        call(rdram, ctx, runtime, 0x229340u, {g.ld32(frame + 0x98u)});
    }
    ctx->pc = reg(ctx, 31);
}
