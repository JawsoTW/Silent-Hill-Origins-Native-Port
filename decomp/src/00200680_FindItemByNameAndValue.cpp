// 0x200680 FindItemByNameAndValue(owner, name, value): walks owner's links (from owner+4: {+0 item, +4 next}); for
// each item its virtual name getter (vtable at item+0x10, entry +0x18 {int16 delta, function at +0x1C}) is asked;
// an item without a name, or one whose name matches (compare function at 0x7310B0, strcmp) when value is 0 or its
// virtual value getter (entry +0x20, function at +0x24) returns value, is returned. 0 when none is.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x200680, FindItemByNameAndValue, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), name = arg(ctx, 1), value = arg(ctx, 2);
    constexpr uint32_t kCompareFn = 0x7310B0u;
    auto virtualCall = [&](uint32_t item, uint32_t entry)
    {
        const uint32_t vtable = g.ld32(item + 0x10u);
        const int16_t delta = static_cast<int16_t>(g.ld16(vtable + entry));
        return call(rdram, ctx, runtime, g.ld32(vtable + entry + 0x4u),
                    {item + static_cast<uint32_t>(static_cast<int32_t>(delta)), item});
    };
    for (uint32_t link = g.ld32(owner + 0x4u); link != 0; link = g.ld32(link + 0x4u))
    {
        const uint32_t itemName = virtualCall(g.ld32(link), 0x18u);
        if (itemName != 0)
        {
            if (call(rdram, ctx, runtime, g.ld32(kCompareFn), {itemName, name}) != 0)
                continue;
            if (value != 0 && virtualCall(g.ld32(link), 0x20u) != value)
                continue;
        }
        ret(ctx, g.ld32(link));
        return;
    }
    ret(ctx, 0);
}
