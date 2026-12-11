// 0x229528 FrameSyncHierarchyLTM(frame, flags) (RenderWare, _rwFrameSyncHierarchyLTM): for the frame and each of
// its siblings (+0x9C), with flags = the caller's flags | the frame's own dirty flags (+3): if bit 4 (rwFRAMEPRIVATE
// SUBTREESYNCLTM) is set, rebuilds its LTM (+0x50) = modelling matrix (+0x10) times the parent's (+4) LTM through
// 0x24B670 and clears the bit; then does the same for its children (+0x98) with those flags. v0 is left as the
// game leaves it (the last flags byte read, or what the last call returned).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x229528, FrameSyncHierarchyLTM, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint64_t callerFlags = reg64(ctx, 5);
    for (uint32_t frame = arg(ctx, 0); frame != 0; frame = g.ld32(frame + 0x9Cu))
    {
        setReg(ctx, 2, g.ld8(frame + 3u));
        const uint64_t flags = callerFlags | reg64(ctx, 2);
        if (flags & 4u)
        {
            call(rdram, ctx, runtime, 0x24B670u, {frame + 0x50u, frame + 0x10u, g.ld32(frame + 4u) + 0x50u});
            g.st8(frame + 3u, g.ld8(frame + 3u) & 0xFBu);
        }
        setReg64(ctx, 5, flags);
        call(rdram, ctx, runtime, 0x229528u, {g.ld32(frame + 0x98u)});
    }
    ctx->pc = reg(ctx, 31);
}
