// 0x11C628 HandleMessage_11C628(obj, msg): the messages obj->+0x60 and obj->+0x68 give func_1B0930
// (0x1B0930)(*0x339168, 0x1A, 0, 0, 0) and func_113BA8 (0x113BA8)(*0x33830C, obj); the message *0x6F8908 while +0x110
// is set gives func_1AFB78 (0x1AFB78)(*0x339168, 0, 0) and func_113C58 (0x113C58)(*0x33830C, obj), copies the 64-byte
// matrix +0x90 to obj->+0x40 + 0x10, clears +0xF8 and +0xFC, unregisters 0x6F8908 from obj + 0x38 (func_1FEC30
// (0x1FEC30)), sends the sounds *0x6CBCD8 and +0xE8 ({sound, 0} to func_1FF460 (0x1FF460) unless it is the "none"
// sound
// *0x701A70 or its +0 is 0) and clears +0x110
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11C628, HandleMessage_11C628, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t out = frame.at(0);
    if (g.ld32(msg) == g.ld32(obj + 0x60) || g.ld32(msg) == g.ld32(obj + 0x68))
    {
        call(rdram, ctx, runtime, 0x1B0930u, {g.ld32(0x339168u), 0x1A, 0, 0, 0});
        call(rdram, ctx, runtime, 0x113BA8u, {g.ld32(0x33830Cu), obj});
    }
    if (g.ld32(msg) != g.ld32(0x6F8908u))
    {
        ret(ctx, 0x700000u); // the lui of the message's address
        return;
    }
    if (g.ld32(obj + 0x110) == 0)
    {
        ret(ctx, 0x340000u); // set in the branch delay slot
        return;
    }
    call(rdram, ctx, runtime, 0x1AFB78u, {g.ld32(0x339168u), 0, 0});
    call(rdram, ctx, runtime, 0x113C58u, {g.ld32(0x33830Cu), obj});
    const uint32_t model = g.ld32(obj + 0x40);
    for (uint32_t i = 0; i < 0x40; i += 8)
        g.stu64(model + 0x10 + i, g.ldu64(obj + 0x90 + i));
    setReg64(ctx, 3, g.ldu64(obj + 0xB0)); // v1, a2, a3, t0 still hold the last four words copied
    for (int k = 0; k < 3; ++k)
        setReg64(ctx, 6 + k, g.ldu64(obj + 0xB8 + 8 * k));
    g.st32(obj + 0xF8, 0);
    g.st32(obj + 0xFC, 0);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8908u});
    const uint32_t first = g.ld32(0x6CBCD8u);
    if (first != g.ld32(0x701A70u) && g.ld32(first) != 0)
    {
        g.st32(out, first);
        g.st32(out + 4, 0);
        call(rdram, ctx, runtime, 0x1FF460u, {out});
    }
    uint32_t v0 = g.ld32(0x701A70u);
    const uint32_t second = g.ld32(obj + 0xE8);
    if (second != v0)
    {
        v0 = g.ld32(second);
        if (v0 != 0)
        {
            g.st32(out, second);
            g.st32(out + 4, 0);
            v0 = call(rdram, ctx, runtime, 0x1FF460u, {out});
        }
    }
    g.st32(obj + 0x110, 0);
    ret(ctx, v0);
}
