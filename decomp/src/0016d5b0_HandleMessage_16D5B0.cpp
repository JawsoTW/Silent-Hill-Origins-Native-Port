// 0x16D5B0 HandleMessage_16D5B0(obj, msg): DoNothing_13C2F0 (0x13C2F0)(obj); when msg->+0 is obj->+0x48: two debug
// messages (VarArgsStub1691F0 (0x1691F0)(2, 0x694C50, 0, the id's +0x14 or 0) and (1, 0x694C70, 0, obj->+0x44)), then
// func_10D908 (0x10D908)(the word 0x3382F0, obj->+0x44, 1, 1)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16D5B0, HandleMessage_16D5B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t id = g.ld32(msg);
    const uint32_t mine = g.ld32(obj + 0x48);
    setReg(ctx, 2, mine);
    if (id != mine)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, 0x690000u);
    const uint32_t detail = id != 0 ? g.ld32(id + 0x14) : 0u;
    call(rdram, ctx, runtime, 0x1691F0u, {2, 0x694C50u, 0, detail});
    call(rdram, ctx, runtime, 0x1691F0u, {1, 0x694C70u, 0, g.ld32(obj + 0x44)});
    call(rdram, ctx, runtime, 0x10D908u, {g.ld32(0x3382F0u), g.ld32(obj + 0x44), 1, 1});
    retVoid(ctx);
}
