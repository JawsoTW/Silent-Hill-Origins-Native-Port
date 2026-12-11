// 0x315008 CallWithReent315030 (x): newlib wrapper: 0x315030(_impure_ptr (0x686CCC), x, a 16-byte buffer on the stack)
// (the buffer is the bottom of its 0x20-byte frame, as in the game)
#include "decomp_d.h"

PS2X_DECOMP(0x315008, CallWithReent315030, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t x = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    jal(rdram, ctx, runtime, 0x315030u, {g.ld32(0x686CCCu), x, frame.at(0)});
    retVoid(ctx);
}
