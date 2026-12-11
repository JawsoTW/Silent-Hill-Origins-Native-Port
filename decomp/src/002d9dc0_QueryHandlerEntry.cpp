// 0x2D9DC0 QueryHandlerEntry (obj, index, unused, &ok): entry = obj->+4->+8 + index*8 ({handler, u16 id}); handler(obj->+0, id,
// &result) with result in the 0x40-byte stack frame; if ok is given it is set to 1 when the handler returned non-zero
// (and obj isn't 0), else 0. Returns the result word
#include "decomp_d.h"

PS2X_DECOMP(0x2D9DC0, QueryHandlerEntry, ps2x_decomp::Calls)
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
