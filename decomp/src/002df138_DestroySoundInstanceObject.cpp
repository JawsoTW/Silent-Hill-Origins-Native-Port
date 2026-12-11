// 0x2DF138 DestroySoundInstanceObject (s): its class (+0xC) +0x10 hook (when set), 0x2DDDA0 on its lists at +0x10 and +0x2C, 0x2DD300(s) and
// 0x2DF5D8(s); then by the flags +0x54: bit 0 puts s back on the class pool (+0x3C) or else on 0x708068 (0x2E07A8); without
// bit 2 it is freed with 0x2DC200
#include "decomp_d.h"

PS2X_DECOMP(0x2DF138, DestroySoundInstanceObject, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t s64 = reg64(ctx, 4);
    const uint32_t s = static_cast<uint32_t>(s64);
    const uint32_t hook = g.ld32(g.ld32(s + 0xC) + 0x10);
    if (hook != 0)
        jal(rdram, ctx, runtime, hook);
    jal(rdram, ctx, runtime, 0x2DDDA0u, {s + 0x10});
    jal(rdram, ctx, runtime, 0x2DDDA0u, {s + 0x2C});
    setReg64(ctx, 4, s64);
    jal(rdram, ctx, runtime, 0x2DD300u);
    setReg64(ctx, 4, s64);
    jal(rdram, ctx, runtime, 0x2DF5D8u);
    const uint32_t flags = g.ld32(s + 0x54);
    if ((flags & 1) != 0)
    {
        const uint32_t pool = g.ld32(g.ld32(s + 0xC) + 0x3C);
        setReg64(ctx, 5, s64);
        jal(rdram, ctx, runtime, 0x2E07A8u, {pool != 0 ? pool : 0x708068u});
        retVoid(ctx);
        return;
    }
    if ((flags & 4) != 0)
    {
        ret(ctx, flags & 4);
        return;
    }
    setReg64(ctx, 4, s64);
    jal(rdram, ctx, runtime, 0x2DC200u);
    retVoid(ctx);
}
