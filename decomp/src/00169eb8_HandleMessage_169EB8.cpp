// 0x169EB8 HandleMessage_169EB8(obj, msg): the base class (func_13C2F0 (0x13C2F0)(obj, msg)); then when msg->+0 is
// obj->+0x44 and obj->+0x68 is set, Step_169F60 (0x169F60)(obj); when it is obj->+0x54, func_169F28 (0x169F28)(obj)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x169EB8, HandleMessage_169EB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint64_t id = sext(g.ld32(msg));
    if (id == sext(g.ld32(obj + 0x44)))
    {
        setReg(ctx, 2, g.ld32(obj + 0x68));
        if (g.ld32(obj + 0x68) != 0)
            call(rdram, ctx, runtime, 0x169F60u, {obj});
    }
    else
    {
        setReg(ctx, 2, g.ld32(obj + 0x54));
        if (id == sext(g.ld32(obj + 0x54)))
            call(rdram, ctx, runtime, 0x169F28u, {obj});
    }
    retVoid(ctx);
}
