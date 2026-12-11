// 0x10C0A0 Construct_10C0A0(obj, x): +4 = 0x68A198; the messages 0x6F8880, 0x6F8898, 0x6BF8B8, 0x6BF8C0
// and the sounds 0x6B4328..0x6B4358 are added to obj's list (func_1FEC30 (0x1FEC30)); the sounds 0x6B4328..0x6B4358,
// 0x6B4318 and 0x6B4320 are set up (func_1FEB08 (0x1FEB08)); the same for 0x6CBCF0 and 0x6CBCF8; then func_10E3B0
// (0x10E3B0)(obj) and func_1FF188 (0x1FF188)(obj, x) finishes; returns what that returns
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10C0A0, Construct_10C0A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xA0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    static const uint32_t kSounds[] = {0x6B4328u, 0x6B4330u, 0x6B4338u, 0x6B4340u, 0x6B4348u, 0x6B4350u, 0x6B4358u};
    g.st32(obj + 4, 0x68A198u);
    for (const uint32_t m : {0x6F8880u, 0x6F8898u, 0x6BF8B8u, 0x6BF8C0u})
        call(rdram, ctx, runtime, 0x1FEC30u, {obj, m});
    for (const uint32_t h : kSounds)
        call(rdram, ctx, runtime, 0x1FEC30u, {obj, h});
    for (const uint32_t h : kSounds)
        call(rdram, ctx, runtime, 0x1FEB08u, {h});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6B4318u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6B4320u});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x6CBCF0u});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x6CBCF8u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6CBCF0u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6CBCF8u});
    call(rdram, ctx, runtime, 0x10E3B0u, {obj});
    (static_cast<void>(call(rdram, ctx, runtime, 0x1FF188u, {obj, x})), retVoid(ctx));
}
