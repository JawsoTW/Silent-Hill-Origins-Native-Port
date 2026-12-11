// 0x19D988 MoveToFrontOfList_19D988(node): UnlinkIfLinked4_22AFA0 (0x22AFA0)(node), then MoveToListFront_22AF48
// (0x22AF48)(the list at 0x339078, node); returns node
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D988, MoveToFrontOfList_19D988, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t node = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x22AFA0u);
    setReg(ctx, 3, 0x340000u);
    setReg64(ctx, 5, node);
    call(rdram, ctx, runtime, 0x22AF48u, {g.ld32(0x339078u)});
    setReg64(ctx, 2, node);
    retVoid(ctx);
}
