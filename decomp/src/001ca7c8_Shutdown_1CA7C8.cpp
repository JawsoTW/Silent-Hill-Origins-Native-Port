// 0x1CA7C8 Shutdown_1CA7C8(obj): tears down obj's parts in order: 0x225070(obj+0x2B0's, 0x69F948, 7), 0x224E88(that),
// 0x1C9508(obj), 0x1C9750(obj), 0x1DCFD0(), 0x25C6F0(obj+0x2A0's), 0x1DC6E8(1), 0x224E68(obj+0x2B0's).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CA7C8, Shutdown_1CA7C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x225070u, {g.ld32(obj + 0x2B0u), 0x69F948u, 7u});
    call(rdram, ctx, runtime, 0x224E88u, {g.ld32(obj + 0x2B0u)});
    call(rdram, ctx, runtime, 0x1C9508u, {obj});
    call(rdram, ctx, runtime, 0x1C9750u, {obj});
    call(rdram, ctx, runtime, 0x1DCFD0u, {});
    call(rdram, ctx, runtime, 0x25C6F0u, {g.ld32(obj + 0x2A0u)});
    call(rdram, ctx, runtime, 0x1DC6E8u, {1u});
    call(rdram, ctx, runtime, 0x224E68u, {g.ld32(obj + 0x2B0u)});
    retVoid(ctx);
}
