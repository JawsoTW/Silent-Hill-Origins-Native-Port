// 0x21F7F0 CreateState1BC(obj): s = obj's allocator (first function of the table at obj+4) called with (obj, 1,
// 0xF8); obj+0x1BC = s, s {+0 0x21E150, +4 0x21EAC0, +0x34 .. +0x40 and +0x44 .. +0x50 all 0}. Returns -1 (what
// the loop counter ends at).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21F7F0, CreateState1BC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // the new block may sit at any address, special ones included
    const uint32_t obj = arg(ctx, 0);
    const uint32_t table = ld32(rdram, obj + 4u);
    const uint32_t allocFn = ld32(rdram, table);
    setReg(ctx, 3, table);
    setReg(ctx, 2, allocFn);
    const uint32_t state = call(rdram, ctx, runtime, allocFn, {obj, 1u, 0xF8u});
    st32(rdram, obj + 0x1BCu, state);
    g.st32(state, 0x21E150u);
    g.st32(state + 4u, 0x21EAC0u);
    for (uint32_t i = 0; i < 4; ++i)
    {
        g.st32(state + 0x34u + i * 4u + 0x10u, 0);
        g.st32(state + 0x34u + i * 4u, 0);
    }
    setReg(ctx, 3, state + 0x44u);
    setReg(ctx, 4, 0x21EAC0u);
    ret(ctx, 0xFFFFFFFFu);
}
