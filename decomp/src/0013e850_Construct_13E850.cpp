// 0x13E850 Construct_13E850(obj): a constructor: the base constructor func_13B6A8 (0x13B6A8)(obj), +0xDC,
// +0xEC .. +0xF8, +0x14C .. +0x158, +0x1C4, +0x1C8 = 0, vtables +0x3C = 0x690000, +0x84 = 0x68FEA0, +0x34 =
// 0x690020, +0x48 = 0x68FEE0, the member at +0x1CC set up (func_1FEF98 (0x1FEF98)), +0x44 = 4, the messages 0x6BF880
// and 0x6BF888 registered on obj + 0x38 (func_1FF260 (0x1FF260)(.., 0, 0x8000)), then func_151360 (0x151360)
// (*0x3384FC, obj + 0x44); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13E850, Construct_13E850, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13B6A8u);
    const uint32_t o = static_cast<uint32_t>(obj);
    for (const uint32_t at : {0xDCu, 0xECu, 0xF0u, 0xF4u, 0xF8u, 0x14Cu, 0x150u, 0x154u, 0x158u, 0x1C4u, 0x1C8u})
        g.st32(o + at, 0);
    g.st32(o + 0x3C, 0x690000u);
    g.st32(o + 0x84, 0x68FEA0u);
    g.st32(o + 0x34, 0x690020u);
    g.st32(o + 0x48, 0x68FEE0u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x1CC, 0x68FEA0u, 0x690020u});
    g.st32(o + 0x44, 4);
    call(rdram, ctx, runtime, 0x1FF260u, {o + 0x38, 0x6BF880u, 0, 0x8000});
    call(rdram, ctx, runtime, 0x1FF260u, {o + 0x38, 0x6BF888u, 0, 0x8000});
    call(rdram, ctx, runtime, 0x151360u, {g.ld32(0x3384FCu), o + 0x44});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
