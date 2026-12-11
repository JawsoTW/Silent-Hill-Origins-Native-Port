// 0x1894A0 IsDifferent_1894A0(obj): 1 unless func_189500 (0x189500)(obj) says so and obj's name at +0x9C is a
// non-empty string; then whether func_190E98 (0x190E98)(the object at 0x338B2C, name) differs from obj->+0xA0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1894A0, IsDifferent_1894A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (call(rdram, ctx, runtime, 0x189500u) == 0)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t name = g.ld32(obj + 0x9C);
    setReg(ctx, 2, 1);
    if (name == 0)
    {
        retVoid(ctx);
        return;
    }
    if (g.ld8(name) == 0)
    {
        ret(ctx, 1);
        return;
    }
    call(rdram, ctx, runtime, 0x190E98u, {g.ld32(0x338B2Cu), name});
    ret(ctx, (sext(g.ld32(obj + 0xA0)) ^ reg64(ctx, 2)) != 0 ? 1u : 0u);
}
