// 0x14B608 HandleMessage_14B608(obj, msg): the base handler func_149780 (0x149780)(obj, msg); then by the id
// *msg, with the name s = obj->+0x54: *0x6BF898 -> func_1FE088 (0x1FE088)(s, 0) when s is set; *0x6BF8A0 ->
// func_1FE118 (0x1FE118)(s) when s is set; *0x6F8880 -> func_14B1E8 (0x14B1E8)(obj); *0x6F8888 -> *0x3384EC = 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14B608, HandleMessage_14B608, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x149780u, {obj, msg});
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 2, 0x6C0000u);
    if (id == g.ld32(0x6BF898u))
    {
        if (g.ld32(obj + 0x54) != 0)
            call(rdram, ctx, runtime, 0x1FE088u, {g.ld32(obj + 0x54), 0});
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, 0x700000u);
    if (id == g.ld32(0x6BF8A0u))
    {
        if (g.ld32(obj + 0x54) != 0)
            call(rdram, ctx, runtime, 0x1FE118u, {g.ld32(obj + 0x54)});
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6F8880u))
    {
        call(rdram, ctx, runtime, 0x14B1E8u, {obj});
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6F8888u))
    {
        setReg(ctx, 2, 0x340000u);
        g.st32(0x3384ECu, 0);
    }
    retVoid(ctx);
}
