// 0x150158 Destroy_150158(obj, flags): a deleting destructor: obj->+0x7C, +0x6C and +0x70 =
// 0xDEADFACE (poisoned), then func_2022E0 (0x2022E0)(obj, 1) (frees it) when bit 0 of flags is set; returns
// 0xDEADFACE when not
#include "ps2x_decomp.h"

PS2X_DECOMP(0x150158, Destroy_150158, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, 0xDEADFACEu);
    setReg64(ctx, 5, reg64(ctx, 5) & 1);
    g.st32(obj + 0x7C, 0xDEADFACEu);
    g.st32(obj + 0x6C, 0xDEADFACEu);
    g.st32(obj + 0x70, 0xDEADFACEu);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
