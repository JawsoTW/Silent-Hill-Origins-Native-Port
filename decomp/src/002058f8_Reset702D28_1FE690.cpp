// 0x2058F8 Reset702D28_1FE690(): clears the words at 0x702D2C and 0x702D28, then 0x1FE690(0x702D10, 0x6A3E98, 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2058F8, Reset702D28_1FE690, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x702D2Cu, 0);
    g.st32(0x702D28u, 0);
    call(rdram, ctx, runtime, 0x1FE690u, {0x702D10u, 0x6A3E98u, 0u});
    retVoid(ctx);
}
