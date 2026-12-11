// 0x1DA7C8 Destroy1DA7C8(obj): with p = obj+4: if p is set, 0x2266F0(p, 0x1DAA88 (a callback), 0), 0x226668(p) when
// its word at +4 is set, 0x255FC0(obj, 0) and 0x1DAA58(p). If obj+0x3C is set, 0x2558B8(it, obj). Then if r =
// 0x25E558(obj) is set, 0x25E4F8(r, obj); then 0x2554D0(obj).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DA7C8, Destroy1DA7C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    const uint32_t p = g.ld32(obj + 4u);
    setReg(ctx, 5, 0x1E0000u);
    if (p != 0)
    {
        call(rdram, ctx, runtime, 0x2266F0u, {p, 0x1DAA88u, 0u});
        const uint32_t w = g.ld32(p + 4u);
        setReg(ctx, 3, w);
        if (w != 0)
            call(rdram, ctx, runtime, 0x226668u, {p});
        setReg64(ctx, 4, obj64);
        setReg(ctx, 5, 0);
        call(rdram, ctx, runtime, 0x255FC0u);
        call(rdram, ctx, runtime, 0x1DAA58u, {p});
    }
    const uint32_t link = g.ld32(obj + 0x3Cu);
    setReg(ctx, 4, link);
    if (link != 0)
    {
        setReg64(ctx, 5, obj64);
        call(rdram, ctx, runtime, 0x2558B8u);
    }
    setReg64(ctx, 4, obj64);
    call(rdram, ctx, runtime, 0x25E558u);
    const uint64_t r = reg64(ctx, 2);
    setReg64(ctx, 4, r);
    if (r != 0)
    {
        setReg64(ctx, 5, obj64);
        call(rdram, ctx, runtime, 0x25E4F8u);
    }
    setReg64(ctx, 4, obj64);
    call(rdram, ctx, runtime, 0x2554D0u);
    retVoid(ctx);
}
