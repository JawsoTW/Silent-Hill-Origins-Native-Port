// 0x1FAC58 UpcastIfSameType(info, target, unused, obj): obj when SameNamePtr(info, target) (0x1FABB0) is true,
// else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FAC58, UpcastIfSameType, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 3);
    const uint32_t same = call(rdram, ctx, runtime, 0x1FABB0u);
    ret(ctx, same != 0 ? obj : 0u);
}
