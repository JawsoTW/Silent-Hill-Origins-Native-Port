// 0x2E88C0 Return0_2E88C0(): returns 0 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2E88C0, Return0_2E88C0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
