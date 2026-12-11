// 0x1EC020 Call226528Of1C(obj): p = word at obj+0x1C; 0 if p or the word at p+4 is 0, else 0x226528(word at p+4).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EC020, Call226528Of1C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(arg(ctx, 0) + 0x1Cu);
    uint32_t x = 0;
    if (p != 0)
        x = g.ld32(p + 4u);
    if (x == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x226528u, {x});
    retVoid(ctx);
}
