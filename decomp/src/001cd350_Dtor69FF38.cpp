// 0x1CD350 Dtor69FF38(obj, flags): destructor: obj+0x258 = 0x69FF38 (its table); if obj+0x260 is set, 0x1B6D68(it, 3)
// and it is cleared; the buffers at obj+0x268, +0x26C, +0x270 and +0x274 are each freed with 0x2022E0 and cleared when
// set; then 0x1AEEA0(obj, flags) (the base class).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CD350, Dtor69FF38, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    setReg(ctx, 2, 0x69FF38u);
    g.st32(obj + 0x258u, 0x69FF38u);
    const uint32_t part = g.ld32(obj + 0x260u);
    setReg(ctx, 4, part);
    if (part != 0)
    {
        call(rdram, ctx, runtime, 0x1B6D68u, {part, 3u});
        g.st32(obj + 0x260u, 0);
    }
    for (const uint32_t off : {0x268u, 0x26Cu, 0x270u, 0x274u})
    {
        const uint32_t buf = g.ld32(obj + off);
        setReg(ctx, 4, buf);
        if (buf != 0)
        {
            call(rdram, ctx, runtime, 0x2022E0u);
            g.st32(obj + off, 0);
        }
    }
    setReg64(ctx, 4, obj64);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1AEEA0u);
    retVoid(ctx);
}
