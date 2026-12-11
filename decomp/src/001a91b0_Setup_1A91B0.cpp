// 0x1A91B0 Setup_1A91B0(obj, a, b): r = obj+0x14's method 0x1C (vtable at +0, with a), obj+0xC = the same method with
// b, obj+8 = obj's method 0x34 (vtable at +0x50) with (r, 0), then 0x1A9248(obj).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A91B0, Setup_1A91B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), b = arg(ctx, 2);
    auto method = [&](uint32_t target, uint32_t vt, uint32_t off, uint32_t a1, uint32_t a2)
    {
        return call(rdram, ctx, runtime, g.ld32(vt + off + 4u),
                    {target + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + off)))), a1, a2});
    };
    uint32_t p = g.ld32(obj + 0x14u);
    const uint32_t r = method(p, g.ld32(p), 0x18u, arg(ctx, 1), p);
    p = g.ld32(obj + 0x14u);
    g.st32(obj + 0xCu, method(p, g.ld32(p), 0x18u, b, p));
    g.st32(obj + 8u, method(obj, g.ld32(obj + 0x50u), 0x30u, r, 0));
    call(rdram, ctx, runtime, 0x1A9248u, {obj});
    retVoid(ctx);
}
