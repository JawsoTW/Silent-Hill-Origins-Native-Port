// 0x13F368 Construct_13F368(obj): a constructor: the base constructor func_100000 (0x100000)(obj), +0x310,
// +0x320, +0x324, +0x328, +0x32C, +0x380 = 0, vtables +0x3C = 0x690248, +0x48 = 0x690128, +0x84 = 0x6900E8, +0x34 =
// 0x690268, func_13ECD8 (0x13ECD8)(obj), then the messages *0x6BF880 and *0x6BF888 registered on obj + 0x38
// (func_1FF260 (0x1FF260)(obj + 0x38, message, 0, 0x8000)); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13F368, Construct_13F368, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x100000u);
    const uint32_t o = static_cast<uint32_t>(obj);
    for (const uint32_t at : {0x310u, 0x320u, 0x324u, 0x328u, 0x32Cu, 0x380u})
        g.st32(o + at, 0);
    g.st32(o + 0x3C, 0x690248u);
    g.st32(o + 0x48, 0x690128u);
    g.st32(o + 0x84, 0x6900E8u);
    g.st32(o + 0x34, 0x690268u);
    call(rdram, ctx, runtime, 0x13ECD8u, {o, 0x6900E8u, 0x690268u});
    call(rdram, ctx, runtime, 0x1FF260u, {o + 0x38, 0x6BF880u, 0, 0x8000});
    call(rdram, ctx, runtime, 0x1FF260u, {o + 0x38, 0x6BF888u, 0, 0x8000});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
