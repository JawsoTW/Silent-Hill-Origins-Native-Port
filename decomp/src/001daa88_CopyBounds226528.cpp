// 0x1DAA88 CopyBounds226528(obj): copies the 0x40 bytes at 0x226528(obj) to obj+0x10 (8 bytes at a time, any
// alignment, in two groups of four loads then four stores), then 0x226668(obj). Returns obj (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DAA88, CopyBounds226528, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    call(rdram, ctx, runtime, 0x226528u);
    const uint32_t src = reg(ctx, 2);
    uint64_t part[4] = {};
    for (uint32_t group = 0; group < 2; ++group)
    {
        for (uint32_t i = 0; i < 4; ++i)
            part[i] = g.ldu64(src + group * 0x20u + i * 8u);
        for (uint32_t i = 0; i < 4; ++i)
            g.stu64(obj + 0x10u + group * 0x20u + i * 8u, part[i]);
    }
    setReg64(ctx, 3, part[0]);
    setReg64(ctx, 5, part[1]);
    setReg64(ctx, 6, part[2]);
    setReg64(ctx, 7, part[3]);
    setReg64(ctx, 4, obj64);
    call(rdram, ctx, runtime, 0x226668u);
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
