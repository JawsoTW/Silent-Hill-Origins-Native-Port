// 0x1C8168 Dtor_69F5C0(obj, flags): destructor of the class with vtable 0x69F5C0 (+0x258): its sound at +0x260 is
// deleted (0x1B6D68(sound, 3)), the names at +0x28C and +0x294 freed (0x2022E0), each then cleared, and the base
// destructor 0x1AEEA0(obj, flags) runs.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C8168, Dtor_69F5C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5); // passed on as the whole register
    g.st32(obj + 0x258u, 0x69F5C0u);
    if (g.ld32(obj + 0x260u) != 0)
    {
        call(rdram, ctx, runtime, 0x1B6D68u, {g.ld32(obj + 0x260u), 3u});
        g.st32(obj + 0x260u, 0);
    }
    for (const uint32_t at : {0x28Cu, 0x294u})
    {
        if (g.ld32(obj + at) == 0)
            continue;
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + at)});
        g.st32(obj + at, 0);
    }
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1AEEA0u, {});
    retVoid(ctx);
}
