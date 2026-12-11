// 0x324558 AllocIdSlot (table): with interrupts off (0x326E90 ... 0x326EE0), takes the first free one of table->+8 slots (0x40 bytes each
// at table->+4, free when bit 0 of +0x10 is clear): +0x10 = (index << 16) | 5, +0x14 = itself, +0x18 = the next id from
// the counter table->+0 (never 0); returns it, or 0 when all are taken
#include "decomp_d.h"

PS2X_DECOMP(0x324558, AllocIdSlot, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x326E90u);
    const int32_t n = static_cast<int32_t>(g.ld32(table + 8));
    uint32_t slot = g.ld32(table + 4);
    for (int32_t i = 0; i < n; ++i, slot += 0x40)
    {
        if (g.ld32(slot + 0x10) & 1)
            continue;
        g.st32(slot + 0x10, (static_cast<uint32_t>(i) << 16) | 5);
        const uint32_t counter = g.ld32(table);
        uint32_t id = counter + 1;
        g.st32(table, id);
        if (id == 1)
        {
            g.st32(table, counter + 2);
            id = 1;
        }
        g.st32(slot + 0x14, slot);
        g.st32(slot + 0x18, id);
        jal(rdram, ctx, runtime, 0x326EE0u);
        ret(ctx, slot);
        return;
    }
    jal(rdram, ctx, runtime, 0x326EE0u);
    ret(ctx, 0);
}
