// 0x317238 index (s, c): newlib's index(), which is strchr (0x3126DC) with the same arguments
#include "decomp_d.h"

PS2X_DECOMP(0x317238, index, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    jal(rdram, ctx, runtime, 0x3126DCu);
    retVoid(ctx);
}
