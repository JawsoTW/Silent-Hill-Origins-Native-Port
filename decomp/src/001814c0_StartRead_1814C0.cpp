// 0x1814C0 StartRead_1814C0(obj): SetTwoHandlers_181A60 (0x181A60)(0x7FFF); then func_2F88B0 (0x2F88B0)(1, 0x80E0,
// 1, 0x13, obj->+0x44, obj->+0x48 rounded toward 0 to a multiple of 1024, obj->+0x44 + obj->+0x58); obj->+0x54 = 0,
// obj->+0 = 2 (the state)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1814C0, StartRead_1814C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x181A60u, {0x7FFF});
    const int32_t size = static_cast<int32_t>(g.ld32(obj + 0x48));
    const uint32_t start = g.ld32(obj + 0x44);
    const uint32_t blocks = static_cast<uint32_t>((size / 1024) * 1024);
    const uint32_t end = start + g.ld32(obj + 0x58);
    call(rdram, ctx, runtime, 0x2F88B0u, {1, 0x80E0u, 1, 0x13, start, blocks, end});
    g.st32(obj + 0x54, 0);
    g.st32(obj + 0, 2);
    retVoid(ctx);
}
