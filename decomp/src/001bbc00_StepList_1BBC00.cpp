// 0x1BBC00 StepList_1BBC00(menu): clears *(+0x360) and copies the item count (*(+0x2DC)) to +0x324. With no items
// +0x32C = 1 (0 for a negative count) and 0x1BBAB0(menu). Otherwise, with the step counter +0x320 at 0 it redraws
// (0x1BB8B0 and 0x1BB6E0 with (menu, 1, 1)) from the first item; else it counts +0x320 down, walks that many items on
// (node +4 = next, stopping at the end), redraws with (menu, 0, 1) (0x1BB8B0 only while the counter is still 2 or
// more), then 0x1BBAB0(menu), puts the item's first word in the slot +0x308[+0x2AC] and clears +0x354.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BBC00, StepList_1BBC00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    g.st32(g.ld32(menu + 0x360u), 0);
    const uint32_t list = g.ld32(menu + 0x2DCu);
    const int32_t count = static_cast<int32_t>(g.ld32(list));
    g.st32(menu + 0x324u, static_cast<uint32_t>(count));
    if (count <= 0)
    {
        g.st32(menu + 0x32Cu, count == 0 ? 1u : 0u);
        setReg(ctx, 2, count == 0 ? 1u : 0u);
        call(rdram, ctx, runtime, 0x1BBAB0u, {menu});
        retVoid(ctx);
        return;
    }
    const int32_t step = static_cast<int32_t>(g.ld32(menu + 0x320u));
    uint32_t item = g.ld32(list + 4u);
    const uint32_t slots = menu + 0x308u;
    if (step == 0)
    {
        call(rdram, ctx, runtime, 0x1BB8B0u, {menu, 1, 1});
        call(rdram, ctx, runtime, 0x1BB6E0u, {menu, 1, 1});
    }
    else
    {
        const int32_t left = step - 1;
        g.st32(menu + 0x320u, static_cast<uint32_t>(left));
        if (item != 0 && left != 0)
        {
            item = g.ld32(item + 4u);
            int32_t n = 0;
            for (;;)
            {
                ++n;
                if (item == 0 || n == left)
                    break;
                item = g.ld32(item + 4u);
            }
        }
        if (static_cast<int32_t>(g.ld32(menu + 0x320u)) >= 2)
            call(rdram, ctx, runtime, 0x1BB8B0u, {menu, 0, 1});
        call(rdram, ctx, runtime, 0x1BB6E0u, {menu, 0, 1});
    }
    call(rdram, ctx, runtime, 0x1BBAB0u, {menu});
    const uint32_t sel = g.ld32(menu + 0x2ACu);
    const uint32_t first = g.ld32(item);
    setReg(ctx, 3, first);
    setReg(ctx, 2, slots + (sel << 2));
    g.st32(slots + (sel << 2), first);
    g.st32(menu + 0x354u, 0);
    retVoid(ctx);
}
