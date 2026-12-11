// 0x140238 Check25E8F8Else17BAA8(obj): 0 when obj->+0x48 is 0; r = 0x25E8F8(obj->+0x44): non-zero (all 64 bits):
// returns r; else returns 0x17BAA8(the word at 0x33870C, obj->+0x44, obj->+0xC)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x140238, Check25E8F8Else17BAA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x48) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x25E8F8u, {g.ld32(obj + 0x44)});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x17BAA8u, {g.ld32(0x33870Cu), g.ld32(obj + 0x44), g.ld32(obj + 0xC)});
    retVoid(ctx);
}
