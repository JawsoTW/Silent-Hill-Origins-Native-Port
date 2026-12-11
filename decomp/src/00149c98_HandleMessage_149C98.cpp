// 0x149C98 HandleMessage_149C98(obj, msg): the base handler func_149780 (0x149780)(obj, msg); then with the
// name s = obj->+0x54 (when set and not empty): the message at *0x6BF898 -> func_1FE088 (0x1FE088)(s, 0); the one at
// *0x6BF8A0 -> func_1FE118 (0x1FE118)(s)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x149C98, HandleMessage_149C98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x149780u, {obj, msg});
    if (g.ld32(msg) == g.ld32(0x6BF898u))
    {
        const uint32_t s = g.ld32(obj + 0x54);
        if (s != 0 && g.ld8(s) != 0)
            call(rdram, ctx, runtime, 0x1FE088u, {s, 0});
    }
    setReg(ctx, 2, 0x6C0000u);
    if (g.ld32(msg) != g.ld32(0x6BF8A0u))
    {
        retVoid(ctx);
        return;
    }
    const uint32_t s = g.ld32(obj + 0x54);
    if (s == 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(s)))));
    if (g.ld8(s) != 0)
        call(rdram, ctx, runtime, 0x1FE118u, {s});
    retVoid(ctx);
}
