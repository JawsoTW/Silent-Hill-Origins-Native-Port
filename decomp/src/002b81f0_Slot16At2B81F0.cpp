// 0x2B81F0 Slot16At2B81F0 (base, i): ((base + i * 2) << 3) + 0x10
#include "decomp_d.h"

PS2X_DECOMP(0x2B81F0, Slot16At2B81F0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, ((arg(ctx, 0) + (arg(ctx, 1) << 1)) << 3) + 0x10);
}
