// 0x106820 SelectByName_106820(obj, name): func_1069B8 (0x1069B8)(obj, name) first when +0x4B8 is set; then,
// with entries (obj->+0), +0x4B8 clear and name set: +0x4BC = -1, h = func_197100 (0x197100)(name, 0x30), and the
// first entry i (0x78 bytes from obj + 4) whose hash +0x64 is h and whose name +0x34 matches (func_1971A0 (0x1971A0))
// becomes +0x4BC and is started (func_106930 (0x106930)(obj)), returning 1; else 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x106820, SelectByName_106820, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1);
    if (g.ld32(obj + 0x4B8) != 0)
        call(rdram, ctx, runtime, 0x1069B8u, {obj, name});
    if (g.ld32(obj) == 0 || g.ld32(obj + 0x4B8) != 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(obj + 0x4BC, 0xFFFFFFFFu);
    if (name == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t h = call(rdram, ctx, runtime, 0x197100u, {name, 0x30});
    for (uint32_t i = 0; i < g.ld32(obj); ++i)
    {
        const uint32_t entry = obj + 4 + i * 0x78;
        if (g.ld32(entry + 0x64) != h)
            continue;
        if (call(rdram, ctx, runtime, 0x1971A0u, {entry + 0x34, name}) == 0)
            continue;
        g.st32(obj + 0x4BC, i);
        call(rdram, ctx, runtime, 0x106930u, {obj});
        ret(ctx, 1);
        return;
    }
    ret(ctx, 0);
}
