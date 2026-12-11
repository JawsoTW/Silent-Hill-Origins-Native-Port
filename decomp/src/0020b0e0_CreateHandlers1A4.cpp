// 0x20B0E0 CreateHandlers1A4(obj): h = obj's allocator (first function of the table at obj+4) called with (obj, 1,
// 0x1C); obj+0x1A4 = h, h {+0 0x20AEE8, +4 0x20B140, +8 0}; then 0x20AA10(obj) (tail).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20B0E0, CreateHandlers1A4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // the new block may sit at any address, special ones included
    const uint32_t obj = arg(ctx, 0);
    const uint32_t table = ld32(rdram, obj + 4u);
    const uint32_t allocFn = ld32(rdram, table);
    setReg(ctx, 3, table);
    setReg(ctx, 2, allocFn);
    const uint32_t handlers = call(rdram, ctx, runtime, allocFn, {obj, 1u, 0x1Cu});
    st32(rdram, obj + 0x1A4u, handlers);
    g.st32(handlers, 0x20AEE8u);
    g.st32(handlers + 4u, 0x20B140u);
    g.st32(handlers + 8u, 0);
    setReg(ctx, 3, 0x20AEE8u);
    call(rdram, ctx, runtime, 0x20AA10u, {obj, 0x20B140u});
    retVoid(ctx);
}
