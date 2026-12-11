// 0x2DE080 FindWithCallback2DE3F0 (key): runs 0x2E4018(0, 0, 0x2DE3F0, &search, 1) (t0 = 1) with search = {key, result 0} in the
// 0x20-byte stack frame; returns the result
#include "decomp_d.h"

PS2X_DECOMP(0x2DE080, FindWithCallback2DE3F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    g.st32(frame.at(0), arg(ctx, 0));
    g.st32(frame.at(4), 0);
    setReg(ctx, 8, 1);
    jal(rdram, ctx, runtime, 0x2E4018u, {0u, 0u, 0x2DE3F0u, frame.at(0)});
    ret(ctx, g.ld32(frame.at(4)));
}
