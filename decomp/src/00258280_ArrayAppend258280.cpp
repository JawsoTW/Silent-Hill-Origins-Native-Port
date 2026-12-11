// 0x258280 ArrayAppend(array, item): array = {items, count (+4), capacity (+8)}. When full, grows by 0x14 slots
// (RwRealloc, hint 0x1030008, or 0x258170(slots) for the first buffer); out of memory reports error
// {2, 0x24A120(0x80000013, bytes)} and returns -1. Stores item at the end, adds one to item's +0x18 reference
// count and returns the item's index.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x258280, ArrayAppend258280, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t array = arg(ctx, 0), item = arg(ctx, 1);
    const int32_t capacity = static_cast<int32_t>(g.ld32(array + 8u));
    const int32_t count = static_cast<int32_t>(g.ld32(array + 4u));
    if (count < capacity) {
        g.st32(g.ld32(array) + (static_cast<uint32_t>(count) << 2), item);
    } else {
        const uint32_t slots = static_cast<uint32_t>(capacity) + 0x14u;
        const uint32_t bytes = slots << 2;
        const uint32_t items = g.ld32(array);
        uint32_t grown;
        if (items != 0)
            grown = call(rdram, ctx, runtime, g.ld32(rw_engine::kGlobals + 0x110u), {items, bytes, 0x1030008u}); // RwRealloc
        else
            grown = call(rdram, ctx, runtime, 0x258170u, {slots, 0});
        if (grown == 0) {
            const uint32_t error = stackFrame.at(0);
            g.st32(error, 2);
            setReg(ctx, 2, 2);
            call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, bytes});
            g.st32(error + 4u, reg(ctx, 2));
            call(rdram, ctx, runtime, 0x24A068u, {error});
            return ret(ctx, 0xFFFFFFFFu);
        }
        const uint32_t newCapacity = g.ld32(array + 8u) + 0x14u;
        const uint32_t at = g.ld32(array + 4u) << 2;
        g.st32(array, grown);
        g.st32(array + 8u, newCapacity);
        g.st32(at + grown, item);
    }
    g.st16(item + 0x18u, static_cast<uint16_t>(g.ld16(item + 0x18u) + 1u));
    const uint32_t index = g.ld32(array + 4u);
    g.st32(array + 4u, index + 1u);
    setReg(ctx, 3, index + 1u);
    return ret(ctx, index);
}
