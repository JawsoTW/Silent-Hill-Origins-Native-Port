// 0x1B9528 ResolvePicture_1B9528(obj): UpdateFlag14From17E428(obj). A name at +0x260 is copied (DuplicateString(name,
// 0)) to +0x264; a '*' in it becomes 'n' and the next character 'w' when Global33830CHas198() says so, else '4'.
// With a copy: when +0x280 is clear, +0x268 = the first word of FindResource_1B44D0(copy). Otherwise +0x268 = the
// first of Load_1B42C0(table, copy) found for the tables 0x69D040, 0x69D050, (*0x339168)->+0x148 and, when
// (*0x33870C)->+0xC is set, GetField8Then4(that); none -> +0x268 = 0x1B4390(copy, 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B9528, ResolvePicture_1B9528, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1AEF80u);
    if (const uint32_t name = g.ld32(obj + 0x260u))
    {
        const uint32_t copy = call(rdram, ctx, runtime, 0x206D58u, {name, 0u});
        g.st32(obj + 0x264u, copy);
        if (const uint32_t star = call(rdram, ctx, runtime, 0x3126DCu, {copy, '*'}))
        {
            g.st8(star, 'n');
            const uint32_t wide = call(rdram, ctx, runtime, 0x1B22E8u); // a0 / a1 as strchr left them
            g.st8(star + 1u, wide != 0 ? 'w' : '4');
        }
    }
    const uint32_t copy = g.ld32(obj + 0x264u);
    if (copy == 0)
        return retVoid(ctx);
    if (g.ld32(obj + 0x280u) == 0)
    {
        const uint32_t found = call(rdram, ctx, runtime, 0x1B44D0u, {copy, copy}); // a1 still holds the copy
        g.st32(obj + 0x268u, g.ld32(found));
        return retVoid(ctx);
    }
    auto tryLoad = [&](uint32_t table) {
        const uint32_t r = call(rdram, ctx, runtime, 0x1B42C0u, {table, g.ld32(obj + 0x264u)});
        g.st32(obj + 0x268u, r);
        return r != 0;
    };
    if (tryLoad(0x69D040u) || tryLoad(0x69D050u) || tryLoad(g.ld32(g.ld32(0x339168u) + 0x148u)))
        return retVoid(ctx);
    if (const uint32_t scene = g.ld32(g.ld32(0x33870Cu) + 0xCu))
        tryLoad(call(rdram, ctx, runtime, 0x178960u, {scene}));
    if (const uint32_t r = g.ld32(obj + 0x268u))
        return ret(ctx, r);
    g.st32(obj + 0x268u, call(rdram, ctx, runtime, 0x1B4390u, {g.ld32(obj + 0x264u), 0u}));
    retVoid(ctx);
}
