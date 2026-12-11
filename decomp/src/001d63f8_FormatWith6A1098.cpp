// 0x1D63F8 FormatWith6A1098(x, buf): 0x313F10(buf, 0x6A1098 (a format string), x, x) (sprintf-like); returns buf
// (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D63F8, FormatWith6A1098, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t x = reg64(ctx, 5), buf = reg64(ctx, 6);
    setReg64(ctx, 6, x);
    setReg64(ctx, 4, buf);
    setReg(ctx, 5, 0x6A1098u);
    setReg64(ctx, 7, x);
    call(rdram, ctx, runtime, 0x313F10u);
    setReg64(ctx, 2, buf);
    retVoid(ctx);
}
