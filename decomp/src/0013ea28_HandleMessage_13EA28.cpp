// 0x13EA28 HandleMessage_13EA28(obj, msg): func_13BA18 (0x13BA18)(obj, msg), then by the id *msg: the
// message at *0x6BF880 -> func_13E288 (0x13E288)(obj) when obj->+0x1C4 is 0; the one at *0x6BF888 ->
// func_13EBE0 (0x13EBE0)(obj) when obj->+0x1C4 is set
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13EA28, HandleMessage_13EA28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13BA18u, {obj, msg});
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(0x6BF880u))
    {
        setReg(ctx, 2, g.ld32(obj + 0x1C4));
        if (g.ld32(obj + 0x1C4) == 0)
            call(rdram, ctx, runtime, 0x13E288u, {obj});
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, 0x6C0000u);
    if (id != g.ld32(0x6BF888u))
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, g.ld32(obj + 0x1C4));
    if (g.ld32(obj + 0x1C4) != 0)
        call(rdram, ctx, runtime, 0x13EBE0u, {obj});
    retVoid(ctx);
}
