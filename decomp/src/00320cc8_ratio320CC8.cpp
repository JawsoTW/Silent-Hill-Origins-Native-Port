// 0x320CC8 ratio320CC8 (a, b): newlib mprec's ratio() for two bigints: da = 0x3209B0(a, &ka), db = 0x3209B0(b, &kb) (doubles in 64-bit
// registers), k = ka - kb + ((a->+0x10 - b->+0x10) << 5); k > 0 adds k << 20 to da's high word, else takes it from
// db's; returns __divdf3 (0x1F7970)(da, db)
#include "decomp_d.h"

PS2X_DECOMP(0x320CC8, ratio320CC8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t sp = frame.at(0);
    jal(rdram, ctx, runtime, 0x3209B0u, {a, sp});
    uint64_t da = reg64(ctx, 2);
    jal(rdram, ctx, runtime, 0x3209B0u, {b, sp | 4u});
    uint64_t db = reg64(ctx, 2);
    const uint32_t k = (g.ld32(sp) - g.ld32(sp + 4)) + ((g.ld32(a + 0x10) - g.ld32(b + 0x10)) << 5);
    auto addHi = [](uint64_t d, uint32_t v) { return (d & 0xFFFFFFFFull) | (static_cast<uint64_t>(static_cast<uint32_t>(d >> 32) + v) << 32); };
    if (static_cast<int32_t>(k) > 0)
        da = addHi(da, k << 20);
    else
        db = addHi(db, 0u - (k << 20));
    setReg64(ctx, 4, da);
    setReg64(ctx, 5, db);
    jal(rdram, ctx, runtime, 0x1F7970u);
    retVoid(ctx);
}
