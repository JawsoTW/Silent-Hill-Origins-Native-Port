// 0x106AF8 ReadRecords_106AF8(obj, x): the base reader func_13BF68 (0x13BF68)(obj, x); the first time (+0x54 = 0):
// each record r of x found by func_1FC700 (0x1FC700)(&cursor, x, *0x701A68) with kind r->+4 = 0 is appended to the
// list
// at +0x44 (count, +0x48 head, +0x4C tail) as a 12 byte node {r + 8, next 0, prev = the old tail} from func_202160
// (0x202160)(12); then the
// sound *0x6B45E0 is asked (func_1FF460 (0x1FF460)(&{handle, 0}) while live) and an answer goes to func_106E90
// (0x106E90)
// (obj, it), func_1FF260 (0x1FF260)(obj + 0x38, 0x6B46A0, 0, 0x8000) and +0x54 = 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x106AF8, ReadRecords_106AF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    const uint32_t cursor = frame.at(0), ask = frame.at(0x10);
    call(rdram, ctx, runtime, 0x13BF68u, {obj, x});
    if (g.ld32(obj + 0x54) != 0)
    {
        ret(ctx, g.ld32(obj + 0x54));
        return;
    }
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x701A68u)});
    while (g.ld32(g.ld32(cursor)) != 0)
    {
        const uint32_t r = g.ld32(cursor);
        if (g.ld32(r + 4) == 0)
        {
            const uint32_t node = call(rdram, ctx, runtime, 0x202160u, {0xC});
            g.st32(node + 0, r + 8);
            g.st32(node + 4, 0);
            g.st32(node + 8, g.ld32(obj + 0x4C));
            if (g.ld32(obj + 0x4C) != 0)
                g.st32(g.ld32(obj + 0x4C) + 4, node);
            if (g.ld32(obj + 0x48) == 0)
                g.st32(obj + 0x48, node);
            g.st32(obj + 0x4C, node);
            g.st32(obj + 0x44, g.ld32(obj + 0x44) + 1);
        }
        const uint32_t at = g.ld32(cursor);
        g.st32(cursor, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
    }
    const uint32_t handle = g.ld32(0x6B45E0u);
    g.st32(ask, handle);
    g.st32(ask + 4, 0);
    if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {ask});
    const uint32_t answer = g.ld32(ask + 4);
    if (answer != 0)
        call(rdram, ctx, runtime, 0x106E90u, {obj, answer});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6B46A0u, 0, 0x8000});
    g.st32(obj + 0x54, 1);
    ret(ctx, 1);
}
