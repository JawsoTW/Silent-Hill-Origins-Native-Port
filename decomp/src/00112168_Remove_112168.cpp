// 0x112168 Remove_112168(obj, item): i = the index of item among the +0xC entries of the array at +0xD8 (-1
// when absent); when item's virtual call (+0x34 slot 0x68) says yes, the first node of the list at +0x1A8 (linked by
// +8) whose +0 is item is unlinked and freed (func_2022E0 (0x2022E0)); when i is the current entry +8, item's virtual
// call slot 0x60 runs and +8 = -1; the last entry moves into slot i (slot -1 is +0xD4, as the game has it), the count
// drops, a current entry that was the last becomes i, the old last slot is cleared, and +8 = -1 when the array is now
// empty
#include "ps2x_decomp.h"

PS2X_DECOMP(0x112168, Remove_112168, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1);
    const uint32_t list = obj + 0xD8;
    int32_t index = -1;
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0xC)); ++i)
    {
        if (g.ld32(list + 4 * i) == item)
        {
            index = i;
            break;
        }
    }
    const uint32_t vtable = g.ld32(item + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x68));
    const uint32_t method = g.ld32(vtable + 0x6C);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    const uint32_t owned = call(rdram, ctx, runtime, method, {item + delta});
    if (owned != 0)
    {
        uint32_t prev = 0;
        for (uint32_t node = g.ld32(obj + 0x1A8); node != 0; node = g.ld32(node + 8))
        {
            if (g.ld32(node) != item)
            {
                prev = node;
                continue;
            }
            if (node == g.ld32(obj + 0x1A8))
                g.st32(obj + 0x1A8, g.ld32(node + 8));
            if (prev != 0)
                g.st32(prev + 8, g.ld32(node + 8));
            call(rdram, ctx, runtime, 0x2022E0u, {node});
            break;
        }
    }
    const uint32_t slot = list + 4 * static_cast<uint32_t>(index);
    if (static_cast<int32_t>(g.ld32(obj + 8)) == index)
    {
        const uint32_t current = g.ld32(slot);
        const uint32_t vtable = g.ld32(current + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x60));
        const uint32_t method = g.ld32(vtable + 0x64);
        setReg(ctx, 3, vtable);
        setReg(ctx, 5, method);
        setReg(ctx, 6, current);
        call(rdram, ctx, runtime, method, {current + delta});
        g.st32(obj + 8, 0xFFFFFFFFu);
    }
    const uint32_t count = g.ld32(obj + 0xC) - 1;
    g.st32(obj + 0xC, count);
    g.st32(slot, g.ld32(list + 4 * count));
    if (g.ld32(obj + 8) == g.ld32(obj + 0xC))
        g.st32(obj + 8, static_cast<uint32_t>(index));
    g.st32(list + 4 * g.ld32(obj + 0xC), 0);
    if (static_cast<int32_t>(g.ld32(obj + 0xC)) > 0)
    {
        ret(ctx, list + 4 * g.ld32(obj + 0xC));
        return;
    }
    g.st32(obj + 8, 0xFFFFFFFFu);
    ret(ctx, 0xFFFFFFFFu);
}
