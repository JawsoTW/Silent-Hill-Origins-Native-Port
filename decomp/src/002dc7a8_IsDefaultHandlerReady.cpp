// 0x2DC7A8 IsDefaultHandlerReady (obj): 1 unless obj's handler (+0) is 0x2DC6F0; else gets the object at gp-0x7448 (0x24CB50() on
// first use) and returns whether 0x2DC160(it) is 1
#include "decomp_d.h"

PS2X_DECOMP(0x2DC7A8, IsDefaultHandlerReady, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    if (g.ld32(arg(ctx, 0)) != 0x2DC6F0u)
    {
        ret(ctx, 1);
        return;
    }
    if (g.ld32(gp - 0x7448) == 0)
        g.st32(gp - 0x7448, jal(rdram, ctx, runtime, 0x24CB50u));
    jal(rdram, ctx, runtime, 0x2DC160u, {g.ld32(gp - 0x7448)});
    ret(ctx, reg64(ctx, 2) == 1 ? 1u : 0u);
}
