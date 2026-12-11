// 0x119480 HandleMessage_119480(obj, msg): the base class (func_111A68 (0x111A68)(obj, msg)); then when msg->+0 is
// obj->+0x60, calls obj's virtual method at vtable (+0x34) +0x58
#include "ps2x_decomp.h"

PS2X_DECOMP(0x119480, HandleMessage_119480, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x111A68u);
    const uint32_t id = g.ld32(obj + 0x60);
    setReg(ctx, 2, id);
    if (g.ld32(msg) == id)
    {
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x58));
        const uint32_t method = g.ld32(vtable + 0x5C);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {obj + delta});
    }
    retVoid(ctx);
}
