// 0x1AA4A0 GetSingleton_1AA4A0(): the object at 0x6F8518, built by 0x1AA4F8 on first use (flag at 0x6F8608), with
// its destructor 0x1AA7B8 registered by 0x314EB8.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AA4A0, GetSingleton_1AA4A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (g.ld32(0x6F8608u) == 0)
    {
        call(rdram, ctx, runtime, 0x1AA4F8u, {0x6F8518u});
        g.st32(0x6F8608u, 1);
        call(rdram, ctx, runtime, 0x314EB8u, {0x1AA7B8u});
    }
    ret(ctx, 0x6F8518u);
}
