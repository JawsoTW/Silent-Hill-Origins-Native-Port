// 0x2DF668 ReleaseField0 (obj): when obj->+0 is set and bit 0 of obj->+8 says it is owned, gives it back to the pool 0x708090
// (0x2E07A8) and clears that bit; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2DF668, ReleaseField0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t p = g.ld32(obj);
    if (p != 0 && (g.ld32(obj + 8) & 1u) != 0)
    {
        jal(rdram, ctx, runtime, 0x2E07A8u, {0x708090u, p});
        g.st32(obj + 8, g.ld32(obj + 8) & ~1u);
    }
    ret(ctx, obj);
}
