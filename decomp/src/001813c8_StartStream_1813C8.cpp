// 0x1813C8 StartStream_1813C8(obj): state obj->+0 = 3; SetTwoHandlers_181A60 (0x181A60)(0); obj->+0x58 = (func_2F88B0
// (0x2F88B0)(1, 0x80E0, 1, 2, 0, 0) & 0xFFFFFF) - obj->+0x44; then func_2F88B0(1, 0x80D0, 1, 0, obj->+0x60, 0x4000,
// obj->+0x64)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1813C8, StartStream_1813C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0, 3);
    call(rdram, ctx, runtime, 0x181A60u, {0});
    const uint32_t position = call(rdram, ctx, runtime, 0x2F88B0u, {1, 0x80E0u, 1, 2, 0, 0});
    const uint32_t start = g.ld32(obj + 0x44);
    const uint32_t end = g.ld32(obj + 0x64), from = g.ld32(obj + 0x60);
    setReg(ctx, 3, 0xFFFFFFu);
    g.st32(obj + 0x58, (position & 0xFFFFFFu) - start);
    call(rdram, ctx, runtime, 0x2F88B0u, {1, 0x80D0u, 1, 0, from, 0x4000, end});
    retVoid(ctx);
}
