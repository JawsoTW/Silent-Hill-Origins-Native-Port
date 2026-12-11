// 0x13B640 CallGetPart40Ex_13B640(obj): res = GetPart40_13C340 (0x13C340)(a0 as it came), then *obj (64-bit) =
// res->+0 (8 bytes), then obj->+8 = res->+8, then obj->+0xC = 0; returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13B640, CallGetPart40Ex_13B640, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    const uint32_t res = call(rdram, ctx, runtime, 0x13C340u);
    const uint64_t t1 = g.ldu64(res);
    const uint32_t t2 = g.ld32(res + 8);
    g.stu64(obj, t1);
    g.st32(obj + 8, t2);
    g.st32(obj + 0xC, 0);
    retVoid(ctx);
}
