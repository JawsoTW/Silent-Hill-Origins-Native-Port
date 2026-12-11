// 0x2D9BE8 CallHandlerEntry (obj, index, unused, value): entry = obj->+4->+4 + index*8 ({handler, u16 id}); calls
// handler(obj->+0, id, value, value); returns obj if the handler returned non-zero, else 0
#include "decomp_d.h"

PS2X_DECOMP(0x2D9BE8, CallHandlerEntry, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 3);
    const uint32_t entry = g.ld32(g.ld32(obj + 4) + 4) + (arg(ctx, 1) << 3);
    const uint32_t r = jal(rdram, ctx, runtime, g.ld32(entry), {g.ld32(obj), g.ld16(entry + 4), value});
    ret(ctx, r != 0 ? obj : 0u);
}
