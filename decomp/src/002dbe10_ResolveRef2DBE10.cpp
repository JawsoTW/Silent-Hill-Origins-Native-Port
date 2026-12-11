// 0x2DBE10 ResolveRef2DBE10 (ref): when ref->+4 == 1 (by name), looks ref->+0 up with 0x2DC060(0x707C98, it): found: ref->+0 = it,
// ref->+4 = 0, returns ref; not found: 0. Otherwise returns ref
#include "decomp_d.h"

PS2X_DECOMP(0x2DBE10, ResolveRef2DBE10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ref = arg(ctx, 0);
    if (g.ld32(ref + 4) != 1)
    {
        ret(ctx, ref);
        return;
    }
    const uint32_t found = jal(rdram, ctx, runtime, 0x2DC060u, {0x707C98u, g.ld32(ref)});
    if (found == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(ref, found);
    g.st32(ref + 4, 0);
    ret(ctx, ref);
}
