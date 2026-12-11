// 0x1BDE00 Stop_1BDE00(obj): clears the state's +0x2C (state at +0x44); 0x1AF120(obj); the object at +0x27C (if
// any) gets its virtual at slot +0xD0/+0xD4 with 0x69D778; the objects at +0x290 and +0x294 get slot +0xF8/+0xFC
// with 1.
#include "ps2x_decomp.h"

static void callSlot(const ps2x_decomp::Guest &g, uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime,
                     uint32_t object, uint32_t slot, uint32_t value, int fnReg, int vtReg)
{
    using namespace ps2x_decomp;
    const uint32_t vtable = g.ld32(object + 0x258u);
    const int16_t adjust = static_cast<int16_t>(g.ld16(vtable + slot));
    const uint32_t method = g.ld32(vtable + slot + 4u);
    setReg(ctx, 6, object);
    setReg(ctx, vtReg, vtable);
    setReg(ctx, fnReg, method);
    call(rdram, ctx, runtime, method, {object + static_cast<uint32_t>(adjust), value});
}

PS2X_DECOMP(0x1BDE00, Stop_1BDE00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t state = g.ld32(obj + 0x44u);
    setReg(ctx, 2, state);
    g.st32(state + 0x2Cu, 0);
    call(rdram, ctx, runtime, 0x1AF120u, {});
    const uint32_t first = g.ld32(obj + 0x27Cu);
    setReg(ctx, 6, first);
    setReg(ctx, 5, 0x6A0000u);
    if (first != 0)
        callSlot(g, rdram, ctx, runtime, first, 0xD0u, 0x69D778u, 2, 3);
    callSlot(g, rdram, ctx, runtime, g.ld32(obj + 0x290u), 0xF8u, 1u, 3, 2);
    callSlot(g, rdram, ctx, runtime, g.ld32(obj + 0x294u), 0xF8u, 1u, 3, 2);
    retVoid(ctx);
}
