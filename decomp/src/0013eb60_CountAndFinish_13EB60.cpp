// 0x13EB60 CountAndFinish_13EB60(obj): obj->+0xDC += 1; when it reaches obj->+0xD8, obj->+0x80 = 1 and
// func_107C40 (0x107C40)(obj + 0x4C) (and returns what that returns); else returns the new count
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13EB60, CountAndFinish_13EB60, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t count = g.ld32(obj + 0xDC) + 1;
    const uint32_t total = g.ld32(obj + 0xD8);
    setReg(ctx, 3, total);
    setReg(ctx, 2, count);
    g.st32(obj + 0xDC, count);
    if (count == total)
    {
        g.st32(obj + 0x80, 1);
        setReg(ctx, 2, 1);
        call(rdram, ctx, runtime, 0x107C40u, {obj + 0x4C});
    }
    retVoid(ctx);
}
