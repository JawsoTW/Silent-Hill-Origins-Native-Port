// 0x1ED508 DtorVcallOf24CB50(obj, flags, ...): t = 0x24CB50(obj, flags, ...); the function at t+4 is called with the
// word at obj+8; then if flags bit 0 is set, 0x2022E0(obj) (frees it).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1ED508, DtorVcallOf24CB50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t t = call(rdram, ctx, runtime, 0x24CB50u);
    const uint32_t fn = g.ld32(t + 4u);
    setReg(ctx, 3, fn);
    setReg(ctx, 4, g.ld32(static_cast<uint32_t>(obj) + 8u));
    call(rdram, ctx, runtime, fn);
    if ((flags & 1u) != 0)
    {
        setReg64(ctx, 4, obj);
        call(rdram, ctx, runtime, 0x2022E0u);
    }
    retVoid(ctx);
}
