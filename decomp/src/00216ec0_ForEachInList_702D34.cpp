// 0x216EC0 ForEachInList_702D34(): for each node of the list at 0x702D34 (node {+0 item, +4 next}): 0x217170(item).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x216EC0, ForEachInList_702D34, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 2, 0x700000u);
    for (uint32_t node = ld32(rdram, 0x702D34u); node != 0; node = ld32(rdram, node + 4u))
        call(rdram, ctx, runtime, 0x217170u, {ld32(rdram, node)});
    retVoid(ctx);
}
