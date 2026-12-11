// 0x1B6830 ApplyItems_1B6830(obj): ForEach_1AF040(obj), then for each item in the list at +0x290 (node: +0 item,
// +4 next): ApplyWithTag(GetCurrent702D34(0), item+0 , item + 0x10, &obj[0x278 + slot * 4], 1) with f12 =
// obj[0x26C + slot * 4], slot = item+0x20.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B6830, ApplyItems_1B6830, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1AF040u);
    for (uint32_t node = g.ld32(obj + 0x290u); node != 0; node = g.ld32(node + 4u))
    {
        const uint32_t item = g.ld32(node);
        if (item == 0)
            continue;
        const uint32_t current = call(rdram, ctx, runtime, 0x216EA0u, {0u});
        const uint32_t slot4 = g.ld32(item + 0x20u) << 2;
        ctx->f[12] = g.ldf(obj + 0x26Cu + slot4);
        call(rdram, ctx, runtime, 0x2173B0u, {current, g.ld32(item), item + 0x10u, obj + 0x278u + slot4, 1u});
    }
    retVoid(ctx);
}
