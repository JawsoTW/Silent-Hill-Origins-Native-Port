// 0x2EF878 ClearSlot28 (base): clears 0x28 bytes at base + (gp-0x6F58 word) (memset 0x3124F4); returns base
#include "decomp_d.h"

PS2X_DECOMP(0x2EF878, ClearSlot28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t base = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x3124F4u, {base + g.ld32(reg(ctx, 28) - 0x6F58), 0u, 0x28u});
    ret(ctx, base);
}
