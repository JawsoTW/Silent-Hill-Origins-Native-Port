// 0x168BB0 SendPartMessage_168BB0(obj, msg): when obj has a part id +8 and is on (+0xC), the flag word 0x3386B8 is
// set, msg's first word is the one at 0x6F8878 and the sound entry obj->+0x10 has a positive count (int16 +6): the
// part GetPart40 (0x13C330)(id) is copied into a message on the stack {obj, its 12 bytes, ..., 2 at +0x1C} that goes
// to the entry's sound handle as {handle, &message} through func_1FF460 (0x1FF460) (unless the handle is the null
// one at 0x701A70 or empty). v0 on the early returns is what the game leaves there.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x168BB0, SendPartMessage_168BB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t part = g.ld32(obj + 8);
    if (part == 0)
        return retVoid(ctx);
    if (g.ld32(obj + 0xC) == 0)
        return ret(ctx, 0x340000u);
    if (g.ld32(0x3386B8u) == 0)
        return ret(ctx, 0x700000u);
    if (g.ld32(msg) != g.ld32(0x6F8878u))
        return ret(ctx, 0x700000u);
    const uint32_t entry = g.ld32(obj + 0x10);
    if (static_cast<int16_t>(g.ld16(entry + 6)) <= 0)
        return ret(ctx, entry);
    const uint32_t found = call(rdram, ctx, runtime, 0x13C330u, {part});
    if (reg64(ctx, 2) == 0)
        return retVoid(ctx);
    const uint32_t message = frame.at(0), pair = frame.at(0x20);
    g.st32(message, obj);
    g.stu64(message + 4, g.ldu64(found));
    g.st32(message + 0xC, g.ld32(found + 8));
    g.st32(message + 0x1C, 2);
    const uint32_t handle = g.ld32(g.ld32(obj + 0x10));
    if (handle == g.ld32(0x701A70u))
        return ret(ctx, g.ld32(obj + 0x10));
    if (g.ld32(handle) == 0)
        return ret(ctx, pair);
    g.st32(pair, handle);
    g.st32(pair + 4, message);
    call(rdram, ctx, runtime, 0x1FF460u, {pair});
    retVoid(ctx);
}
