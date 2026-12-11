// 0x2F0120 GetEntryAddress (obj): returns 0x2EF4D8(obj->+0x14) (a header size) + 4 + obj->+4 * 32
#include "decomp_d.h"

PS2X_DECOMP(0x2F0120, GetEntryAddress, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t header = jal(rdram, ctx, runtime, 0x2EF4D8u, {g.ld32(obj + 0x14)});
    ret(ctx, header + 4 + (g.ld32(obj + 4) << 5));
}
