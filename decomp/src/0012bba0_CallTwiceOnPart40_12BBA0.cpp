// 0x12BBA0 CallTwiceOnPart40_12BBA0(obj): func_124650 (0x124650)(obj + 0x40), then SetFlag1C8_1019E0
// (0x1019E0)(obj + 0x40); returns what the second returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x12BBA0, CallTwiceOnPart40_12BBA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t part = arg(ctx, 0) + 0x40;
    call(rdram, ctx, runtime, 0x124650u, {part});
    call(rdram, ctx, runtime, 0x1019E0u, {part});
    retVoid(ctx);
}
