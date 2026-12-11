// 0x1064A0 AddEntry_1064A0(obj, x): with fewer than 10 entries (obj->+0): when func_2018F0 (0x2018F0)(x, &a,
// 0, &b) finds r, func_197160 (0x197160)(0x6898B0, a) is set, b is set and func_106760 (0x106760)(obj, b) is -1 (not
// there yet): a new entry e at obj + 4 + count * 0x78 gets +0x70 = r->+0x18, the 0x30-byte name b (func_206E68
// (0x206E68)(e, b, 0x30)), +0x30 = func_197100 (0x197100)(e, 0x30), func_106598 (0x106598)(obj, e), and the count
// goes up; returns 1 when added, else 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1064A0, AddEntry_1064A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    if (g.ld32(obj) >= 10)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t r = call(rdram, ctx, runtime, 0x2018F0u, {x, frame.at(0), 0, frame.at(4)});
    if (r == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (call(rdram, ctx, runtime, 0x197160u, {0x6898B0u, g.ld32(frame.at(0))}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t b = g.ld32(frame.at(4));
    if (b == 0 || call(rdram, ctx, runtime, 0x106760u, {obj, b}) != 0xFFFFFFFFu)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t e = obj + g.ld32(obj) * 0x78 + 4;
    g.st32(e + 0x70, g.ld32(r + 0x18));
    call(rdram, ctx, runtime, 0x206E68u, {e, g.ld32(frame.at(4)), 0x30});
    g.st32(e + 0x30, call(rdram, ctx, runtime, 0x197100u, {e, 0x30}));
    call(rdram, ctx, runtime, 0x106598u, {obj, e});
    g.st32(obj, g.ld32(obj) + 1);
    ret(ctx, 1);
}
