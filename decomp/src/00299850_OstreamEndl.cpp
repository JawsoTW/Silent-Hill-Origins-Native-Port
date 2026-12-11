// 0x299850 OstreamEndl(os) (C++ library, std::endl): puts '\n' into os's streambuf (0x29EF40(10, os->ios->sb)), then
// flushes os (0x2996D8). Returns what the flush returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x299850, OstreamEndl, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t os = arg(ctx, 0);
    const uint32_t ios = g.ld32(os);
    setReg(ctx, 2, ios);
    call(rdram, ctx, runtime, 0x29EF40u, {10, g.ld32(ios)});
    call(rdram, ctx, runtime, 0x2996D8u, {os});
    ctx->pc = reg(ctx, 31);
}
