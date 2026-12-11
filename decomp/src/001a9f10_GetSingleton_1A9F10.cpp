// 0x1A9F10 GetSingleton_1A9F10(): the object at 0x6F8420, built by 0x1A9F68 on first use (flag at 0x6F8510), with
// its destructor 0x1AA358 registered by 0x314EB8.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A9F10, GetSingleton_1A9F10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (g.ld32(0x6F8510u) == 0)
    {
        call(rdram, ctx, runtime, 0x1A9F68u, {0x6F8420u});
        g.st32(0x6F8510u, 1);
        call(rdram, ctx, runtime, 0x314EB8u, {0x1AA358u});
    }
    ret(ctx, 0x6F8420u);
}
