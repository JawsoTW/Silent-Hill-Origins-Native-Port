// 0x208318 Restart1B4(obj): with s = word obj+0x1B4: s {+0x18 1, +0 0x2081E0, +0x10 0, +0x14 0}; then obj's
// virtual function at vtable+0x10 (vtable = word obj+0) with (obj, 1), the first function of the table at obj+0x1B8
// with (obj, table), and obj+0xA0 = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x208318, Restart1B4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    const uint32_t state = ld32(rdram, obj + 0x1B4u);
    st32(rdram, state + 0x18u, 1);
    st32(rdram, state, 0x2081E0u);
    st32(rdram, state + 0x10u, 0);
    st32(rdram, state + 0x14u, 0);
    const uint32_t vtable = ld32(rdram, obj);
    const uint32_t fn = ld32(rdram, vtable + 0x10u);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, fn);
    call(rdram, ctx, runtime, fn, {obj, 1u});
    const uint32_t table = ld32(rdram, obj + 0x1B8u);
    const uint32_t first = ld32(rdram, table);
    setReg(ctx, 2, first);
    call(rdram, ctx, runtime, first, {obj, table});
    st32(rdram, obj + 0xA0u, 0);
    retVoid(ctx);
}
