// 0x17B4C8 HandleMessage_17B4C8(obj, msg): with no key (msg->+0xC == 0) returns 1. Otherwise returns 0 unless obj->+0x24
// is set or HasNonZero10_6B4120 (0x1EF8E0)() says no, and the object at the word 0x339168 is in state 0x1B (+0x150);
// then, when func_204530 (0x204530)(key) doesn't find the key, Call2052A8With1 (0x206030)(key, 0); returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17B4C8, HandleMessage_17B4C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    if (g.ld32(msg + 0xC) == 0)
    {
        ret(ctx, 1);
        return;
    }
    if (g.ld32(obj + 0x24) == 0)
    {
        if (call(rdram, ctx, runtime, 0x1EF8E0u) != 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    const uint32_t world = g.ld32(0x339168u);
    if ((g.ld32(world + 0x150) ^ 0x1Bu) != 0)
    {
        ret(ctx, 0);
        return;
    }
    if (call(rdram, ctx, runtime, 0x204530u, {g.ld32(msg + 0xC)}) == 0)
        call(rdram, ctx, runtime, 0x206030u, {g.ld32(msg + 0xC), 0});
    ret(ctx, 1);
}
