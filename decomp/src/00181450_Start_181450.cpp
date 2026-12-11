// 0x181450 Start_181450(obj): func_181A60 (0x181A60)(0x7FFF), then func_2F88B0 (0x2F88B0)(1, 0x80E0, 1, 0x13,
// obj->+0x44, obj->+0x48 rounded toward 0 to a multiple of 1024, obj->+0x44 + obj->+0x58); obj->+0 = 2
#include "ps2x_decomp.h"

PS2X_DECOMP(0x181450, Start_181450, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x181A60u, {0x7FFF});
    const int32_t size = static_cast<int32_t>(g.ld32(obj + 0x48));
    const int32_t rounded = ((size >= 0 ? size : size + 0x3FF) >> 10) << 10;
    setReg(ctx, 8, g.ld32(obj + 0x44));
    setReg(ctx, 9, static_cast<uint32_t>(rounded));
    setReg(ctx, 10, g.ld32(obj + 0x44) + g.ld32(obj + 0x58));
    call(rdram, ctx, runtime, 0x2F88B0u, {1, 0x80E0, 1, 0x13});
    g.st32(obj, 2);
    retVoid(ctx);
}
