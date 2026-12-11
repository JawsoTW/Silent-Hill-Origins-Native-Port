// 0x1758B8 Destroy_1758B8(obj, flags): a destructor: vtables +0x3C = 0x696138 and +0x34 = 0x696158; releases
// each of the 5 handles at +0x5C (func_202350 (0x202350)) that is set and clears it; SetChildOff_15C (0x1B28E0)(the
// object at 0x339168, 0x11); then the base destructor func_176088 (0x176088)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1758B8, Destroy_1758B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    g.st32(obj + 0x3C, 0x696138u);
    g.st32(obj + 0x34, 0x696158u);
    for (uint32_t i = 0; i < 5; ++i)
    {
        const uint32_t handle = obj + 0x5C + 4 * i;
        if (g.ld32(handle) != 0)
        {
            call(rdram, ctx, runtime, 0x202350u, {g.ld32(handle)});
            g.st32(handle, 0);
        }
    }
    call(rdram, ctx, runtime, 0x1B28E0u, {g.ld32(0x339168u), 0x11});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x176088u);
    retVoid(ctx);
}
