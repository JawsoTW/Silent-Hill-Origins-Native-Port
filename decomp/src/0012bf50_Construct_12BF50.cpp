// 0x12BF50 Construct_12BF50(obj): a constructor: the base constructor func_127718 (0x127718)(obj), then
// the vtables +0x7C = 0x68D198, +0x88 = 0x68D078, +0xC4 = 0x68D038, +0x354 = 0x68D020, +0x74 = 0x68D1B8, +0x30 =
// 0x68D478; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x12BF50, Construct_12BF50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x127718u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x7C, 0x68D198u);
    g.st32(o + 0x88, 0x68D078u);
    g.st32(o + 0xC4, 0x68D038u);
    g.st32(o + 0x354, 0x68D020u);
    g.st32(o + 0x74, 0x68D1B8u);
    g.st32(o + 0x30, 0x68D478u);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
