// 0x183530 HandleMessage_183530(obj, msg): when msg->+0 is obj->+0x44, obj->+0x54 = 1; when it is obj->+0x4C,
// +0x54 = 0; when it is the word at 0x6F8918 and +0x54 is set and msg->+4 is set, func_183090 (0x183090)(obj, its
// +0xC)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x183530, HandleMessage_183530, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 6, id);
    if (id == g.ld32(obj + 0x44))
    {
        g.st32(obj + 0x54, 1);
        ret(ctx, 1);
        return;
    }
    setReg(ctx, 2, 0x700000u);
    if (id == g.ld32(obj + 0x4C))
    {
        g.st32(obj + 0x54, 0);
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6F8918u))
    {
        setReg(ctx, 2, g.ld32(obj + 0x54));
        if (g.ld32(obj + 0x54) != 0 && g.ld32(msg + 4) != 0)
            call(rdram, ctx, runtime, 0x183090u, {obj, g.ld32(g.ld32(msg + 4) + 0xC)});
    }
    retVoid(ctx);
}
