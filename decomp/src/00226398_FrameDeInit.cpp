// 0x226398 FrameDeInit(frame) (RenderWare): runs the frame plugins' destructors (0x24E5F8 with the frame plugin
// registry 0x5C0400), then, if the frame is on the dirty list (privateFlags +3, bits 0-1), takes it off (links at +8
// next / +0xC prev). v0 is the next link in that case, else what the callee returned.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x226398, FrameDeInit, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t frame = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x24E5F8u, {0x5C0400u, frame});
    const uint32_t dirty = g.ld8(frame + 3u) & 3u;
    setReg(ctx, 3, dirty);
    if (dirty == 0)
        return retVoid(ctx);
    const uint32_t next = g.ld32(frame + 8u), prev = g.ld32(frame + 0xCu);
    g.st32(prev, next); // prev->next = next
    // next->prev = prev, both links read again after that store, as the game does
    const uint32_t prevAgain = g.ld32(frame + 0xCu), nextAgain = g.ld32(frame + 8u);
    g.st32(nextAgain + 4u, prevAgain);
    setReg(ctx, 3, prev);
    ret(ctx, nextAgain);
}
