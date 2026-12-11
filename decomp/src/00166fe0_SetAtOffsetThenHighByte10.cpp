// 0x166FE0 SetAtOffsetThenHighByte10(obj, ...): SetAtOffset67E6E4 (0x282DB8) with the arguments as they
// came, then SetHighByte62 (0x25EC60)(obj, 0x10); returns obj (the whole register)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x166FE0, SetAtOffsetThenHighByte10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t objWhole = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x282DB8u);
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, 0x10u);
    call(rdram, ctx, runtime, 0x25EC60u);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
