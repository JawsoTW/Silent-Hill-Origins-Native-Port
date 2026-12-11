// 0x13BDA0 CallGetPart40Ex_13BDA0(obj): res = GetPart40 (0x13C330)(a0 as it came), then obj->+0x88 (64-bit) = res->+0
// (8 bytes), then obj->+0x90 = res->+8, then obj->+0xBC (byte) = 1, then returns obj + 0x88
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13BDA0, CallGetPart40Ex_13BDA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t res = call(rdram, ctx, runtime, 0x13C330u);
    const uint64_t t1 = g.ldu64(res);
    const uint32_t t2 = g.ld32(res + 8);
    g.stu64(obj + 0x88, t1);
    g.st32(obj + 0x90, t2);
    g.st8(obj + 0xBC, 1);
    ret(ctx, obj + 0x88);
}
