// 0x3087A0 SetRasterLayout10 (obj, w, h): 0 unless obj is set, w > 0, h > 0; the record r = 0x304358(obj) (when there is none, 0x308368(obj)
// must make one, else 0) must have none of the bits 0xF in r->+0x3C (else 0); then r->+0x3C = 0x10, +0x38 = w, +0x34 = h * w; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x3087A0, SetRasterLayout10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t w = arg(ctx, 1), h = arg(ctx, 2);
    if (obj == 0 || static_cast<int32_t>(w) <= 0 || static_cast<int32_t>(h) <= 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t r = jal(rdram, ctx, runtime, 0x304358u, {static_cast<uint32_t>(obj)});
    if (r != 0)
    {
        if (g.ld32(r + 0x3C) & 0xFu)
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
    g.st32(r + 0x3C, 0x10);
    g.st32(r + 0x38, w);
    g.st32(r + 0x34, h * w);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
