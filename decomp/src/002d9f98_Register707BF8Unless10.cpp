// 0x2D9F98 Register707BF8Unless10 (item): returns 1 when bit 0 of item->+0x10 is set; otherwise returns 0x2E07A8(0x707BF8, item)
// (a static list)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x2D9F98, Register707BF8Unless10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t item = arg(ctx, 0);
    if (g.ld32(item + 0x10) & 1)
    {
        ret(ctx, 1);
        return;
    }
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2E07A8u, {0x707BF8u, item})), retVoid(ctx));
}
