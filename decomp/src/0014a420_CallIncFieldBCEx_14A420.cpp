// 0x14A420 CallIncFieldBCEx_14A420(obj): res = IncFieldBC (0x178E40)(obj->+0xC, obj), then obj->+0x74 = res; returns
// what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14A420, CallIncFieldBCEx_14A420, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t objWhole = reg64(ctx, 4); // a0, all 64 bits
    setReg64(ctx, 5, objWhole);
    const uint32_t res = call(rdram, ctx, runtime, 0x178E40u, {g.ld32(obj + 0xC)});
    g.st32(obj + 0x74, res);
    retVoid(ctx);
}
