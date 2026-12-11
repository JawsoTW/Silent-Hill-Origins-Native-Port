// 0x2E2050 StopPlayback (obj): with s = obj + 0x40: when bit 1 of s->+0xC is set, 0x2E01F0(s, mode) with mode 2, or 1 when s->+8 is set
// and 0x2D9DC0(it, 6, 2, 0) returns 0; then clears s->+0x5C; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2E2050, StopPlayback, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), s = obj + 0x40;
    if (g.ld32(s + 0xC) & 2u)
    {
        uint32_t mode = 2;
        const uint32_t target = g.ld32(s + 8);
        if (target != 0)
        {
            jal(rdram, ctx, runtime, 0x2D9DC0u, {target, 6u, 2u, 0u});
            if (reg64(ctx, 2) == 0)
                mode = 1;
        }
        jal(rdram, ctx, runtime, 0x2E01F0u, {s, mode});
    }
    g.st32(s + 0x5C, 0);
    ret(ctx, obj);
}
