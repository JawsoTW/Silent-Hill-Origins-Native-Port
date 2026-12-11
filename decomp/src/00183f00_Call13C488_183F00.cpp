// 0x183F00 Call13C488_183F00(obj): 0x13C488(a0 as it came, obj->+0xAC, a2 as it came, a3 as it came); returns what
// that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x183F00, Call13C488_183F00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 5, g.ld32(obj + 0xAC));
    call(rdram, ctx, runtime, 0x13C488u);
    retVoid(ctx);
}
