// 0x2D9F48 GetOrCreate14 (obj): p = obj->+0x14; when set, p->+0x10 = 1; else p = 0x2E0600(0x707BF8, 0x3080B) and p->+0x10 = 0;
// returns p
#include "decomp_d.h"

PS2X_DECOMP(0x2D9F48, GetOrCreate14, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t p = g.ld32(arg(ctx, 0) + 0x14);
    if (p != 0)
    {
        g.st32(p + 0x10, 1);
        ret(ctx, p);
        return;
    }
    p = jal(rdram, ctx, runtime, 0x2E0600u, {0x707BF8u, 0x3080Bu});
    g.st32(p + 0x10, 0);
    ret(ctx, p);
}
