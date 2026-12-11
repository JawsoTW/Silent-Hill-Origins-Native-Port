// 0x225270 CreateObject225270() (an RwCamera-style object, type byte 4): takes one off the module's free list
// (module offset at 0x6B3E80, hint 0x30005), clears its header and links, sets its callbacks (+0x10 0x224BD8,
// +0x1C 0x224CA0, +0x18 0x224CF8), +0x14 = 1 and its view numbers (+0x68..+0x74 1.0, +0x78 / +0x7C 0, +0x80 0.05
// near, +0x84 10 far, +0x88 5), runs the plugin constructors (0x223938) and puts it in the list at 0x5C02D0
// (0x24E560). NULL when the free list is empty.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x225270, CreateObject225270, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    const uint32_t module = g.ld32(0x6B3E80u) + rw_engine::kGlobals;
    const uint32_t object = call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc), {g.ld32(module), 0x30005u});
    if (object == 0)
        return ret(ctx, 0);
    const float one = asFloat(0x3F800000u), zero = 0.0f, nearZ = asFloat(0x3D4CCCCDu), farZ = asFloat(0x41200000u),
                five = asFloat(0x40A00000u);
    ctx->f[0] = one;
    ctx->f[1] = five;
    ctx->f[2] = zero;
    ctx->f[3] = nearZ;
    ctx->f[4] = farZ;
    g.st8(object + 1u, 0);
    g.st8(object + 2u, 0);
    g.st8(object + 3u, 0);
    g.st32(object + 4u, 0);
    g.st32(object + 0x60u, 0);
    g.st32(object + 0x64u, 0);
    g.st8(object, 4);
    g.st32(object + 0x10u, 0x224BD8u);
    g.st32(object + 0x1Cu, 0x224CA0u);
    g.stf(object + 0x70u, one);
    g.stf(object + 0x78u, zero);
    g.stf(object + 0x80u, nearZ);
    g.stf(object + 0x84u, farZ);
    g.stf(object + 0x88u, five);
    g.st32(object + 0x14u, 1);
    g.stf(object + 0x6Cu, one);
    g.stf(object + 0x68u, one);
    g.stf(object + 0x74u, one);
    g.stf(object + 0x7Cu, zero);
    g.st32(object + 0x18u, 0x224CF8u);
    setReg(ctx, 2, 0x224CF8u);
    call(rdram, ctx, runtime, 0x223938u, {object, 0x224BD8u, 4u, 1u});
    g.st32(object + 0x2Cu, 0);
    call(rdram, ctx, runtime, 0x24E560u, {0x5C02D0u, object});
    return ret(ctx, object);
}
