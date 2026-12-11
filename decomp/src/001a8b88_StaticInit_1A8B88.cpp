// 0x1A8B88 StaticInit_1A8B88(init, priority): for (1, 0xFFFF): *0x6F8200 = 0, 0x1A8CC8(0x6F8204), *0x6F8410 =
// 0x6F8204, then 0x1A8BE0(0x6F8410).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A8B88, StaticInit_1A8B88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFF);
    if (reg64(ctx, 5) != 0xFFFFu)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, 0x700000u);
    if (reg64(ctx, 4) == 0)
    {
        retVoid(ctx);
        return;
    }
    constexpr uint32_t kBase = 0x6F8200u;
    g.st32(kBase, 0);
    call(rdram, ctx, runtime, 0x1A8CC8u, {kBase + 4u});
    g.st32(kBase + 0x210u, kBase + 4u);
    call(rdram, ctx, runtime, 0x1A8BE0u, {kBase + 0x210u});
    retVoid(ctx);
}
