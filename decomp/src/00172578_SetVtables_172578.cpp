// 0x172578 SetVtables_172578(obj, ...): part of a destructor: vtables +0x3C = 0x695860 and +0x34 = 0x695880,
// then hands over to func_13C210 (0x13C210) with the same arguments
#include "ps2x_decomp.h"

PS2X_DECOMP(0x172578, SetVtables_172578, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x3C, 0x695860u);
    g.st32(obj + 0x34, 0x695880u);
    setReg(ctx, 2, 0x695860u);
    setReg(ctx, 3, 0x695880u);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
