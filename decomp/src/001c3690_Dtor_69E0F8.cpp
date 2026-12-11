// 0x1C3690 Dtor_69E0F8(obj, flags): destructor of the class with vtable 0x69E0F8 (at +0x258): frees (0x2022E0) and
// clears the buffers at +0x260, +0x264 and the first word of the three 12-byte entries at +0x850, then the base
// destructor 0x1AEEA0(obj, flags) runs.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C3690, Dtor_69E0F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5); // passed on as the whole register
    setReg(ctx, 2, 0x69E0F8u);
    g.st32(obj + 0x258u, 0x69E0F8u);
    for (uint32_t o : {0x260u, 0x264u})
    {
        const uint32_t buffer = g.ld32(obj + o);
        setReg(ctx, 4, buffer);
        if (buffer != 0)
        {
            call(rdram, ctx, runtime, 0x2022E0u, {buffer});
            g.st32(obj + o, 0);
        }
    }
    for (uint32_t entry = obj + 0x850u; entry < obj + 0x874u; entry += 0xCu)
    {
        const uint32_t buffer = g.ld32(entry);
        setReg(ctx, 4, buffer);
        if (buffer != 0)
        {
            call(rdram, ctx, runtime, 0x2022E0u, {buffer});
            g.st32(entry, 0);
        }
    }
    setReg(ctx, 2, 0);
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1AEEA0u, {});
    retVoid(ctx);
}
