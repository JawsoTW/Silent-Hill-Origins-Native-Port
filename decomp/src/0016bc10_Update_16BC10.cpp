// 0x16BC10 Update_16BC10(obj): when the object at the word 0x339168 has +0x150 set: AddClamp01_1C (0x1EFB30)(the word
// 0x6B4120), obj->+0x70 = Call1807D8On6BFA38 (0x180DF8)(obj->+0x54, 0), and (when obj->+0x84 is 0) that object's
// +0x248 = 1. Then func_16B7F0 (0x16B7F0)(obj) when obj->+0x70 is 0. Returns obj->+0x70.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16BC10, Update_16BC10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const uint32_t world = g.ld32(0x339168u);
    if (g.ld32(world + 0x150) != 0)
    {
        call(rdram, ctx, runtime, 0x1EFB30u, {g.ld32(0x6B4120u)});
        const uint32_t result = call(rdram, ctx, runtime, 0x180DF8u, {g.ld32(obj + 0x54), 0});
        const uint32_t flag = g.ld32(obj + 0x84);
        g.st32(obj + 0x70, result);
        if (flag == 0)
            g.st32(g.ld32(0x339168u) + 0x248, 1);
        if (g.ld32(obj + 0x70) == 0)
        {
            setReg64(ctx, 4, objWhole);
            call(rdram, ctx, runtime, 0x16B7F0u);
        }
    }
    ret(ctx, g.ld32(obj + 0x70));
}
