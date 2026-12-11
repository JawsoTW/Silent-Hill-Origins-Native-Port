// 0x156D10 Call156D78IfA8B0(obj, p): DoNothing_13C2F0 (0x13C2F0) with the arguments as they came; then
// 0x156D78(1) when *p == obj->+0xA8; then when *p == obj->+0xB0 returns 0x156D78(0), else returns *p
// (a1 for both calls: as the call before left it)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x156D10, Call156D78IfA8B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C2F0u);
    uint32_t cur = g.ld32(p);
    if (cur == g.ld32(obj + 0xA8))
    {
        call(rdram, ctx, runtime, 0x156D78u, {1});
        cur = g.ld32(p);
    }
    if (cur != g.ld32(obj + 0xB0))
    {
        ret(ctx, cur);
        return;
    }
    call(rdram, ctx, runtime, 0x156D78u, {0});
    retVoid(ctx);
}
