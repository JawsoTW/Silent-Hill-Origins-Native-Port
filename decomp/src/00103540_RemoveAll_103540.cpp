// 0x103540 RemoveAll_103540(obj): for each of the obj->+0x28C words at obj + 0x274: func_164248 (0x164248)(*0x338668,
// word); then obj->+0x28C = 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x103540, RemoveAll_103540, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, g.ld32(obj + 0x28C));
    for (uint32_t i = 0; i < g.ld32(obj + 0x28C); ++i)
        call(rdram, ctx, runtime, 0x164248u, {g.ld32(0x338668u), g.ld32(obj + 0x274 + i * 4)});
    g.st32(obj + 0x28C, 0);
    ret(ctx, 0); // v0 is the last loop test, which is 0
}
