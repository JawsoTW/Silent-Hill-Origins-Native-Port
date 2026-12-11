// 0x1C61D0 Dtor_69EC50(obj, flags): destructor of the class with vtable 0x69EC50 (+0x258): the five buffers at
// +0x284 (0x44 apart) are freed (0x2022E0), the sound at +0x3B4 deleted (0x1B6D68(sound, 3)) and the name at
// +0x3D4 freed, each then cleared; then the base destructor 0x1AEEA0(obj, flags) runs.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C61D0, Dtor_69EC50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5); // passed on as the whole register
    g.st32(obj + 0x258u, 0x69EC50u);
    for (uint32_t i = 0; i < 5; ++i)
    {
        const uint32_t slot = obj + 0x284u + 0x44u * i;
        if (g.ld32(slot) == 0)
            continue;
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(slot)});
        g.st32(slot, 0);
    }
    if (g.ld32(obj + 0x3B4u) != 0)
    {
        call(rdram, ctx, runtime, 0x1B6D68u, {g.ld32(obj + 0x3B4u), 3u});
        g.st32(obj + 0x3B4u, 0);
    }
    if (g.ld32(obj + 0x3D4u) != 0)
    {
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x3D4u)});
        g.st32(obj + 0x3D4u, 0);
    }
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1AEEA0u, {});
    retVoid(ctx);
}
