// 0x321AE8 WritebackDCacheLines (start, end): every D-cache line (64 lines x 2 ways): its tag (cache 0x10 DXLTG, then TagLo & ~0xFFF plus
// the line offset) inside [start, end] gets write back and invalidate (cache 0x14, DHWBIN); returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x321AE8, WritebackDCacheLines, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    // PS2RECOMP-QUIRK: PS2Recomp ignores the cache instructions (no data-cache model), so this only reads TagLo as the
    // game does and changes nothing; on the PS2 it writes back / invalidates the D-cache lines of the range.
    const uint32_t start = arg(ctx, 0), end = arg(ctx, 1);
    uint32_t below = 0, above = 0;
    for (uint32_t line = 0; line < 0x1000; line += 0x40)
        for (uint32_t way = 0; way < 2; ++way)
        {
            const uint32_t tag = (ctx->cop0_taglo & 0xFFFFF000u) + line; // cache 0x10 (line + way): TagLo
            above = end < tag;
            below = tag < start;
            // when !below && !above: the cache operation on (line + way)
        }
    setReg(ctx, 4, start);
    setReg(ctx, 6, 0x1000);
    setReg(ctx, 7, 0xFFFFF000u);
    setReg(ctx, 3, above);
    (void)below;
    ret(ctx, 0);
}
