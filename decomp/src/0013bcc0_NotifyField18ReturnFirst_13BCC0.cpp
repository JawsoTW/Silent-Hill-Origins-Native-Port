// 0x13BCC0 NotifyField18ReturnFirst_13BCC0(obj, value): func_256598 (0x256598)(obj->+0x18, 0x13BC18, value)
// when obj->+0x18 is set; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13BCC0, NotifyField18ReturnFirst_13BCC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t target = g.ld32(static_cast<uint32_t>(obj) + 0x18);
    setReg(ctx, 4, target);
    setReg64(ctx, 6, reg64(ctx, 5));
    if (target != 0)
    {
        setReg(ctx, 5, 0x13BC18u);
        call(rdram, ctx, runtime, 0x256598u);
    }
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
