// 0x21B3A8 GetPluginCounter(obj): the plugin slot at obj + (offset at 0x5C02C8); 0 when the plugin isn't registered
// (offset < 0). An empty slot gets a new counter: 0x2023C0(0x34, 2) (allocate), InitCounter34 (0x21B420), stored in
// the slot, then 0x21B878(counter, obj). Returns the slot's value.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21B3A8, GetPluginCounter, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t obj = arg(ctx, 0);
    const int32_t offset = static_cast<int32_t>(g.ld32(0x5C02C8u));
    if (offset < 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t slot = obj + static_cast<uint32_t>(offset);
    const uint32_t current = g.ld32(slot);
    if (current != 0)
    {
        ret(ctx, current);
        return;
    }
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x34u, 2u});
    const uint32_t counter = call(rdram, ctx, runtime, 0x21B420u, {memory});
    g.st32(slot, counter);
    call(rdram, ctx, runtime, 0x21B878u, {counter, obj});
    ret(ctx, g.ld32(slot));
}
