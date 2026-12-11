// 0x192138 SetHighByte62To10(obj): SetHighByte62 (0x25EC60)(obj, 0x10); returns obj (the whole register)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x192138, SetHighByte62To10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t objWhole = reg64(ctx, 4);
    setReg(ctx, 5, 0x10u);
    call(rdram, ctx, runtime, 0x25EC60u);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
