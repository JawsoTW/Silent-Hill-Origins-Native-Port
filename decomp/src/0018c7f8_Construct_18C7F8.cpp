// 0x18C7F8 Construct_18C7F8(obj, owner): base constructor Construct_13C168 (0x13C168)(obj, owner), vtables 0x6991E8
// (+0x3C) / 0x699208 (+0x34), +0x44 = 6, +0x48 = 0x12, +0xB4 = 10.0, +0xB8 = +0xBC = +0xC0 = 1.0, +0xE4 = 1, the
// rest 0; makes its two parts (Call1FE338_6A3640 (0x200F70)(owner, obj + 0x38, 6, 0x12, 1) into +0x64,
// Call1FE428_6A3640 (0x200F90)(1, owner, obj + 0x38) into +0x68) and uses the first one's +4 (ReplaceField40_13C2A8
// (0x13C2A8)(obj, it)). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18C7F8, Construct_18C7F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t owner = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    call(rdram, ctx, runtime, 0x13C168u);
    for (uint32_t off = 0x4C; off <= 0x80; off += 4)
        g.st32(obj + off, 0);
    for (uint32_t off : {0xA4u, 0xA8u, 0xACu, 0xB0u, 0xC4u, 0xCCu, 0xD0u, 0xE8u})
        g.st32(obj + off, 0);
    g.st32(obj + 0x34, 0x699208u);
    g.st32(obj + 0x48, 0x12);
    g.stf(obj + 0xB4, 10.0f);
    g.stf(obj + 0xC0, 1.0f);
    g.st32(obj + 0xE4, 1);
    g.stf(obj + 0xB8, 1.0f);
    g.stf(obj + 0xBC, 1.0f);
    g.st32(obj + 0x44, 6);
    g.st32(obj + 0x3C, 0x6991E8u);
    ctx->f[0] = 1.0f;
    ctx->f[1] = 10.0f;
    setReg(ctx, 2, 0x6991E8u);
    setReg(ctx, 3, 0x699208u);
    setReg64(ctx, 4, owner);
    setReg(ctx, 5, obj + 0x38);
    setReg(ctx, 6, 6);
    setReg(ctx, 7, 0x12);
    setReg(ctx, 8, 1);
    g.st32(obj + 0x64, call(rdram, ctx, runtime, 0x200F70u));
    setReg(ctx, 4, 1);
    setReg64(ctx, 5, owner);
    setReg(ctx, 6, obj + 0x38);
    g.st32(obj + 0x68, call(rdram, ctx, runtime, 0x200F90u));
    const uint32_t first = g.ld32(obj + 0x64);
    setReg(ctx, 2, first);
    call(rdram, ctx, runtime, 0x13C2A8u, {obj, g.ld32(first + 4)});
    ret(ctx, obj);
}
