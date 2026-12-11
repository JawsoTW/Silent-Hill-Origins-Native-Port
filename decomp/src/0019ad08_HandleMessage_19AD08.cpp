// 0x19AD08 HandleMessage_19AD08(obj, msg): by the message id msg->+0: obj->+0x7C -> func_19ADA0 (0x19ADA0)(obj,
// id); obj->+0x84 -> +0x8C = 0 and func_19AFA0 (0x19AFA0)(obj, 0, obj->+0x44); obj->+0x94 -> +0xA4 = 1;
// obj->+0x9C -> +0xA4 = 2; the id at the word 0x6F8880 -> func_19AB90 (0x19AB90)(obj, id)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19AD08, HandleMessage_19AD08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t id = g.ld32(arg(ctx, 1));
    setReg(ctx, 5, id);
    if (id == g.ld32(obj + 0x7C))
    {
        call(rdram, ctx, runtime, 0x19ADA0u);
        return retVoid(ctx);
    }
    if (id == g.ld32(obj + 0x84))
    {
        g.st32(obj + 0x8C, 0);
        setReg(ctx, 5, 0);
        setReg(ctx, 6, g.ld32(obj + 0x44));
        call(rdram, ctx, runtime, 0x19AFA0u);
        return retVoid(ctx);
    }
    if (id == g.ld32(obj + 0x94))
    {
        g.st32(obj + 0xA4, 1);
        return ret(ctx, 1);
    }
    if (id == g.ld32(obj + 0x9C))
    {
        g.st32(obj + 0xA4, 2);
        return ret(ctx, 2);
    }
    setReg(ctx, 2, 0x700000u);
    if (id == g.ld32(0x6F8880u))
        call(rdram, ctx, runtime, 0x19AB90u);
    retVoid(ctx);
}
