// 0x2EA118 GetStateF40 (obj, unused, &out): *out = 2 when bit 2 of obj->+0x1300 (read through the uncached mirror 0x20000000) is
// set, else obj->+0xF40; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2EA118, GetStateF40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t status = g.ld32(((obj + 0x1080) | 0x20000000u) + 0x280);
    const uint32_t value = (status & 4) ? 2u : g.ld32(obj + 0xF40);
    g.st32(arg(ctx, 2), value);
    ret(ctx, obj);
}
