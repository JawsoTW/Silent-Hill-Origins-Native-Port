// 0x1ACAD0 CopyVector_1ACAD0(unused, dst, src): copies the 12-byte vector src to dst (through a stack temporary).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1ACAD0, CopyVector_1ACAD0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x10);
    const uint32_t dst = arg(ctx, 1), src = arg(ctx, 2);
    const uint64_t xy = g.ldu64(src);
    const uint32_t z = g.ld32(src + 8u);
    g.stu64(frame.at(0u), xy);
    g.st32(frame.at(8u), z);
    setReg64(ctx, 2, g.ldu64(frame.at(0u)));
    setReg(ctx, 3, g.ld32(frame.at(8u)));
    g.stu64(dst, xy);
    g.st32(dst + 8u, z);
    retVoid(ctx);
}
