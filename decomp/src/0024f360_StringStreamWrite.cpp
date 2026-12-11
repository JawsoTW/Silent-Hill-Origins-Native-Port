// 0x24F360 StringStreamWrite(string, stream) (RenderWare, _rwStringStreamWrite): NULL means the empty string at
// gp-0x7A80. Works out its stored size (0x24F328), writes a string chunk header (0x249BD0: type 2, that size,
// version 0x37002, build 0x65) and then the string itself (0x24D6A8 RwStreamWrite(stream, string, size)). Returns
// the string, or NULL if either write fails.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24F360, StringStreamWrite, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint64_t stream = reg64(ctx, 5);
    const uint64_t string = reg64(ctx, 4) != 0 ? reg64(ctx, 4) : static_cast<uint64_t>(static_cast<int64_t>(
                                                     static_cast<int32_t>(reg(ctx, 28) - 0x7A80u)));
    setReg64(ctx, 4, string);
    call(rdram, ctx, runtime, 0x24F328u);
    const uint64_t size = reg64(ctx, 2);
    setReg64(ctx, 4, stream);
    setReg64(ctx, 6, size);
    setReg(ctx, 5, 2);
    setReg(ctx, 7, 0x37002u);
    setReg(ctx, 8, 0x65u);
    call(rdram, ctx, runtime, 0x249BD0u);
    setReg64(ctx, 5, string);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    setReg64(ctx, 4, stream);
    setReg64(ctx, 6, size);
    call(rdram, ctx, runtime, 0x24D6A8u);
    setReg64(ctx, 2, reg64(ctx, 2) == 0 ? 0 : string);
    ctx->pc = reg(ctx, 31);
}
