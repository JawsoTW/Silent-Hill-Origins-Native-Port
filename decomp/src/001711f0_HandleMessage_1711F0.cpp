// 0x1711F0 HandleMessage_1711F0(obj, msg): when msg->+0 is the word at 0x6BF740, obj->+0xD0 is set and p = msg->+4
// has +0x1C == 2, copies p's position (+4..+0xC) to obj + 0x158; always ends with func_170540 (0x170540)(obj, msg,
// ...)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1711F0, HandleMessage_1711F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 3, g.ld32(0x6BF740u));
    setReg(ctx, 2, id);
    if (id == g.ld32(0x6BF740u))
    {
        setReg(ctx, 2, g.ld32(obj + 0xD0));
        if (g.ld32(obj + 0xD0) != 0)
        {
            const uint32_t p = g.ld32(msg + 4);
            setReg(ctx, 6, p);
            setReg(ctx, 2, 2);
            if (p != 0 && g.ld32(p + 0x1C) == 2)
            {
                ctx->f[0] = g.ldf(p + 4);
                g.st32(obj + 0x158, g.ld32(p + 4));
                ctx->f[1] = g.ldf(p + 8);
                g.st32(obj + 0x15C, g.ld32(p + 8));
                ctx->f[0] = g.ldf(p + 0xC);
                g.st32(obj + 0x160, g.ld32(p + 0xC));
            }
        }
    }
    call(rdram, ctx, runtime, 0x170540u);
    retVoid(ctx);
}
