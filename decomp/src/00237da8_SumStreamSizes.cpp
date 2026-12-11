// 0x237DA8 SumStreamSizes(size, obj): *size = 0x14 + (12 + 0x24F328(obj + 0x10)) + (12 + 0x24F328(obj + 0x30)) +
// (12 + 0x237800(*obj)), adding each part as it goes. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x237DA8, SumStreamSizes, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint32_t size = arg(ctx, 0), obj = arg(ctx, 1);
    g.st32(size, 0x14);
    setReg(ctx, 2, 0x14);
    uint32_t part = call(rdram, ctx, runtime, 0x24F328u, {obj + 0x10});
    g.st32(size, g.ld32(size) + 0xC + part);
    part = call(rdram, ctx, runtime, 0x24F328u, {obj + 0x30});
    g.st32(size, g.ld32(size) + 0xC + part);
    part = call(rdram, ctx, runtime, 0x237800u, {g.ld32(obj)});
    g.st32(size, g.ld32(size) + 0xC + part);
    ret(ctx, 1);
}
