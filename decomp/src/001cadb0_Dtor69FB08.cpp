// 0x1CADB0 Dtor69FB08(obj, flags): destructor: obj+0x258 = 0x69FB08 (its table); if obj+0x260 is set, 0x1B6D68(it, 3)
// and it is cleared; if obj+0x274 is set, 0x2022E0(it) (frees it) and it is cleared; then 0x1AEEA0(obj, flags) (the
// base class).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CADB0, Dtor69FB08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    setReg(ctx, 2, 0x69FB08u);
    g.st32(obj + 0x258u, 0x69FB08u);
    const uint32_t a = g.ld32(obj + 0x260u);
    setReg(ctx, 4, a);
    if (a != 0)
    {
        call(rdram, ctx, runtime, 0x1B6D68u, {a, 3u});
        g.st32(obj + 0x260u, 0);
    }
    const uint32_t b = g.ld32(obj + 0x274u);
    setReg(ctx, 4, b);
    if (b != 0)
    {
        call(rdram, ctx, runtime, 0x2022E0u);
        g.st32(obj + 0x274u, 0);
    }
    setReg64(ctx, 4, obj64);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1AEEA0u);
    retVoid(ctx);
}
