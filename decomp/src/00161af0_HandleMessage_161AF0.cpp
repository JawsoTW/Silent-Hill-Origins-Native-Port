// 0x161AF0 HandleMessage_161AF0(obj, msg): when msg->+0 is the word at 0x6F8880 or 0x6F8898,
// func_161B50 (0x161B50)(obj, msg) with the float at msg->+4->+8; when it is the word at 0x6F8918, func_161010
// (0x161010)(obj, msg)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x161AF0, HandleMessage_161AF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t msg = arg(ctx, 1), id = g.ld32(msg);
    setReg(ctx, 6, id);
    if (id == g.ld32(0x6F8880u) || id == g.ld32(0x6F8898u))
    {
        setReg(ctx, 2, g.ld32(msg + 4));
        ctx->f[12] = g.ldf(g.ld32(msg + 4) + 8);
        call(rdram, ctx, runtime, 0x161B50u);
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, 0x700000u);
    if (id == g.ld32(0x6F8918u))
        call(rdram, ctx, runtime, 0x161010u);
    retVoid(ctx);
}
