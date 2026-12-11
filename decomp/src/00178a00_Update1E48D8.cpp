// 0x178A00 Update1E48D8(obj): mode = obj->+0xDC (signed); on = 1 for mode 1, (obj->+0xC0 == 2) for mode 0,
// else 0; r = Global338980_17F618 (0x17F618)(obj, obj->+0xC0 == 2, mode); returns 0x1E48D8(r != 0 (all 64 bits) ?
// on : 0)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x178A00, Update1E48D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t is2 = g.ld32(obj + 0xC0) == 2 ? 1u : 0u;
    const uint32_t mode = g.ld32(obj + 0xDC);
    const int32_t m = static_cast<int32_t>(mode);
    const uint32_t on = m == 1 ? 1u : (m == 0 ? is2 : 0u);
    setReg(ctx, 5, is2);
    setReg(ctx, 6, mode);
    call(rdram, ctx, runtime, 0x17F618u); // obj (a0) as it came
    call(rdram, ctx, runtime, 0x1E48D8u, {reg64(ctx, 2) != 0 ? on : 0u});
    retVoid(ctx);
}
