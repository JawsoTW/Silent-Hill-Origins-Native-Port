// 0x1B9D48 Start_1B9D48(obj, params): +0x268 = params' sound id (word 0), +0x26C = 0x1902E0(the word at 0x338B2C,
// that id); +0x264 = 0x1B25F0(+0x44's, +0x260's); then two virtuals of that object (vtable at +0x258): slot
// +0xC0/+0xC4 with params' word 4, and slot +0xF8/+0xFC with 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B9D48, Start_1B9D48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), params = arg(ctx, 1);
    const uint32_t sound = g.ld32(params);
    g.st32(obj + 0x268u, sound);
    setReg(ctx, 2, 0x340000u);
    const uint32_t handle = call(rdram, ctx, runtime, 0x1902E0u, {g.ld32(0x338B2Cu), sound});
    const uint32_t state = g.ld32(obj + 0x44u), id = g.ld32(obj + 0x260u);
    g.st32(obj + 0x26Cu, handle);
    const uint32_t part = call(rdram, ctx, runtime, 0x1B25F0u, {state, id});
    g.st32(obj + 0x264u, part);
    {
        const uint32_t vtable = g.ld32(part + 0x258u);
        const uint32_t value = g.ld32(params + 4u);
        const int16_t adjust = static_cast<int16_t>(g.ld16(vtable + 0xC0u));
        const uint32_t method = g.ld32(vtable + 0xC4u);
        setReg(ctx, 3, vtable);
        setReg(ctx, 6, method);
        call(rdram, ctx, runtime, method, {part + static_cast<uint32_t>(adjust), value});
    }
    {
        const uint32_t self = g.ld32(obj + 0x264u);
        const uint32_t vtable = g.ld32(self + 0x258u);
        const int16_t adjust = static_cast<int16_t>(g.ld16(vtable + 0xF8u));
        const uint32_t method = g.ld32(vtable + 0xFCu);
        setReg(ctx, 7, self);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {self + static_cast<uint32_t>(adjust), 0u});
    }
    retVoid(ctx);
}
