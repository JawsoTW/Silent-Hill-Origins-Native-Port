// 0x1A57F0 GetPart_1A57F0(obj): builds it first with 0x1A54B8(obj) while obj+0x18 is 0; returns obj + 0x10.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A57F0, GetPart_1A57F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x18u) == 0)
        call(rdram, ctx, runtime, 0x1A54B8u, {obj});
    ret(ctx, obj + 0x10u);
}
