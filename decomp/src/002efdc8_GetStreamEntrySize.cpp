// 0x2EFDC8 GetStreamEntrySize (i): when 0x2EF800(i) says the entry is valid, the size of the entry at i bytes into the table at gp-0x6F58:
// 0x10 plus 0x20 for each of its 8 words +8..+0x24 that is set; else 0
#include "decomp_d.h"

PS2X_DECOMP(0x2EFDC8, GetStreamEntrySize, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t i = arg(ctx, 0);
    const uint32_t ok = jal(rdram, ctx, runtime, 0x2EF800u);
    const uint32_t table = g.ld32(0x6BB070u - 0x6F58u);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    (void)ok;
    const uint32_t e = i + table;
    uint32_t size = 0x10;
    for (uint32_t k = 0; k < 8; ++k)
        if (g.ld32(e + 8 + k * 4) != 0)
            size += 0x20;
    ret(ctx, size);
}
