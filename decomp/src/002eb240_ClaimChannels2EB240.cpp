// 0x2EB240 ClaimChannels2EB240 (kind, count, mask): with interrupts off (0x326E90 / 0x326EE0), claims `count` free slots of the 48-word table at
// 0x70E5C0 (kind & 3 = 1: slots 0-23, 2: slots 24-47, else all), marking each 1 and setting its bit in mask[0] (0-23)
// or mask[1] (24-47). Returns 1, or (not enough free) gives back every slot it took, clears the mask and returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x2EB240, ClaimChannels2EB240, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kind = arg(ctx, 0) & 3, mask = arg(ctx, 2);
    uint32_t count = arg(ctx, 1);
    const uint32_t table = 0x70E5C0u;
    jal(rdram, ctx, runtime, 0x326E90u);
    uint32_t slot = kind != 2 ? 0 : 0x18;
    const uint32_t end = kind == 1 ? 0x18 : 0x30;
    g.st32(mask + 4, 0);
    g.st32(mask + 0, 0);
    uint32_t ok = 1;
    if (count != 0)
    {
        for (; slot < end && count != 0; ++slot)
            if (g.ld32(table + 4 * slot) == 0)
            {
                g.st32(table + 4 * slot, 1);
                if (slot < 0x18)
                    g.st32(mask + 0, g.ld32(mask + 0) | (1u << slot));
                else
                    g.st32(mask + 4, g.ld32(mask + 4) | (1u << (slot - 0x18)));
                --count;
            }
        if (count != 0) // not enough: give them back
        {
            for (uint32_t i = 0; i < 0x18; ++i)
            {
                if (g.ld32(mask + 0) & (1u << i))
                    g.st32(table + 4 * i, 0);
                if (g.ld32(mask + 4) & (1u << i))
                    g.st32(table + 4 * (i + 0x18), 0);
            }
            g.st32(mask + 0, 0);
            ok = 0;
            g.st32(mask + 4, 0);
        }
    }
    jal(rdram, ctx, runtime, 0x326EE0u);
    ret(ctx, ok);
}
