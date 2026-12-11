// 0x17B580 SpawnFromMessage_17B580(unused, msg): looks up msg->+0xC (func_204530 (0x204530)); when found,
// func_203A40 (0x203A40)(it, msg->+0x10, 0, 0, 0, 0) gives a record whose first word is the object; then
// ClearIfZero_339CEC (0x1D75D8)() and func_177828 (0x177828)(that object, msg->+0x10). Returns 1, or 0 when not
// found.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17B580, SpawnFromMessage_17B580, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x204530u, {g.ld32(msg + 0xC)});
    const uint64_t found = reg64(ctx, 2);
    if (found == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg64(ctx, 4, found);
    setReg(ctx, 5, g.ld32(msg + 0x10));
    setReg(ctx, 6, 0);
    setReg(ctx, 7, 0);
    setReg(ctx, 8, 0);
    setReg(ctx, 9, 0);
    const uint32_t record = call(rdram, ctx, runtime, 0x203A40u);
    const uint32_t object = g.ld32(record);
    call(rdram, ctx, runtime, 0x1D75D8u); // a0 left as func_203A40 left it
    call(rdram, ctx, runtime, 0x177828u, {object, g.ld32(msg + 0x10)});
    ret(ctx, 1);
}
