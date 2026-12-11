// 0x2DAA58 GpWord74AC_2DAA58 (): returns the word at gp-0x74AC
#include "decomp_d.h"

PS2X_DECOMP(0x2DAA58, GpWord74AC_2DAA58, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(reg(ctx, 28) - 0x74ACu));
}
