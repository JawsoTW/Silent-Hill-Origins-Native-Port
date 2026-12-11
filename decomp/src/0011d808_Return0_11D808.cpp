// 0x11D808 Return0_11D808(): returns 0 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11D808, Return0_11D808, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
