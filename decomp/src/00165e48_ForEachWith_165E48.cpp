// 0x165E48 ForEachWith_165E48(unused, list, x, y): runs func_165D38 (0x165D38) on each entry of list with the pair
// {x, y} (func_255168 (0x255168)(list, 0x165D38, &pair))
#include "ps2x_decomp.h"

PS2X_DECOMP(0x165E48, ForEachWith_165E48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 1), x = arg(ctx, 2), y = arg(ctx, 3);
    const Frame frame(ctx, 0x50);
    call(rdram, ctx, runtime, 0x3124F4u, {frame.at(0), 0, 8});
    g.st32(frame.at(0), x);
    g.st32(frame.at(4), y);
    call(rdram, ctx, runtime, 0x255168u, {list, 0x165D38u, frame.at(0)});
    retVoid(ctx);
}
