// 0x2EF3F0 CreateNamePair (src): allocates through the hook at 0x7310E0(gp-0x6F54 word, 0x30135); then 0x24D518(src, p, 0x20)
// and 0x249EF8(src, p + 0x20, 0x20) (two 32-byte copies); returns 0 if any step fails, else p with p->+0x40 = 1
#include "decomp_d.h"

PS2X_DECOMP(0x2EF3F0, CreateNamePair, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = arg(ctx, 0);
    const uint32_t p = jal(rdram, ctx, runtime, g.ld32(0x7310E0u), {g.ld32(reg(ctx, 28) - 0x6F54), 0x30135u});
    if (p == 0 || jal(rdram, ctx, runtime, 0x24D518u, {src, p, 0x20u}) == 0 ||
        jal(rdram, ctx, runtime, 0x249EF8u, {src, p + 0x20, 0x20u}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(p + 0x40, 1);
    ret(ctx, p);
}
