// 0x3085F8 SetRasterLayout3 (obj, w, h, d): 0 unless obj is set, w > 0, h >= 3, d > 0; the record r = 0x304358(obj) (when there is none, 0x308368(obj)
// must make one, else 0) must have none of the bits 0x1C in r->+0x3C (else 0); then r->+0x3C = 0x3, +0x38 = w, +0x30 = h * w, +0x34 = d * w * 3; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x3085F8, SetRasterLayout3, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t w = arg(ctx, 1), h = arg(ctx, 2), d = arg(ctx, 3);
    if (obj == 0 || static_cast<int32_t>(w) <= 0 || static_cast<int32_t>(h) < 3 || static_cast<int32_t>(d) <= 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t r = jal(rdram, ctx, runtime, 0x304358u, {static_cast<uint32_t>(obj)});
    if (r != 0)
    {
        if (g.ld32(r + 0x3C) & 0x1Cu)
        {
            ret(ctx, 0);
            return;
        }
    }
    else
    {
        jal(rdram, ctx, runtime, 0x308368u, {static_cast<uint32_t>(obj)});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
        r = jal(rdram, ctx, runtime, 0x304358u, {static_cast<uint32_t>(obj)});
    }
    g.st32(r + 0x3C, 0x3);
    g.st32(r + 0x38, w);
    g.st32(r + 0x30, h * w);
    g.st32(r + 0x34, d * (w * 3));
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
