// 0x2DC7F8 Call2DC158IfDefault (obj, ...): calls 0x2DC158 with the same arguments when obj->+4 is 0x2DC770 (the default handler) and
// returns its v0; otherwise returns 0x2DC770
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x2DC7F8, Call2DC158IfDefault, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kDefault = 0x2DC770u;
    if (g.ld32(arg(ctx, 0) + 4) != kDefault)
    {
        ret(ctx, kDefault);
        return;
    }
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2DC158u)), retVoid(ctx));
}
