// 0x2A3648 ForwardField38To321968 (obj, b, c): returns 0x321968(obj->+0x38, b, c sign-extended to 64 bits)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x2A3648, ForwardField38To321968, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg64(ctx, 6, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(arg(ctx, 2)))));
    (static_cast<void>(jal(rdram, ctx, runtime, 0x321968u, {g.ld32(obj + 0x38)})), retVoid(ctx));
}
