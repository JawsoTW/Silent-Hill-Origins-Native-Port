// 0x2DD1B0 CheckAt0C (obj): obj, or 0 when 0x2E0D88(obj + 0xC) returns -1 (all 64 bits set)
#include "decomp_d.h"

PS2X_DECOMP(0x2DD1B0, CheckAt0C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2E0D88u, {obj + 0xC});
    ret(ctx, ~reg64(ctx, 2) == 0 ? 0u : obj);
}
