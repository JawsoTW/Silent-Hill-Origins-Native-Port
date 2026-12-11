// 0x11F2E0 Construct_11F2E0(obj): a constructor: the base constructor func_127718 (0x127718)(obj), then the
// vtables +0x7C = 0x68B7F8, +0x88 = 0x68B6D8, +0xC4 = 0x68B698, +0x354 = 0x68B680, +0x74 = 0x68B818, +0x30 =
// 0x68BAD8, and +0x2D9C, +0x2DA0, +0x2DA4, +0x2D90, +0x2D94, +0x2DAC = 0; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11F2E0, Construct_11F2E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x127718u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x7C, 0x68B7F8u);
    g.st32(o + 0x88, 0x68B6D8u);
    g.st32(o + 0xC4, 0x68B698u);
    g.st32(o + 0x354, 0x68B680u);
    g.st32(o + 0x74, 0x68B818u);
    g.st32(o + 0x30, 0x68BAD8u);
    g.st32(o + 0x2D9C, 0);
    g.st32(o + 0x2DA0, 0);
    g.st32(o + 0x2DA4, 0);
    g.st32(o + 0x2D90, 0);
    g.st32(o + 0x2D94, 0);
    g.st32(o + 0x2DAC, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
