// 0x2EF800 IsSlotInUse (offset): whether any of the 8 words at +8 of the slot at offset in the table at gp-0x6F58 is set
#include "decomp_d.h"

PS2X_DECOMP(0x2EF800, IsSlotInUse, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t slot = arg(ctx, 0) + g.ld32(reg(ctx, 28) - 0x6F58);
    for (uint32_t off = 8; off < 0x28; off += 4)
        if (g.ld32(slot + off) != 0)
        {
            ret(ctx, 1);
            return;
        }
    ret(ctx, 0);
}
