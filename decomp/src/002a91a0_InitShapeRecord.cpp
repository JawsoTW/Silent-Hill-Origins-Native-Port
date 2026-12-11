// 0x2A91A0 InitShapeRecord (-, -, centre, rec): rec+0 = the 12 bytes at centre (first 8 possibly unaligned); rec+0xC..+0x18 = 0.0,
// rec+0x50 = rec+0x10, the u16 at rec+0x54 = 1. Returns rec (f0 = 0.0)
#include "decomp_d.h"

PS2X_DECOMP(0x2A91A0, InitShapeRecord, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t centre = arg(ctx, 2), rec = arg(ctx, 3);
    const uint64_t xy = g.ldu64(centre);
    const uint32_t z = g.ld32(centre + 8);
    g.stu64(rec, xy);
    g.st32(rec + 8, z);
    g.stf(rec + 0x14, 0.0f);
    g.stf(rec + 0x18, 0.0f);
    g.st16(rec + 0x54, 1);
    g.stf(rec + 0xC, 0.0f);
    g.st32(rec + 0x50, rec + 0x10);
    g.stf(rec + 0x10, 0.0f);
    ctx->f[0] = 0.0f;
    ret(ctx, rec);
}
