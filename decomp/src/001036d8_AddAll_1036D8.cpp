// 0x1036D8 AddAll_1036D8(obj): for each of the obj->+0x25C words at obj + 0x21C: func_165BC0 (0x165BC0)(*0x338668,
// word)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1036D8, AddAll_1036D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, g.ld32(obj + 0x25C));
    for (uint32_t i = 0; i < g.ld32(obj + 0x25C); ++i)
        call(rdram, ctx, runtime, 0x165BC0u, {g.ld32(0x338668u), g.ld32(obj + 0x21C + i * 4)});
    ret(ctx, 0); // v0 is the last loop test, which is 0
}
