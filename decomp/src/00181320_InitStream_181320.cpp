// 0x181320 InitStream_181320(obj, a, b, c, d, buffer, e, size): fills obj (+0x30 = a, +0x3C = b, +0x44 = c, +0x48 =
// +0x50 = d, +0x60 = e, +0x64 = size, the counters +0, +0x2C .. +0x5C cleared), clears the buffer (memset
// (0x3124F4)(buffer, 0, size)), sends it (SifDmaSendAndWait_181978 (0x181978)(obj->+0x60, buffer, size)) and
// SetChannels_1819F8 (0x1819F8)(0x3FFF); returns 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x181320, InitStream_181320, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t buffer = reg64(ctx, 9), size = reg64(ctx, 11);
    g.st32(obj + 0x30, arg(ctx, 1));
    g.st32(obj + 0x3C, arg(ctx, 2));
    g.st32(obj + 0x64, static_cast<uint32_t>(size));
    for (const uint32_t off : {0x00u, 0x2Cu, 0x34u, 0x38u, 0x40u, 0x5Cu, 0x4Cu, 0x58u, 0x54u})
        g.st32(obj + off, 0);
    g.st32(obj + 0x44, arg(ctx, 3));
    g.st32(obj + 0x60, arg(ctx, 6));
    g.st32(obj + 0x50, arg(ctx, 4));
    g.st32(obj + 0x48, arg(ctx, 4));
    setReg64(ctx, 4, buffer);
    setReg(ctx, 5, 0);
    setReg64(ctx, 6, size);
    call(rdram, ctx, runtime, 0x3124F4u);
    setReg(ctx, 4, g.ld32(obj + 0x60));
    setReg64(ctx, 5, buffer);
    setReg64(ctx, 6, size);
    call(rdram, ctx, runtime, 0x181978u);
    call(rdram, ctx, runtime, 0x1819F8u, {0x3FFF});
    ret(ctx, 1);
}
