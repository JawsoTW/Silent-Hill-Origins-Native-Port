// 0x208168 CreateState1B4(obj): s = obj's allocator (first function of the table at obj+4) called with (obj, 0,
// 0x1C); obj+0x1B4 = s, s {+0 0x2081E0, +4 0x208318, +8 0x207F80, +0xC 0x208300, +0x10 0, +0x14 0, +0x18 1}.
// Returns s.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x208168, CreateState1B4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t obj = arg(ctx, 0);
    const uint32_t table = g.ld32(obj + 4u);
    const uint32_t allocFn = g.ld32(table);
    setReg(ctx, 3, table);
    setReg(ctx, 2, allocFn);
    const uint32_t state = call(rdram, ctx, runtime, allocFn, {obj, 0u, 0x1Cu});
    g.st32(obj + 0x1B4u, state);
    g.st32(state + 0x0u, 0x2081E0u);
    g.st32(state + 0x18u, 1);
    g.st32(state + 0x4u, 0x208318u);
    g.st32(state + 0x8u, 0x207F80u);
    g.st32(state + 0xCu, 0x208300u);
    g.st32(state + 0x10u, 0);
    g.st32(state + 0x14u, 0);
    setReg(ctx, 3, 1);
    setReg(ctx, 4, 0x2081E0u);
    setReg(ctx, 5, 0x208318u);
    setReg(ctx, 6, 0x207F80u);
    setReg(ctx, 7, 0x208300u);
    ret(ctx, state);
}
