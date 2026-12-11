// 0x1683C8 Call168450IfKey6F8880(obj, p): DoNothing_13C2F0 (0x13C2F0) with the arguments as they came; when
// *p == the word at 0x6F8880: returns 0x168450(obj, p->+4), else returns 0x700000 (that address's upper half, as
// the code leaves it)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1683C8, Call168450IfKey6F8880, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C2F0u);
    if (g.ld32(p) != g.ld32(0x6F8880u))
    {
        ret(ctx, 0x700000u);
        return;
    }
    call(rdram, ctx, runtime, 0x168450u, {obj, g.ld32(p + 4)});
    retVoid(ctx);
}
