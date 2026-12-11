// 0x1FF3D0 AssignRef1FECD8(a, ref, b, c): 0x1FEC30(a, ref, b, c), 0x1FEB08(ref), 0x1FE690(ref, b, c); then, unless
// ref+0 is the shared empty one (word 0x701A70, which is then returned), 0x1FECD8(a, ref, c, 0x8000) (tail).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FF3D0, AssignRef1FECD8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t a = arg(ctx, 0), ref = arg(ctx, 1), b = arg(ctx, 2), c = arg(ctx, 3);
    call(rdram, ctx, runtime, 0x1FEC30u);
    call(rdram, ctx, runtime, 0x1FEB08u, {ref});
    call(rdram, ctx, runtime, 0x1FE690u, {ref, b, c});
    const uint32_t empty = g.ld32(0x701A70u);
    setReg(ctx, 3, 0x700000u);
    if (g.ld32(ref) == empty)
    {
        setReg(ctx, 4, a);
        ret(ctx, empty);
        return;
    }
    call(rdram, ctx, runtime, 0x1FECD8u, {a, ref, c, 0x8000u});
    retVoid(ctx);
}
