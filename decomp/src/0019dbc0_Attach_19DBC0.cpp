// 0x19DBC0 Attach_19DBC0(obj): when p = obj->+0x18 is set, func_256598 (0x256598)(p, 0x19DB38,
// func_21B3A8 (0x21B3A8)(p)); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19DBC0, Attach_19DBC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t p = g.ld32(static_cast<uint32_t>(obj) + 0x18);
    if (p != 0)
    {
        const uint32_t r = call(rdram, ctx, runtime, 0x21B3A8u, {p});
        call(rdram, ctx, runtime, 0x256598u, {p, 0x19DB38u, r});
    }
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
