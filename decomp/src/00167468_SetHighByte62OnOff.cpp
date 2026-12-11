// 0x167468 SetHighByte62OnOff(obj, on): SetHighByte62 (0x25EC60)(obj, on ? 0x10 : 0) (on tested as a whole
// register); returns obj (the whole register)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x167468, SetHighByte62OnOff, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t objWhole = reg64(ctx, 4);
    setReg(ctx, 5, reg64(ctx, 5) != 0 ? 0x10u : 0u);
    call(rdram, ctx, runtime, 0x25EC60u);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
