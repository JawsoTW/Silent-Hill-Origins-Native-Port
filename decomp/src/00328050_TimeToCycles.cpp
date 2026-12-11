// 0x328050 TimeToCycles (sec, usec): the bus clock count for a time: sec * 147456000 + (usec * 147456000) / 1000000 (64-bit; the division is
// 0x1F6C28, __udivdi3)
#include "decomp_d.h"

PS2X_DECOMP(0x328050, TimeToCycles, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint64_t clock = 0x8CA0000u; // 147,456,000 Hz
    const uint64_t whole = static_cast<uint64_t>(arg(ctx, 0)) * clock;
    const uint64_t part = static_cast<uint64_t>(arg(ctx, 1)) * clock;
    setReg64(ctx, 4, part);
    setReg64(ctx, 5, 1000000);
    setReg64(ctx, 6, whole & 0xFFFFFFFFu);
    jal(rdram, ctx, runtime, 0x1F6C28u);
    setReg64(ctx, 2, whole + reg64(ctx, 2));
    retVoid(ctx);
}
