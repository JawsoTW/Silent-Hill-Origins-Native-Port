// 0x1DD990 Call276310OfC_Plus10(obj): 0x276310(word at obj+0xC) + 0x10.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DD990, Call276310OfC_Plus10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t r = call(rdram, ctx, runtime, 0x276310u, {g.ld32(arg(ctx, 0) + 0xCu)});
    ret(ctx, r + 0x10u);
}
