// 0x1CA548 Dtor_69F838(obj, flags): destructor of the class with vtable 0x69F838 (+0x258): its part at +0x264 is
// deleted (0x1B6D68(part, 3)) and cleared, the six buffers at +0x400 freed (0x2022E0) and cleared, then the base
// destructor 0x1AEEA0(obj, flags) runs.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CA548, Dtor_69F838, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5); // passed on as the whole register
    g.st32(obj + 0x258u, 0x69F838u);
    if (g.ld32(obj + 0x264u) != 0)
        call(rdram, ctx, runtime, 0x1B6D68u, {g.ld32(obj + 0x264u), 3u});
    g.st32(obj + 0x264u, 0);
    for (uint32_t i = 0; i < 6; ++i)
    {
        const uint32_t slot = obj + 0x400u + 4u * i;
        if (g.ld32(slot) != 0)
            call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(slot)});
        g.st32(slot, 0);
    }
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1AEEA0u, {});
    retVoid(ctx);
}
