// 0x1BDD50 Stop_1BDD50(obj): +0x20 = 0; 0x1AF560(0); a sound handle at +0x398 is released (0x190338(the word at
// 0x338B2C, it)), freed (0x2022E0) and cleared; 0x1BD758(+0x364's part); the slot word at +0x308 + 4 * index(+0x2AC)
// = the first word of what 0x1BE2D0(obj) returns (0 for none); index 2 also runs 0x1BE1D0(obj); finally the word
// that +0x360 points at is cleared when set.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BDD50, Stop_1BDD50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x20u, 0);
    call(rdram, ctx, runtime, 0x1AF560u, {0u});
    const uint32_t sound = g.ld32(obj + 0x398u);
    setReg(ctx, 2, 0x340000u);
    setReg(ctx, 5, sound);
    if (sound != 0)
    {
        call(rdram, ctx, runtime, 0x190338u, {g.ld32(0x338B2Cu)});
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x398u)});
        g.st32(obj + 0x398u, 0);
    }
    call(rdram, ctx, runtime, 0x1BD758u, {g.ld32(obj + 0x364u)});
    const uint32_t found = call(rdram, ctx, runtime, 0x1BE2D0u, {obj});
    const uint32_t slot = obj + (g.ld32(obj + 0x2ACu) << 2);
    g.st32(slot + 0x308u, found != 0 ? g.ld32(found) : 0u);
    const uint32_t index = g.ld32(obj + 0x2ACu);
    setReg(ctx, 3, index);
    setReg(ctx, 2, 2);
    if (index == 2)
        call(rdram, ctx, runtime, 0x1BE1D0u, {obj});
    const uint32_t flag = g.ld32(obj + 0x360u);
    setReg(ctx, 4, flag);
    const uint32_t value = g.ld32(flag);
    if (value != 0)
        g.st32(flag, 0);
    ret(ctx, value);
}
