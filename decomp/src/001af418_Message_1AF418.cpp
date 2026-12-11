// 0x1AF418 Message_1AF418(obj, msg): a message {id, f} with id 0-13, 21-30, 31-40 or the ids 0x1B3888() and 0x1B3898()
// goes to obj's method 0x54 (vtable at +0x258) as (id, f12 = f); others are dropped.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AF418, Message_1AF418, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    if (msg == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 3, id);
    bool pass = id < 14u || id - 0x15u < 10u || id - 0x1Fu < 10u;
    if (!pass)
    {
        setReg(ctx, 2, id - 0x1Fu < 10u ? 1u : 0u);
        const uint32_t id2 = call(rdram, ctx, runtime, 0x1B3888u, {});
        pass = g.ld32(msg) == id2; // read after the call, which may change the message
        setReg(ctx, 3, g.ld32(msg));
        if (!pass)
        {
            const uint32_t id3 = call(rdram, ctx, runtime, 0x1B3898u, {});
            pass = g.ld32(msg) == id3;
            setReg(ctx, 3, g.ld32(msg));
        }
    }
    if (!pass)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t vt = g.ld32(obj + 0x258u);
    const uint32_t fn = g.ld32(vt + 0x54u);
    setReg(ctx, 2, vt);
    setReg(ctx, 3, fn);
    ctx->f[12] = g.ldf(msg + 4u);
    call(rdram, ctx, runtime, fn,
         {obj + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x50u)))), g.ld32(msg)});
    retVoid(ctx);
}
