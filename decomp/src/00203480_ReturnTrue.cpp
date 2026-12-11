// 0x203480 ReturnTrue(): returns 1 (a stub kept by the compiler; 6 call sites).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x203480, ReturnTrue, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
