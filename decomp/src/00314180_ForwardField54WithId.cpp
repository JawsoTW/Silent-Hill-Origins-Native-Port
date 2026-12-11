// 0x314180 ForwardField54WithId (obj): returns 0x31F560(obj->+0x54, the signed halfword obj->+0xE)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x314180, ForwardField54WithId, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const int16_t id = static_cast<int16_t>(g.ld16(obj + 0xE));
    (static_cast<void>(jal(rdram, ctx, runtime, 0x31F560u, {g.ld32(obj + 0x54), static_cast<uint32_t>(static_cast<int32_t>(id))})), retVoid(ctx));
}
