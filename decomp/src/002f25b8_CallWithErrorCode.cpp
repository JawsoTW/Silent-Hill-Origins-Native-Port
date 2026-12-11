// 0x2F25B8 CallWithErrorCode (a, b, &error): r = 0x2F2570(a, b, &error); 0 when error is set; when r is -1 sets error = 0x81010059
// and returns -1; else returns r & 0x7FFFFFFF
#include "decomp_d.h"

PS2X_DECOMP(0x2F25B8, CallWithErrorCode, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t error = arg(ctx, 2);
    jal(rdram, ctx, runtime, 0x2F2570u);
    const uint64_t r = reg64(ctx, 2);
    if (g.ld32(error) != 0)
    {
        ret(ctx, 0);
        return;
    }
    if (r == ~0ull)
    {
        g.st32(error, 0x81010059u);
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    setReg64(ctx, 2, r & 0x7FFFFFFFull);
    retVoid(ctx);
}
