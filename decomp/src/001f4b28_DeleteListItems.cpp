// 0x1F4B28 DeleteListItems(list): for each node of the list at list+4 (node {+0 item, +4 next}; next is read before
// the item goes): an item that is not 0 has its virtual deleting destructor run (gcc 2 vtable at item+0x24, entry
// +8: {delta (int16), function at +0xC}, called with (item + delta, 3)). The nodes themselves stay.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F4B28, DeleteListItems, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    uint32_t node = ld32(rdram, arg(ctx, 0) + 4u);
    while (node != 0)
    {
        const uint32_t next = ld32(rdram, node + 4u);
        const uint32_t item = ld32(rdram, node);
        node = next;
        if (item == 0)
            continue;
        const uint32_t vtable = ld32(rdram, item + 0x24u);
        const int16_t delta = static_cast<int16_t>(ld16(rdram, vtable + 8u));
        const uint32_t fn = ld32(rdram, vtable + 0xCu);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, fn);
        call(rdram, ctx, runtime, fn, {item + static_cast<uint32_t>(static_cast<int32_t>(delta)), 3u, item});
    }
    retVoid(ctx);
}
