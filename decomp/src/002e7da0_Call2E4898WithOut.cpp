// 0x2E7DA0 Call2E4898WithOut (a, b, c, d): calls 0x2E4898(a, b, d, c, &out) (t0 = &out in a 0x20-byte stack frame); returns out
#include "decomp_d.h"

PS2X_DECOMP(0x2E7DA0, Call2E4898WithOut, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    setReg(ctx, 8, frame.at(0));
    jal(rdram, ctx, runtime, 0x2E4898u, {arg(ctx, 0), arg(ctx, 1), arg(ctx, 3), arg(ctx, 2)});
    ret(ctx, g.ld32(frame.at(0)));
}
