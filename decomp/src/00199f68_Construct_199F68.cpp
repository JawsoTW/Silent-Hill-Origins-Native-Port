// 0x199F68 Construct_199F68(obj): clears the words +0x4..+0x30 and +0x40 (+0x20 = 0x68F7A8), vtable 0x699F10 (+0x34,
// over the 0x6A32D0 written first), +0x3C = 0x699EF0, +0x38 = 1, clears the refs +0x48..+0x60 (ClearRef 0x1FEF98)
// and registers the four static names 0x6F8110 / 0x6F8118 / 0x6F8128 / 0x6F8120 (func_1FE690 0x1FE690 with the
// strings 0x699E50 / 0x699E80 / 0x699EA0 / 0x699EC0 and the owner 0x699E70). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x199F68, Construct_199F68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    g.st32(obj + 0x34, 0x6A32D0u);
    g.st32(obj + 0x4, 0);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 0x8, 0);
    g.st32(obj + 0xC, 0);
    g.st32(obj + 0x20, 0x68F7A8u);
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0x1C, 0);
    g.st32(obj + 0x18, 0);
    g.st32(obj + 0x24, 0);
    g.st32(obj + 0x30, 0);
    g.st32(obj + 0x28, 0);
    g.st32(obj + 0x2C, 0);
    g.st32(obj + 0x40, 0);
    g.st32(obj + 0x34, 0x699F10u);
    g.st32(obj + 0x3C, 0x699EF0u);
    g.st32(obj + 0x38, 1);
    setReg(ctx, 2, 1);
    setReg(ctx, 3, 0x699F10u);
    setReg(ctx, 5, 0x699EF0u);
    setReg(ctx, 7, obj + 0x24);
    for (uint32_t off = 0x48; off <= 0x60; off += 8)
        call(rdram, ctx, runtime, 0x1FEF98u, {obj + off});
    constexpr uint32_t kOwner = 0x699E70u;
    call(rdram, ctx, runtime, 0x1FE690u, {0x6F8110u, 0x699E50u, kOwner});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6F8118u, 0x699E80u, kOwner});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6F8128u, 0x699EA0u, kOwner});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6F8120u, 0x699EC0u, kOwner});
    ret(ctx, obj);
}
