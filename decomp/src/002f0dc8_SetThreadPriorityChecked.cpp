// 0x2F0DC8 SetThreadPriorityChecked (n): returns 0x81010016 (an error code) for n <= 0; else 0x3211B0(the word at 0x70F620, n) and 0
#include "decomp_d.h"

PS2X_DECOMP(0x2F0DC8, SetThreadPriorityChecked, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const int32_t n = static_cast<int32_t>(arg(ctx, 0));
    if (n <= 0)
    {
        ret(ctx, 0x81010016u);
        return;
    }
    jal(rdram, ctx, runtime, 0x3211B0u, {g.ld32(0x70F620u), static_cast<uint32_t>(n)});
    ret(ctx, 0);
}
