// 0x250638 RpHAnimHierarchyAttach(hierarchy) (RenderWare HAnim): finds the frame of every node under the
// hierarchy's parent frame (+0x14): 0x24FA40(parentFrame, hierarchy). Returns hierarchy.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x250638, RpHAnimHierarchyAttach, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const Guest g{rdram, ctx, runtime};
    const uint64_t hierarchy = reg64(ctx, 4);
    setReg64(ctx, 5, hierarchy);
    setReg(ctx, 4, g.ld32(static_cast<uint32_t>(hierarchy) + 0x14));
    call(rdram, ctx, runtime, 0x24FA40u);
    setReg64(ctx, 2, hierarchy);
    retVoid(ctx);
}
