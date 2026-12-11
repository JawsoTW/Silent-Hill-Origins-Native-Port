// 0x1CF328 Dtor6A0610(obj, flags): destructor: obj+0x258 = 0x6A0610 (its table); if obj+0x260 is set, 0x1B6D68(it, 3)
// and it is cleared; the buffers at obj+0x268 and obj+0x26C are each freed with 0x2022E0 and cleared when set; then
// 0x1AEEA0(obj, flags) (the base class).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CF328, Dtor6A0610, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    setReg(ctx, 2, 0x6A0610u);
    g.st32(obj + 0x258u, 0x6A0610u);
    const uint32_t part = g.ld32(obj + 0x260u);
    setReg(ctx, 4, part);
    if (part != 0)
    {
        call(rdram, ctx, runtime, 0x1B6D68u, {part, 3u});
        g.st32(obj + 0x260u, 0);
    }
    for (const uint32_t off : {0x268u, 0x26Cu})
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
