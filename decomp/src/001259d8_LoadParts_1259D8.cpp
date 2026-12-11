// 0x1259D8 LoadParts_1259D8(obj): for each of the obj->+0xF84 entries of 0x78 bytes whose slot (word +0x74
// of the entry, at obj + 0xFFC + i * 0x78) is still -1: its name +0x34 is formatted into a 0x20-byte buffer on the
// stack (func_313E68 (0x313E68)(buf, 0x20, 0x68BE18, name, 0x20)) and the slot gets func_101BA0 (0x101BA0)(obj, buf)
// unless that is -1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1259D8, LoadParts_1259D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    const uint32_t n = g.ld32(obj + 0xF84);
    if (n == 0)
    {
        retVoid(ctx);
        return;
    }
    for (uint32_t i = 0; i < n; ++i)
    {
        const uint32_t slot = obj + 0xFFC + i * 0x78;
        const bool inside = i < g.ld32(obj + 0xF84);
        if ((inside ? g.ld32(slot) : 0xFFFFFFFFu) != 0xFFFFFFFFu)
            continue;
        const uint32_t name = inside ? obj + 0xF84 + 4 + i * 0x78 + 0x34 : 0u;
        call(rdram, ctx, runtime, 0x313E68u, {frame.at(0), 0x20, 0x68BE18u, name, 0x20});
        const uint32_t r = call(rdram, ctx, runtime, 0x101BA0u, {obj, frame.at(0)});
        if (r != 0xFFFFFFFFu && i < g.ld32(obj + 0xF84))
            g.st32(slot, r);
    }
    ret(ctx, 0);
}
