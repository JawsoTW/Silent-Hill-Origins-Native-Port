// 0x102600 AttachParts_102600(obj, rec): the name rec->+0x664 up to its '.' (func_3126DC (0x3126DC), else all of it,
// func_312AE0 (0x312AE0)) is looked for among the rec->+0x660 parts (0x44 bytes each: name, then id at +0x40) whose
// func_165748 (0x165748)(*0x338668, id, 0) is 3 (func_312DE0 (0x312DE0)(name, part, len) = 0); then every other part
// with an
// id is joined to it (func_1657E0 (0x1657E0)(*0x338668, id, found)); when func_165760 (0x165760) says the part is
// there,
// the method +0x34/+0xA8 fills a place, func_165AB8 (0x165AB8)(*0x338668, id, obj->+0xC, place, 5, 0) with +0xC =
// 0x103150 gives a list whose +0x20 entries go to obj+0x274[+0x28C++], and the part is done when func_1657A8
// (0x1657A8)
// matches that count; else, unless func_165748 says 4, the handle func_101BA0 (0x101BA0)(obj, func_313F10
// (0x313F10)(buf,
// 0x689590, part)) gets func_103380 (0x103380)(obj, handle, id, 0) when it is not -1; returns 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x102600, AttachParts_102600, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), rec = arg(ctx, 1);
    const Frame frame(ctx, 0x110);
    const uint32_t buf = frame.at(0), place = frame.at(0x40);
    const uint32_t finder = 0x338668u;
    uint32_t found = 0;
    const uint32_t dot = call(rdram, ctx, runtime, 0x3126DCu, {g.ld32(rec + 0x664), 0x2E});
    uint32_t len = 0;
    if (dot != 0)
        len = dot - g.ld32(rec + 0x664);
    else
        len = call(rdram, ctx, runtime, 0x312AE0u, {g.ld32(rec + 0x664)});
    for (uint32_t i = 0; i < g.ld32(rec + 0x660); ++i)
    {
        const uint32_t part = rec + 0x44 * i;
        if (call(rdram, ctx, runtime, 0x165748u, {g.ld32(finder), g.ld32(part + 0x40), 0}) != 3)
            continue;
        if (call(rdram, ctx, runtime, 0x312DE0u, {g.ld32(rec + 0x664), part, len}) == 0)
        {
            found = g.ld32(part + 0x40);
            break;
        }
    }
    if (g.ld32(rec + 0x660) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(frame.at(0x60), obj + 4);
    for (uint32_t i = 0; i < g.ld32(rec + 0x660); ++i)
    {
        const uint32_t part = rec + 0x44 * i, id = g.ld32(part + 0x40);
        if (id == found || id == 0)
            continue;
        if (found != 0)
            call(rdram, ctx, runtime, 0x1657E0u, {g.ld32(finder), id, found});
        if (call(rdram, ctx, runtime, 0x165760u, {g.ld32(finder), id}) != 0)
        {
            const uint32_t vtable = g.ld32(obj + 0x34);
            const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xA8));
            const uint32_t method = g.ld32(vtable + 0xAC);
            setReg(ctx, 2, vtable);
            setReg(ctx, 3, method);
            call(rdram, ctx, runtime, method, {obj + delta, place});
            g.st32(frame.at(0x4C), 0x103150u);
            const uint32_t list = call(rdram, ctx, runtime, 0x165AB8u,
                                       {g.ld32(finder), id, g.ld32(g.ld32(frame.at(0x60)) + 8), place, 5, 0});
            for (uint32_t k = 0; k < g.ld32(list + 0x20); ++k)
            {
                const uint32_t n = g.ld32(obj + 0x28C);
                g.st32(obj + 0x274 + 4 * n, g.ld32(list + 4 * k));
                g.st32(obj + 0x28C, n + 1);
            }
            if (g.ld32(list + 0x20) == call(rdram, ctx, runtime, 0x1657A8u, {g.ld32(finder), id}))
                continue;
        }
        if (call(rdram, ctx, runtime, 0x165748u, {g.ld32(finder), id, 0}) == 4)
            continue;
        call(rdram, ctx, runtime, 0x313F10u, {buf, 0x689590u, part});
        const uint32_t handle = call(rdram, ctx, runtime, 0x101BA0u, {obj, buf});
        if (handle != 0xFFFFFFFFu)
            call(rdram, ctx, runtime, 0x103380u, {obj, handle, id, 0});
    }
    ret(ctx, 0);
}
