// 0x2AD828 DestroyObject2AD828 (obj): 0x2B2AA8(obj->+4), 0x2AD098(obj->+0), then frees (free hook 0x7310D4, read again before
// each call) obj->+8, obj->+0x14, obj->+0x1C (clearing obj->+0x10 just before that one) and obj itself; returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2AD828, DestroyObject2AD828, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kAllocHook = 0x7310D0u, kFreeHook = 0x7310D4u, kAllocTagged = 0x7310DCu;
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2B2AA8u, {g.ld32(obj + 4)});
    jal(rdram, ctx, runtime, 0x2AD098u, {g.ld32(obj)});
    jal(rdram, ctx, runtime, g.ld32(kFreeHook), {g.ld32(obj + 8)});
    jal(rdram, ctx, runtime, g.ld32(kFreeHook), {g.ld32(obj + 0x14)});
    const uint32_t freeFn = g.ld32(kFreeHook), last = g.ld32(obj + 0x1C);
    g.st32(obj + 0x10, 0);
    jal(rdram, ctx, runtime, freeFn, {last});
    jal(rdram, ctx, runtime, g.ld32(kFreeHook), {obj});
    ret(ctx, 1);
}
