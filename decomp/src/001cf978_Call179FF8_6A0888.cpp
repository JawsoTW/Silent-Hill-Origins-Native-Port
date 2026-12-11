// 0x1CF978 Call179FF8_6A0888(obj, b): 0x179FF8(word at 0x33870C, obj (0x6A0888 when 0), b, 0, 0x3399D8, 0x3399F0, 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CF978, Call179FF8_6A0888, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4) != 0 ? reg64(ctx, 4) : 0x6A0888u;
    setReg64(ctx, 6, reg64(ctx, 5));
    setReg64(ctx, 5, obj);
    setReg(ctx, 4, g.ld32(0x33870Cu));
    setReg(ctx, 7, 0);
    setReg(ctx, 8, 0x3399D8u);
    setReg(ctx, 9, 0x3399F0u);
    setReg(ctx, 10, 0);
    call(rdram, ctx, runtime, 0x179FF8u);
    retVoid(ctx);
}
