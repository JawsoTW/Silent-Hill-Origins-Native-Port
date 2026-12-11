// 0x13BE90 NameMatches_13BE90(name, x): with name set, func_1FC700 (0x1FC700)(&cursor, x, *0x6B47BC) finds
// x's records and the walk (the next record is r + r->+0, then func_1FC320 (0x1FC320)(&cursor, 1)) stops after the
// first of kind 0 or at a record with +0 = 0; returns 1 when such a record's text r + 8 passes the check through
// *0x7310BC and matches name through *0x7310B8, else 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13BE90, NameMatches_13BE90, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    const uint32_t cursor = frame.at(0);
    if (name == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B47BCu)});
    uint32_t text = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            if (g.ld32(r + 4) == 0)
                text = r + 8;
            g.st32(cursor, r + g.ld32(r));
            setReg(ctx, 3, g.ld32(r + 4));
            setReg(ctx, 6, g.ld32(r));
            setReg(ctx, 7, r + 8);
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (text == 0 && g.ld32(g.ld32(cursor)) != 0);
    }
    if (text == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t check = call(rdram, ctx, runtime, g.ld32(0x7310BCu), {text});
    if (check == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t same = call(rdram, ctx, runtime, g.ld32(0x7310B8u), {name, text});
    ret(ctx, same != 0 ? 1u : 0u);
}
