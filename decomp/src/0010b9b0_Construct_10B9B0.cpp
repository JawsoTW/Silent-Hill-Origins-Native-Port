// 0x10B9B0 Construct_10B9B0(obj): a constructor: the base constructor func_13C168 (0x13C168)(obj), vtables
// +0x34 = 0x689DE8 and +0x3C = 0x689DC8, the members at +0x44 and +0x4C set up (func_1FEF98 (0x1FEF98)) and twice
// cleared (func_1FEFE0 (0x1FEFE0)(member, 0)), +0x54, +0x58, +0x5C, +0x60 = 0, then the message *0x6F8880 registered
// on obj + 0x38 (func_1FF260 (0x1FF260)(.., 0, 0x8000)); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10B9B0, Construct_10B9B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13C168u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x34, 0x689DE8u);
    g.st32(o + 0x3C, 0x689DC8u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x44});
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x4C});
    call(rdram, ctx, runtime, 0x1FEFE0u, {o + 0x44, 0});
    call(rdram, ctx, runtime, 0x1FEFE0u, {o + 0x4C, 0});
    g.st32(o + 0x54, 0);
    call(rdram, ctx, runtime, 0x1FEFE0u, {o + 0x44, 0});
    call(rdram, ctx, runtime, 0x1FEFE0u, {o + 0x4C, 0});
    g.st32(o + 0x58, 0);
    g.st32(o + 0x5C, 0);
    g.st32(o + 0x60, 0);
    call(rdram, ctx, runtime, 0x1FF260u, {o + 0x38, 0x6F8880u, 0, 0x8000});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
