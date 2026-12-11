// 0x2F6C38 ReadCachedSector (i, out, sector): sector + the channel's first sector (+0x34 of the 0x686340 table) is copied (0x400 bytes, 32 at a time)
// from channel i's cache (0x2010 bytes each at 0x71CC80: first sector +0, count +0xC, data +0x10) when it is in there
// (returns 1), else read (0x2F67B0(i, out, sector, 1), whose result is returned)
#include "decomp_d.h"

PS2X_DECOMP(0x2F6C38, ReadCachedSector, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x10);
    const uint32_t i = arg(ctx, 0), out = arg(ctx, 1);
    const uint32_t cache = i * 0x2010u + 0x71CC80u;
    const uint32_t sector = arg(ctx, 2) + g.ld32(i * 0x184u + 0x686340u + 0x34);
    const uint32_t first = g.ld32(cache);
    if (static_cast<int32_t>(sector) < static_cast<int32_t>(first) ||
        !(static_cast<int32_t>(sector) < static_cast<int32_t>(first + g.ld32(cache + 0xC))))
    {
        jal(rdram, ctx, runtime, 0x2F67B0u, {i, out, sector, 1u});
        retVoid(ctx);
        return;
    }
    const uint32_t from = cache + 0x10 + ((sector - first) << 10);
    for (uint32_t k = 0; k < 0x400; k += 0x20)
    {
        const uint64_t d0 = g.ldu64(from + k), d1 = g.ldu64(from + k + 8), d2 = g.ldu64(from + k + 0x10),
                       d3 = g.ldu64(from + k + 0x18);
        g.stu64(out + k, d0);
        g.stu64(out + k + 8, d1);
        g.stu64(out + k + 0x10, d2);
        g.stu64(out + k + 0x18, d3);
    }
    ret(ctx, 1);
}
