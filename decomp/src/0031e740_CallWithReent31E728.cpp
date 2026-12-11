// 0x31E740 CallWithReent31E728 (...): newlib wrapper: 0x31E728(_impure_ptr (0x686CCC), the other arguments as they came)
#include "decomp_d.h"

PS2X_DECOMP(0x31E740, CallWithReent31E728, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    jal(rdram, ctx, runtime, 0x31E728u, {g.ld32(0x686CCCu)});
    retVoid(ctx);
}
