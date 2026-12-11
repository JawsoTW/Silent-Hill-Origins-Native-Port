// 0x13A538 ReleaseAll_13A538(obj): for each of the obj->+0x44 12-byte entries at obj + 0x48: with s =
// entry->+4: when s is set and r = func_25E7D8 (0x25E7D8)(s) is nonzero, func_25E668 (0x25E668)(r, s); then
// func_2557E0 (0x2557E0)(entry->+4) and the entry cleared (memset 0x3124F4); then obj->+0x44 = 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13A538, ReleaseAll_13A538, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, g.ld32(obj + 0x44));
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0x44)); ++i)
    {
        const uint32_t e = obj + 0x48 + static_cast<uint32_t>(i) * 0xC;
        const uint32_t s = g.ld32(e + 4);
        if (s != 0)
        {
            const uint32_t r = call(rdram, ctx, runtime, 0x25E7D8u, {s});
            if (r != 0)
                call(rdram, ctx, runtime, 0x25E668u, {r, s});
        }
        call(rdram, ctx, runtime, 0x2557E0u, {g.ld32(e + 4)});
        call(rdram, ctx, runtime, 0x3124F4u, {e, 0, 0xC});
    }
    g.st32(obj + 0x44, 0);
    retVoid(ctx);
}
