// 0x107270 ReadChunkSettings(obj, ...): a cursor on its stack is set up by InitPair_1FC320 (0x1FC700)(&cursor, a1 as
// it
// came, the word at 0x6B4234); then for each record {size +0, tag +4, value +8} until one with size 0: tag 0: obj->+0
// = value; 1: obj->+4 = value; 2 / 3: obj->+0xC / obj->+8 = value, and when that is not 0 and obj->+0x30 is set,
// MarkAllTrees (0x1ED558)(obj->+0x30); the cursor moves on by the size and 0x1FC320(&cursor, 1) is called; returns
// the last cursor (0 when there was no record)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x107270, ReadChunkSettings, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    const uint32_t cur = frame.at(0);
    call(rdram, ctx, runtime, 0x1FC700u, {cur, arg(ctx, 1), g.ld32(0x6B4234u)});
    uint32_t rec = g.ld32(cur);
    if (g.ld32(rec) == 0)
    {
        ret(ctx, 0);
        return;
    }
    do
    {
        rec = g.ld32(cur);
        const uint32_t tag = g.ld32(rec + 4);
        if (tag == 1)
            g.st32(obj + 4, g.ld32(rec + 8));
        else if (tag == 0)
            g.st32(obj + 0, g.ld32(rec + 8));
        else if (tag == 2 || tag == 3)
        {
            const uint32_t value = g.ld32(rec + 8);
            g.st32(obj + (tag == 2 ? 0xCu : 8u), value);
            if (value != 0)
            {
                const uint32_t trees = g.ld32(obj + 0x30);
                if (trees != 0)
                    call(rdram, ctx, runtime, 0x1ED558u, {trees});
            }
            rec = g.ld32(cur);
        }
        g.st32(cur, rec + g.ld32(rec));
        call(rdram, ctx, runtime, 0x1FC320u, {cur, 1});
    } while (g.ld32(g.ld32(cur)) != 0);
    ret(ctx, g.ld32(cur));
}
