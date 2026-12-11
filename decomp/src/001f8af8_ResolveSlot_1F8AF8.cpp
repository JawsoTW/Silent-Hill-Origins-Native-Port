// 0x1F8AF8 ResolveSlot_1F8AF8(i, obj): slot kinds are bytes at obj+0x29C, slot values 64-bit at obj+0x18. While
// slot i has kind 2 (a redirect) i = the low word of its value. Kind 1: returns obj+0 + that low word; any other
// kind: returns 0x314EA8(1, obj, i).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F8AF8, ResolveSlot_1F8AF8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kKinds = 0x29Cu, kValues = 0x18u;
    const uint32_t obj = arg(ctx, 1);
    const uint32_t kinds = obj + kKinds;
    uint64_t i = reg64(ctx, 4);
    setReg(ctx, 8, kinds);
    if (static_cast<int8_t>(g.ld8(kinds + static_cast<uint32_t>(i))) == 2)
    {
        setReg(ctx, 7, obj + kValues);
        do
            i = sext(static_cast<uint32_t>(g.ld64(obj + kValues + (static_cast<uint32_t>(i) << 3))));
        while (static_cast<int8_t>(g.ld8(kinds + static_cast<uint32_t>(i))) == 2);
    }
    setReg64(ctx, 6, i);
    if (static_cast<int8_t>(g.ld8(kinds + static_cast<uint32_t>(i))) == 1)
    {
        ret(ctx, g.ld32(obj) + g.ld32(obj + (static_cast<uint32_t>(i) << 3) + kValues));
        return;
    }
    setReg(ctx, 4, 1);
    call(rdram, ctx, runtime, 0x314EA8u);
    retVoid(ctx);
}
