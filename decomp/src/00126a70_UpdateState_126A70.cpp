// 0x126A70 UpdateState_126A70(obj): when the item +0xC00 is set: func_2AD0B8 (0x2AD0B8)(m->+0x24, m, 1) for
// m = item->+0x54 when m->+0x24 is set, then for the model item->+0x54->+0x10->+4 (when set) func_2AE0E0 (0x2AE0E0)
// with 200.0f if method 0x90 of the vtable at +0x48 (the part at obj + 0x44) says so; then the game's switch on the
// state +0xF54 (a jump table at 0x68C4E0): states 0 .. 3 set +0xF58 = state + 1, others leave it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x126A70, UpdateState_126A70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t item = g.ld32(obj + 0xC00);
    if (item != 0)
    {
        const uint32_t m = g.ld32(item + 0x54);
        if (g.ld32(m + 0x24) != 0)
            call(rdram, ctx, runtime, 0x2AD0B8u, {g.ld32(m + 0x24), m, 1});
        const uint32_t model = g.ld32(g.ld32(g.ld32(g.ld32(obj + 0xC00) + 0x54) + 0x10) + 4);
        if (model != 0)
        {
            setReg(ctx, 5, obj + 0x44); // a1: the part, left there by the game
            const uint32_t vtable = g.ld32(obj + 0x48);
            const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x90));
            const uint32_t method = g.ld32(vtable + 0x94);
            setReg(ctx, 3, vtable);
            setReg(ctx, 2, method);
            call(rdram, ctx, runtime, method, {(obj + 0x44) + delta});
            if (reg(ctx, 2) != 0)
            {
                ctx->f[12] = 200.0f;
                call(rdram, ctx, runtime, 0x2AE0E0u, {model});
            }
        }
    }
    const uint32_t state = g.ld32(obj + 0xF54);
    setReg(ctx, 3, state);
    if (state >= 5)
    {
        setReg(ctx, 2, 0x690000u);
        retVoid(ctx);
        return;
    }
    setReg(ctx, 3, state * 4 + 0x68C4E0u);
    if (state == 4)
    {
        setReg(ctx, 2, 0x68C4E0u);
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, state + 1);
    g.st32(obj + 0xF58, state + 1);
    retVoid(ctx);
}
