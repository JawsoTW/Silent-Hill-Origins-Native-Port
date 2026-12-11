// 0x210640 SetMode2EAndCallSlot0(obj): with h = word obj+0: h+0x14 = 0x2E, then h's first virtual function (word at
// (word obj+0)+0) is called with (obj, obj, 0x2E).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x210640, SetMode2EAndCallSlot0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    st32(rdram, ld32(rdram, obj) + 0x14u, 0x2Eu);
    const uint32_t vtable = ld32(rdram, obj); // read again after the store
    const uint32_t fn = ld32(rdram, vtable);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, fn);
    call(rdram, ctx, runtime, fn, {obj, obj, 0x2Eu});
    retVoid(ctx);
}
