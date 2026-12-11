// 0x1A2400 Destroy_1A2400(obj, flags): +0x34 = 0, 0x1AAF90(obj + 0x10, obj + 0x1230); the use count (+0x58, not below 0)
// of +0x1350 drops and +0x1350 is cleared; +0x1294 is freed (0x202350); 0x1ACCE8(obj + 0x1220, 2), 0x1AAF10(obj +
// 0x10, 2), and obj itself is freed (0x2022E0) for flags bit 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A2400, Destroy_1A2400, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x34u, 0);
    call(rdram, ctx, runtime, 0x1AAF90u, {obj + 0x10u, obj + 0x1230u});
    if (const uint32_t res = g.ld32(obj + 0x1350u))
    {
        const uint32_t n = g.ld32(res + 0x58u) - 1u;
        g.st32(res + 0x58u, n);
        if (static_cast<int32_t>(n) < 0)
            g.st32(res + 0x58u, 0);
        g.st32(obj + 0x1350u, 0);
    }
    if (const uint32_t h = g.ld32(obj + 0x1294u))
        call(rdram, ctx, runtime, 0x202350u, {h});
    call(rdram, ctx, runtime, 0x1ACCE8u, {obj + 0x1220u, 2});
    call(rdram, ctx, runtime, 0x1AAF10u, {obj + 0x10u, 2});
    setReg(ctx, 2, flags & 1u);
    if (flags & 1u)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
