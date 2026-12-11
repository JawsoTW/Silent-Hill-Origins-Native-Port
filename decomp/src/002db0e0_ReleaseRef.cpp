// 0x2DB0E0 ReleaseRef (obj): while refs are left (obj->+0xC) takes one off and returns 0; else unlinks obj from its list
// (+0x14 next, +0x18 prev), frees it with 0x2DC200 unless bit 0 of obj->+0x10 is set, and returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2DB0E0, ReleaseRef, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t refs = g.ld32(obj + 0xC);
    if (refs != 0)
    {
        g.st32(obj + 0xC, refs - 1);
        ret(ctx, 0);
        return;
    }
    g.st32(g.ld32(obj + 0x18), g.ld32(obj + 0x14));
    g.st32(g.ld32(obj + 0x14) + 4, g.ld32(obj + 0x18));
    if ((g.ld32(obj + 0x10) & 1u) == 0)
        jal(rdram, ctx, runtime, 0x2DC200u, {obj, obj});
    ret(ctx, 1);
}
