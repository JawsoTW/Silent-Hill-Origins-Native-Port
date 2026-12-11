// 0x18FE68 PickFieldE0(obj): cur = obj->+0x6C, or GetPartE0UnlessKind11 (0x191330)(obj) when obj->+0xE4
// is set; picks v = (cur kind cur->+0x50 2, or no cur) obj->+0x78, else the first of the obj->+0x4C entries of
// obj->+0x50 when there are any; (kind 3) obj->+0x74, else *(obj->+0x40); and calls SetFieldE0 (0x191370)(obj, v),
// returning 1; returns 0 when it picks nothing (or for other kinds)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18FE68, PickFieldE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t objWhole = reg64(ctx, 4);
    uint64_t cur = sext(g.ld32(obj + 0x6C));
    if (g.ld32(obj + 0xE4) != 0)
    {
        call(rdram, ctx, runtime, 0x191330u);
        cur = reg64(ctx, 2);
    }
    uint32_t kind = 2;
    if (cur != 0)
    {
        kind = g.ld32(static_cast<uint32_t>(cur) + 0x50);
        if (kind != 2 && kind != 3)
        {
            ret(ctx, 0);
            return;
        }
    }
    uint32_t v;
    if (kind == 3)
    {
        v = g.ld32(obj + 0x74);
        if (v == 0)
            v = g.ld32(g.ld32(obj + 0x40));
    }
    else
    {
        v = g.ld32(obj + 0x78);
        if (v == 0)
        {
            if (static_cast<int32_t>(g.ld32(obj + 0x4C)) <= 0)
            {
                ret(ctx, 0);
                return;
            }
            v = g.ld32(g.ld32(obj + 0x50));
        }
    }
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, v);
    call(rdram, ctx, runtime, 0x191370u);
    ret(ctx, 1);
}
