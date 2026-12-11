// 0x2EB3B0 ReleaseChannel2EB3B0 (owner): with interrupts off (0x326E90 / 0x326EE0) finds owner in the 48-slot table at 0x70E5C0 (see
// ClaimChannels2EB240) and frees that slot: a sub-slot +0x3C (an address in the block at gp-0x7350, 32 bytes a slot) has its
// busy byte (+0x600) cleared and its bit taken out of the five mask words +0x630 ... +0x650 (core +4 for slots 24 and up;
// the bit is 1 << ((slot - 24) & 31), so slots below 24 use bits 8-31 as the game shifts). Then the slot's own busy byte
// is cleared, the table entry zeroed and owner +0x5C's bits cleared from the five mask words of core (+0x5A & 1).
// Returns owner, or 0 when it was not in the table
#include "decomp_d.h"

PS2X_DECOMP(0x2EB3B0, ReleaseChannel2EB3B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0);
    const uint32_t gp = reg(ctx, 28), base = gp - 0x7350;
    jal(rdram, ctx, runtime, 0x326E90u);
    uint32_t found = 0;
    for (uint32_t slot = 0; slot < 0x30; ++slot)
    {
        const uint32_t entry = 0x70E5C0u + 4 * slot;
        if (g.ld32(entry) != owner)
            continue;
        const uint32_t sub = g.ld32(owner + 0x3C);
        if (sub != 0)
        {
            const uint32_t block = g.ld32(base), index = (sub - block) >> 5;
            g.st8(block + index + 0x600, 0);
            g.st32(owner + 0x3C, 0);
            const uint32_t masks = g.ld32(base) + (index < 0x18 ? 0 : 4);
            const uint32_t keep = ~(1u << ((index - 0x18) & 31));
            for (uint32_t off = 0x630; off <= 0x650; off += 8)
                g.st32(masks + off, g.ld32(masks + off) & keep);
        }
        g.st8(g.ld32(base) + slot + 0x600, 0);
        g.st32(entry, 0);
        const uint32_t block = g.ld32(base);
        for (uint32_t off = 0x630; off <= 0x650; off += 8)
        {
            const uint32_t word = block + off + ((g.ld8(owner + 0x5A) & 1) << 2);
            g.st32(word, g.ld32(word) & ~g.ld32(owner + 0x5C));
        }
        found = owner;
        break;
    }
    jal(rdram, ctx, runtime, 0x326EE0u);
    ret(ctx, found);
}
