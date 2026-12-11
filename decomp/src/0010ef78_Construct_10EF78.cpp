// 0x10EF78 Construct_10EF78(obj, x): a constructor: the base constructor func_13C168 (0x13C168)(obj, x), the
// member at +0x44 set up (func_10F140 (0x10F140)), vtables +0x3C = 0x68A240, +0x34 = 0x68A260, +0x48 = 0x68A228,
// *0x338300 = obj, the 0x44 bytes at +0x4C cleared (memset 0x3124F4), the message *0x6BF880 registered on obj + 0x38
// (func_1FF260 (0x1FF260)(.., 0, 0x8000)), then func_10F1C8 (0x10F1C8)(obj + 0x44, func_1FE338 (0x1FE338)(x,
// 0x68A1D0)); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10EF78, Construct_10EF78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj), x = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C168u);
    call(rdram, ctx, runtime, 0x10F140u, {o + 0x44});
    g.st32(o + 0x3C, 0x68A240u);
    g.st32(o + 0x34, 0x68A260u);
    g.st32(o + 0x48, 0x68A228u);
    g.st32(0x338300u, o);
    call(rdram, ctx, runtime, 0x3124F4u, {o + 0x4C, 0, 0x44});
    call(rdram, ctx, runtime, 0x1FF260u, {o + 0x38, 0x6BF880u, 0, 0x8000});
    const uint32_t r = call(rdram, ctx, runtime, 0x1FE338u, {x, 0x68A1D0u});
    call(rdram, ctx, runtime, 0x10F1C8u, {o + 0x44, r});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
