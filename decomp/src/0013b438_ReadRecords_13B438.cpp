// 0x13B438 ReadRecords_13B438(obj, x): the base call func_13BF68 (0x13BF68)(obj, x), method 0x40 of obj's
// vtable at +0x34 with x, func_107270 (0x107270)(obj + 0x4C, x), then func_1FC700 (0x1FC700)(&cursor, x, *0x6B47B8)
// finds x's records; for each record r (until one with r->+0 = 0; the next is r + r->+0, then func_1FC320 (0x1FC320)
// (&cursor, 1)): a record of kind 0 puts r->+8 in a word on the stack and, when it and obj->+0xC4 are set, gives
// func_255168 (0x255168)(obj->+0xC4, 0x13BA58, &word)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13B438, ReadRecords_13B438, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u, {obj, x});
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x40));
    const uint32_t method = g.ld32(vtable + 0x44);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta, x});
    call(rdram, ctx, runtime, 0x107270u, {obj + 0x4C, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B47B8u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            if (g.ld32(r + 4) == 0)
            {
                const uint32_t word = g.ld32(r + 8);
                g.st32(frame.at(0x10), word);
                if (g.ld32(obj + 0xC4) != 0 && word != 0)
                    call(rdram, ctx, runtime, 0x255168u, {g.ld32(obj + 0xC4), 0x13BA58u, frame.at(0x10)});
            }
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
