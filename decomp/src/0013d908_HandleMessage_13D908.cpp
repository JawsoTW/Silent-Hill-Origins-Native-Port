// 0x13D908 HandleMessage_13D908(obj, msg): func_107B18 (0x107B18)(obj + 0x4C, msg); then when msg->+0 is the word at
// 0x6F8880, obj->+0xD8 is set and msg->+4->+0x18 is set, func_107F58 (0x107F58)(obj->+0xD8, ...)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13D908, HandleMessage_13D908, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x107B18u, {obj + 0x4C});
    setReg(ctx, 2, 0x700000u);
    if (g.ld32(msg) == g.ld32(0x6F8880u))
    {
        const uint32_t target = g.ld32(obj + 0xD8);
        setReg(ctx, 4, g.ld32(msg + 4));
        if (target != 0)
        {
            setReg(ctx, 2, g.ld32(g.ld32(msg + 4) + 0x18));
            if (g.ld32(g.ld32(msg + 4) + 0x18) != 0)
            {
                setReg(ctx, 4, target);
                call(rdram, ctx, runtime, 0x107F58u);
            }
        }
    }
    retVoid(ctx);
}
