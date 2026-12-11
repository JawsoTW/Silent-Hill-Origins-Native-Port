// 0x2EFE70 AcquireShared6F54 (x): the object at gp-0x6F54 = 0x24C338(0x44, gp-0x7330's word, 4, gp-0x732C's word, t0 = the old object,
// t1 = 0x40135), then 0x2EE808(0x686290), 0x275CF8(0x6862C8), 0x275CF8(0x6862F8) and the count at gp-0x7334 += 1;
// returns x, or 0 when no object came back
#include "decomp_d.h"

PS2X_DECOMP(0x2EFE70, AcquireShared6F54, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint64_t x = reg64(ctx, 4);
    setReg(ctx, 8, g.ld32(gp - 0x6F54));
    setReg(ctx, 9, 0x40135u);
    const uint32_t shared = jal(rdram, ctx, runtime, 0x24C338u, {0x44u, g.ld32(gp - 0x7330), 4u, g.ld32(gp - 0x732C)});
    const uint64_t result = reg64(ctx, 2) == 0 ? 0 : x;
    g.st32(gp - 0x6F54, shared);
    jal(rdram, ctx, runtime, 0x2EE808u, {0x686290u});
    jal(rdram, ctx, runtime, 0x275CF8u, {0x6862C8u});
    jal(rdram, ctx, runtime, 0x275CF8u, {0x6862F8u});
    g.st32(gp - 0x7334, g.ld32(gp - 0x7334) + 1);
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
