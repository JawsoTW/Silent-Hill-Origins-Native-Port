// 0x255FC0 RpAtomicSetFrame(atomic, frame) (RenderWare): 0x22B5A8 _rwObjectHasFrameSetFrame(atomic, frame), then
// marks the atomic's world bounding sphere out of date (private flag bit 0, byte at +3). Returns atomic.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x255FC0, RpAtomicSetFrame, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const Guest g{rdram, ctx, runtime};
    const uint64_t atomic = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x22B5A8u);
    const uint32_t privateFlags = static_cast<uint32_t>(atomic) + 3;
    g.st8(privateFlags, static_cast<uint8_t>(g.ld8(privateFlags) | 1));
    setReg64(ctx, 2, atomic);
    retVoid(ctx);
}
