// 0x199D88 HandleMessage_199D88(obj, msg): by the id msg->+0: the ids in the words 0x6F8880 or 0x6F8898 ->
// func_199AB8 (0x199AB8)(obj, msg, id); 0x6F8910 -> CopyPoseToGlobal6F8A60 (0x199E08)(obj, msg, id); obj->+0x60 ->
// obj->+0x70 = 1; obj->+0x68 -> obj->+0x70 = 2
#include "ps2x_decomp.h"

PS2X_DECOMP(0x199D88, HandleMessage_199D88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 6, id);
    if (id == g.ld32(0x6F8880u) || id == g.ld32(0x6F8898u))
    {
        call(rdram, ctx, runtime, 0x199AB8u); // a0 a1 as they came
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6F8910u))
    {
        call(rdram, ctx, runtime, 0x199E08u);
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, g.ld32(obj + 0x60));
    if (id == g.ld32(obj + 0x60))
    {
        setReg(ctx, 2, 1);
        g.st32(obj + 0x70, 1);
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, g.ld32(obj + 0x68));
    if (id == g.ld32(obj + 0x68))
    {
        setReg(ctx, 2, 2);
        g.st32(obj + 0x70, 2);
    }
    retVoid(ctx);
}
