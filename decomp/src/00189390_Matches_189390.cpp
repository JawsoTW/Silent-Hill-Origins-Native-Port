// 0x189390 Matches_189390(obj, x): whether func_189500 (0x189500)(obj, x) says so, obj's name at +0xA8 is a
// non-empty string and func_1971A0 (0x1971A0)(name, x) says so (1 or 0)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x189390, Matches_189390, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    if (call(rdram, ctx, runtime, 0x189500u) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t name = g.ld32(obj + 0xA8);
    if (name == 0 || g.ld8(name) == 0)
    {
        setReg(ctx, 4, name);
        ret(ctx, 0);
        return;
    }
    const uint32_t r = call(rdram, ctx, runtime, 0x1971A0u, {name, x});
    ret(ctx, r != 0 ? 1u : 0u);
}
