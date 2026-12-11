// 0x1262D8 CallWithPosition_1262D8(obj, x): calls the method at obj->+0x48 +0xE4 on obj + 0x44 (adjusted by the
// half-word at +0xE0) with the position from GetPart40_13C330 (0x13C330)(x ? x - 0x44 : 0)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1262D8, CallWithPosition_1262D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const uint32_t table = g.ld32(obj + 0x48) + 0xE0;
    const uint32_t self = obj + 0x44 + static_cast<int16_t>(g.ld16(table));
    const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {x != 0 ? x - 0x44 : 0u});
    const uint32_t method = g.ld32(table + 4);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {self, pos});
    retVoid(ctx);
}
