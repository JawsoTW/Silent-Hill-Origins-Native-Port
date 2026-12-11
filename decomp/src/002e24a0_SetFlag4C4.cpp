// 0x2E24A0 SetFlag4C4 (obj, unused, &on): sets or clears bit 2 of obj->+0x4C; when obj->+0x48 is set, 0x2D9C40(it, 8, 1, on);
// returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2E24A0, SetFlag4C4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), on = arg(ctx, 2);
    if (g.ld32(on) != 0)
        g.st32(obj + 0x4C, g.ld32(obj + 0x4C) | 4u);
    else
        g.st32(obj + 0x4C, g.ld32(obj + 0x4C) & ~4u);
    const uint32_t target = g.ld32(obj + 0x48);
    if (target != 0)
        jal(rdram, ctx, runtime, 0x2D9C40u, {target, 8u, 1u, g.ld32(on)});
    ret(ctx, obj);
}
