// 0x10FA88 Construct_10FA88(obj): the base constructor func_13C168 (0x13C168)(obj), +0x44 to +0x60 cleared, the
// vtables 0x68A318 (+0x3C) and 0x68A338 (+0x34), func_1FE690 (0x1FE690)(0x6B4370, 0x68A2F8, 0x68A310), then
// func_1FF260 (0x1FF260)(obj + 0x38, id, 0, 0x8000) for the ids 0x6B4370, 0x6B4318, 0x6B4320, 0x6F8880, 0x6F8898 and
// 0x6BF8C0; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10FA88, Construct_10FA88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x13C168u, {obj});
    for (uint32_t off = 0x48; off <= 0x60; off += 4)
        g.st32(obj + off, 0);
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x3C, 0x68A318u);
    g.st32(obj + 0x34, 0x68A338u);
    call(rdram, ctx, runtime, 0x1FE690u, {0x6B4370u, 0x68A2F8u, 0x68A310u});
    const uint32_t ids[] = {0x6B4370u, 0x6B4318u, 0x6B4320u, 0x6F8880u, 0x6F8898u, 0x6BF8C0u};
    for (const uint32_t id : ids)
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, id, 0, 0x8000});
    ret(ctx, obj);
}
