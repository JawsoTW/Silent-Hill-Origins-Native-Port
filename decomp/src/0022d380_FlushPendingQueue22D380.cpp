// 0x22D380 FlushPendingQueue(): ring of entry pointers at *0x6B3F0C, read index 0x6B3F10, write index 0x6B3F12
// (both cleared first), size at gp-0x7BFA. For each queued entry it takes the pending count at +4 (cleared)
// and sends it in pieces of at most 0xFFFF via 0x22E3E0(entry, piece << 12 | 0x42). Pieces after the first
// look the entry up through the ring pointer at gp-0x7164, as the game does. Returns the last index test value.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x22D380, FlushPendingQueue22D380, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    uint32_t index = g.ld16(0x6B3F10u);
    const uint32_t last = g.ld16(0x6B3F12u);
    if (index == last) {
        ctx->pc = reg(ctx, 31); // v0 is left as it came in
        return;
    }
    g.st16(0x6B3F10u, 0);
    g.st16(0x6B3F12u, 0);
    const uint32_t gp = reg(ctx, 28);
    uint32_t test;
    do {
        const uint32_t offset = index << 2;
        const uint32_t entry = g.ld32(offset + g.ld32(0x6B3F0Cu));
        int32_t pending = static_cast<int32_t>(g.ld32(entry + 4u));
        g.st32(entry + 4u, 0);
        uint32_t ring = g.ld32(0x6B3F0Cu);
        while (pending > 0) {
            const int32_t piece = pending > 0xFFFF ? 0xFFFF : pending;
            const uint32_t target = g.ld32(offset + ring);
            pending -= 0xFFFF;
            call(rdram, ctx, runtime, 0x22E3E0u, {target, (static_cast<uint32_t>(piece) << 12) | 0x42u});
            ring = g.ld32(gp - 0x7164u);
        }
        index = (index + 1u) & 0xFFFFu;
        test = index ^ g.ld16(gp - 0x7BFAu);
        if (test == 0)
            index = 0;
    } while (index != last);
    return ret(ctx, test);
}
