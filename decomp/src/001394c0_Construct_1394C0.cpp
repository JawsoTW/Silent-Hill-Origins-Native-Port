// 0x1394C0 Construct_1394C0(obj, x): the type words +0x34 = 0x68EC90, +0x3C = 0x68EC70; the message ids
// *0x6BF8A8 and the sounds 0x6B4788, 0x6B4780, 0x6B4778, 0x6B4768, 0x6B4770, 0x6B4760, 0x6B4758, 0x6B4790 are added
// to
// the list at +0x38 (func_1FEC30 (0x1FEC30)); the handle +0x1CC and the sounds 0x6B4758..0x6B4790 are set up
// (func_1FEB08 (0x1FEB08)), +0x1CC gets func_1FEFB0 (0x1FEFB0)(+0x1CC, 2), and func_13C210 (0x13C210)(obj, x)
// finishes; returns what that returns
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1394C0, Construct_1394C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    g.st32(frame.at(0), x);
    g.st32(obj + 0x34, 0x68EC90u);
    g.st32(obj + 0x3C, 0x68EC70u);
    const uint32_t added[] = {0x6BF8A8u, 0x6B4788u, 0x6B4780u, 0x6B4778u, 0x6B4768u,
                              0x6B4770u, 0x6B4760u, 0x6B4758u, 0x6B4790u};
    const uint32_t setUp[] = {0x6B4758u, 0x6B4760u, 0x6B4768u, 0x6B4770u, 0x6B4778u, 0x6B4780u, 0x6B4788u, 0x6B4790u};
    g.st32(frame.at(4), obj + 0x1CC);
    for (const uint32_t h : added)
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, h});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x1CC});
    for (const uint32_t h : setUp)
        call(rdram, ctx, runtime, 0x1FEB08u, {h});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x1CC, 2});
    (static_cast<void>(call(rdram, ctx, runtime, 0x13C210u, {obj, x})), retVoid(ctx));
}
