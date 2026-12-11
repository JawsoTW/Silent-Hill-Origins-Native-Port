// 0x101C50 FindByName_101C50(obj, name): with h = the hash function at *0x7310BC called on name: the index of
// the first of the obj->+0xE4 0x60-byte entries at obj->+0xD8 for which func_317358 (0x317358)(entry, name, h) is 0;
// -1 when none
#include "ps2x_decomp.h"

PS2X_DECOMP(0x101C50, FindByName_101C50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1);
    const uint32_t hashFn = g.ld32(0x7310BCu);
    setReg(ctx, 2, hashFn);
    const uint32_t h = call(rdram, ctx, runtime, hashFn, {name});
    for (uint32_t i = 0; i < g.ld32(obj + 0xE4); ++i)
    {
        if (call(rdram, ctx, runtime, 0x317358u, {g.ld32(obj + 0xD8) + i * 0x60, name, h}) == 0)
        {
            ret(ctx, i);
            return;
        }
    }
    ret(ctx, 0xFFFFFFFFu);
}
