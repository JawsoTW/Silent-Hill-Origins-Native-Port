// 0x329F08 Jump1FA6E0With689134 (): tail jump to 0x1FA6E0 with a0 = 0x689134 and a1 = 0x730FB0
#include "decomp_d.h"

PS2X_DECOMP(0x329F08, Jump1FA6E0With689134, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    setReg(ctx, 4, 0x689134u);
    setReg(ctx, 5, 0x730FB0u);
    tailJump(ctx, 0x1FA6E0u);
}
