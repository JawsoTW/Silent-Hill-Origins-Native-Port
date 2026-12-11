// 0x2FDDC8 ReportFormatted (obj, fmt, args): formats into a 0x100-byte buffer on the stack (0x323AA8(buf, 0x100, fmt, args), a vsnprintf),
// then returns 0x2FDD70(obj, buf)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x2FDDC8, ReportFormatted, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Frame frame(ctx, 0x120);
    const uint32_t obj = arg(ctx, 0), fmt = arg(ctx, 1), args = arg(ctx, 2);
    const uint32_t buf = frame.at(0);
    jal(rdram, ctx, runtime, 0x323AA8u, {buf, 0x100u, fmt, args});
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2FDD70u, {obj, buf})), retVoid(ctx));
}
