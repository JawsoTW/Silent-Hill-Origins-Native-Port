// 0x1B5310 ShowPage_1B5310(obj): method 0xFC (vtable at +0x258) with 1 on obj+0x37C and on obj+0x270; then obj+0x37C's
// methods 0xEC and 0xF4 with the two floats of page +0x264 - 1 in the table at 0x69C630 (8 bytes per page).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B5310, ShowPage_1B5310, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    auto self = [&](uint32_t item, uint32_t vt, uint32_t off) { return item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + off)))); };
    for (uint32_t off : {0x37Cu, 0x270u})
    {
        const uint32_t item = g.ld32(obj + off);
        const uint32_t vt = g.ld32(item + 0x258u);
        call(rdram, ctx, runtime, g.ld32(vt + 0xFCu), {self(item, vt, 0xF8u), 1, item});
    }
    constexpr uint32_t kPages = 0x69C630u;
    uint32_t item = g.ld32(obj + 0x37Cu);
    uint32_t vt = g.ld32(item + 0x258u);
    ctx->f[12] = g.ldf(((g.ld32(obj + 0x264u) - 1u) << 3) + kPages);
    call(rdram, ctx, runtime, g.ld32(vt + 0xECu), {self(item, vt, 0xE8u), vt, item});
    item = g.ld32(obj + 0x37Cu);
    vt = g.ld32(item + 0x258u);
    ctx->f[12] = g.ldf(kPages + ((g.ld32(obj + 0x264u) - 1u) << 3) + 4u);
    call(rdram, ctx, runtime, g.ld32(vt + 0xF4u), {self(item, vt, 0xF0u), item});
    retVoid(ctx);
}
