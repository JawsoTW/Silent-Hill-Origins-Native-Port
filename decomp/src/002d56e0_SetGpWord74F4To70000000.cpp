// 0x2D56E0 SetGpWord74F4To70000000(): the word at gp-0x74F4 = 0x70000000 (the scratchpad address); returns it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2D56E0, SetGpWord74F4To70000000, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    g.st32(gp - 0x74F4, 0x70000000u);
    ret(ctx, 0x70000000u);
}
