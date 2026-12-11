// 0x2DDD08 RecordInRange2DDD08 (range, rec): 1 when rec fits range: rec->+0xC (16-bit) == range->+4, range->+8 <= rec->+0 <=
// range->+0xC (unsigned), same 16-byte key (0x2DF450(rec->+4, range->+0)) and the same bit 0 in rec->+0x18 and
// range->+0x10; else 0
#include "decomp_d.h"

PS2X_DECOMP(0x2DDD08, RecordInRange2DDD08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t range = arg(ctx, 0), rec = arg(ctx, 1);
    if (g.ld16(rec + 0xC) != g.ld16(range + 4))
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t v = g.ld32(rec);
    if (v < g.ld32(range + 8) || g.ld32(range + 0xC) < v ||
        jal(rdram, ctx, runtime, 0x2DF450u, {g.ld32(rec + 4), g.ld32(range)}) != 0)
    {
        ret(ctx, 0);
        return;
    }
    ret(ctx, ((g.ld8(rec + 0x18) & 1u) ^ (g.ld8(range + 0x10) & 1u)) ^ 1u);
}
