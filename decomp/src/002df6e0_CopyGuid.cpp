// 0x2DF6E0 CopyGuid (src, dst, swap): copies a 16-byte id; with swap the first three fields (4, 2, 2 bytes) are written
// through 0x2E1070 (a cursor on its 0x60-byte frame, it swaps their bytes) and the last 8 bytes copied after them,
// then the 16 bytes go to dst. Returns src
#include "decomp_d.h"

PS2X_DECOMP(0x2DF6E0, CopyGuid, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = arg(ctx, 0), dst = arg(ctx, 1);
    if (arg(ctx, 2) == 0 && reg64(ctx, 6) == 0)
    {
        const uint64_t lo = g.ldu64(src), hi = g.ldu64(src + 8);
        g.stu64(dst, lo);
        g.stu64(dst + 8, hi);
        ret(ctx, src);
        return;
    }
    const Frame frame(ctx, 0x60);
    const uint32_t sp = frame.at(0), cur = sp + 0x10;
    g.st32(cur, sp);
    jal(rdram, ctx, runtime, 0x2E1070u, {cur, src, 4u});
    jal(rdram, ctx, runtime, 0x2E1070u, {cur, src + 4, 2u});
    jal(rdram, ctx, runtime, 0x2E1070u, {cur, src + 6, 2u});
    g.stu64(g.ld32(cur), g.ldu64(src + 8));
    const uint64_t lo = g.ldu64(sp), hi = g.ldu64(sp + 8);
    g.stu64(dst, lo);
    g.stu64(dst + 8, hi);
    ret(ctx, src);
}
