// 0x1A94E0 HashLookup_1A94E0(table, key): 0x1A9590(table + 4 * 0x1A9570(table, key), key).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A94E0, HashLookup_1A94E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t table = reg64(ctx, 4), key = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x1A9570u);
    const uint32_t slot = static_cast<uint32_t>(table) + (reg(ctx, 2) << 2);
    setReg64(ctx, 5, key);
    call(rdram, ctx, runtime, 0x1A9590u, {slot});
    retVoid(ctx);
}
