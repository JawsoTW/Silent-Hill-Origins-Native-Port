// 0x113D00 Select_113D00(obj, item, x): method 0x60 of the current entry obj->+0xD8[obj->+8] (vtable at
// +0x34), then func_112310 (0x112310)(obj, obj->+8, i, x) for each index i of the obj->+0xC entries at obj + 0xD8
// that
// is item
#include "ps2x_decomp.h"

PS2X_DECOMP(0x113D00, Select_113D00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1), x = arg(ctx, 2);
    const uint32_t cur = g.ld32(obj + 0xD8 + g.ld32(obj + 8) * 4);
    const uint32_t vt = g.ld32(cur + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vt + 0x60));
    const uint32_t method = g.ld32(vt + 0x64);
    setReg(ctx, 2, obj + 0xD8 + g.ld32(obj + 8) * 4);
    setReg(ctx, 3, vt);
    call(rdram, ctx, runtime, method, {cur + delta, method, cur});
    setReg(ctx, 2, g.ld32(obj + 0xC));
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0xC)); ++i)
    {
        if (g.ld32(obj + 0xD8 + static_cast<uint32_t>(i) * 4) == item)
            call(rdram, ctx, runtime, 0x112310u, {obj, g.ld32(obj + 8), static_cast<uint32_t>(i), x});
        setReg(ctx, 2, 0);
    }
    retVoid(ctx);
}
