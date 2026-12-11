// 0x1035B8 StopSounds_1035B8(obj, all): each of the obj->+0x25C sounds kept at +0x21C that is to stop (all
// set, or func_1657E8 (0x1657E8) or func_165828 (0x165828)(*0x338668, it) says so) is stopped with func_164248
// (0x164248)(*0x338668, it) and noted on the stack; then func_103880 (0x103880)(obj, it) for each noted one
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1035B8, StopSounds_1035B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), all = arg(ctx, 1);
    const Frame frame(ctx, 0xE0);
    uint32_t stopped = 0;
    for (uint32_t i = 0; i < g.ld32(obj + 0x25C); ++i)
    {
        const uint32_t slot = obj + 0x21C + i * 4;
        bool stop = all != 0;
        if (!stop)
            stop = call(rdram, ctx, runtime, 0x1657E8u, {g.ld32(0x338668u), g.ld32(slot)}) != 0;
        if (!stop)
            stop = call(rdram, ctx, runtime, 0x165828u, {g.ld32(0x338668u), g.ld32(slot)}) != 0;
        if (!stop)
            continue;
        call(rdram, ctx, runtime, 0x164248u, {g.ld32(0x338668u), g.ld32(slot)});
        g.st32(frame.at(stopped * 4), g.ld32(slot));
        ++stopped;
    }
    for (uint32_t i = 0; i < stopped; ++i)
        call(rdram, ctx, runtime, 0x103880u, {obj, g.ld32(frame.at(i * 4))});
    ret(ctx, 0);
}
