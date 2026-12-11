// 0x2E3E90 FindByKey (a0, &key, &out): copies the 16-byte key to a 0x40-byte stack frame, then r = 0x2E4018(a0, &found, 0x2E44D8,
// &key copy, t0 = 1) with found at frame + 0x10; out = found when out != 0; returns r
#include "decomp_d.h"

PS2X_DECOMP(0x2E3E90, FindByKey, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t key = arg(ctx, 1), out = arg(ctx, 2);
    const uint64_t out64 = reg64(ctx, 6);
    const uint64_t lo = g.ldu64(key), hi = g.ldu64(key + 8);
    g.stu64(frame.at(0), lo);
    g.stu64(frame.at(8), hi);
    setReg(ctx, 8, 1);
    jal(rdram, ctx, runtime, 0x2E4018u, {arg(ctx, 0), frame.at(0x10), 0x2E44D8u, frame.at(0)});
    if (out64 != 0)
        g.st32(out, g.ld32(frame.at(0x10)));
    retVoid(ctx);
}
