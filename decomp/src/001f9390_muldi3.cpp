// 0x1F9390 __muldi3(a, b): a * b for 64-bit integers (gcc's helper; the low 64 bits, so signed and unsigned agree).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F9390, muldi3, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4) * reg64(ctx, 5));
    retVoid(ctx);
}
