// 0x2D9E38 QueryHandlerEntry2D9E38 (obj, index, unused, &ok): the same code as QueryHandlerEntry (0x2D9DC0): handler from obj->+4->+8 +
// index*8, called as handler(obj->+0, id, &result); ok (if given) = 1 when it returned non-zero, else 0; returns result
#include "decomp_d.h"

PS2X_DECOMP(0x2D9E38, QueryHandlerEntry2D9E38, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), ok = arg(ctx, 3);
    const Frame frame(ctx, 0x40);
    const uint32_t entry = g.ld32(g.ld32(obj + 4) + 8) + (arg(ctx, 1) << 3);
    const uint32_t r = jal(rdram, ctx, runtime, g.ld32(entry), {g.ld32(obj), g.ld16(entry + 4), frame.at(0)});
    const uint32_t found = r != 0 ? obj : 0u;
    if (ok != 0)
        g.st32(ok, found != 0 ? 1u : 0u);
    ret(ctx, g.ld32(frame.at(0)));
}
