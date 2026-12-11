// 0x147A30 RefreshThenFinish_147A30(obj): CallIfFieldC_13B928 (0x13B928)(obj); then when obj->+0xDC is set,
// func_107C40 (0x107C40)(obj + 0x4C) and returns what that returns; else returns 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x147A30, RefreshThenFinish_147A30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x13B928u);
    const uint32_t count = g.ld32(obj + 0xDC);
    setReg(ctx, 2, count);
    if (count != 0)
        call(rdram, ctx, runtime, 0x107C40u, {obj + 0x4C});
    retVoid(ctx);
}
