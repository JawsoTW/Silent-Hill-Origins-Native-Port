// 0x24CC58 OpenEngineModule(x, offset): remembers offset at gp - 0x6ED8 and runs 0x24CB60(0x730FC8 + offset, the
// engine word at 0x7310F0); on success counts up 0x6B419C and returns x, else NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x24CC58, OpenEngineModule, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t x = arg(ctx, 0);
    const uint64_t offset = reg64(ctx, 5);
    setReg64(ctx, 3, offset);
    setReg(ctx, 2, rw_engine::kGlobals);
    setReg(ctx, 5, g.ld32(rw_engine::kGlobals + 0x128u));
    setReg(ctx, 4, static_cast<uint32_t>(offset) + rw_engine::kGlobals);
    g.st32(reg(ctx, 28) - 0x6ED8u, static_cast<uint32_t>(offset));
    call(rdram, ctx, runtime, 0x24CB60u);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    const uint32_t count = g.ld32(0x6B419Cu) + 1u;
    g.st32(0x6B419Cu, count);
    setReg(ctx, 3, count);
    setReg(ctx, 1, 0x6B0000u);
    return ret(ctx, x);
}
