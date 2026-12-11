// 0x2EDD38 MarkMatchingKeys(obj, desc, a, value, b, f): for each 16-byte entry from obj+0x18 (count desc->+4) whose
// key (+0, without bit 31) is in [a, a + 1) (a = -1: [0, desc->+8)) and +8 in [b, b + 1) (b = -1: [0, 4)), and whose
// +4 is value (value < 0: any): bit 31 of the key is set and +0xC = f. Then obj->+0 gets flag 0x10 (returned).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2EDD38, MarkMatchingKeys, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), desc = arg(ctx, 1);
    const int32_t a = static_cast<int32_t>(arg(ctx, 2)), value = static_cast<int32_t>(arg(ctx, 3));
    const int32_t b = static_cast<int32_t>(arg(ctx, 4));
    int32_t lo1 = 0, hi1 = static_cast<int32_t>(g.ld32(desc + 8)), lo2 = 0, hi2 = 4;
    if (a != -1)
    {
        lo1 = a;
        hi1 = a + 1;
    }
    if (b != -1)
    {
        lo2 = b;
        hi2 = b + 1;
    }
    uint32_t fbits;
    std::memcpy(&fbits, &ctx->f[12], 4);
    uint32_t e = obj + 0x18;
    for (uint32_t i = 0; i < g.ld32(desc + 4); ++i, e += 16)
    {
        uint32_t key = g.ld32(e);
        if (key & 0x80000000u)
            key &= 0x7FFFFFFFu;
        const int32_t k = static_cast<int32_t>(key);
        if (k < lo1 || !(k < hi1))
            continue;
        const int32_t v8 = static_cast<int32_t>(g.ld32(e + 8));
        if (v8 < lo2 || !(v8 < hi2))
            continue;
        if (static_cast<int32_t>(g.ld32(e + 4)) != value && value >= 0)
            continue;
        g.st32(e + 0xC, fbits);
        g.st32(e, key | 0x80000000u);
    }
    const uint32_t flags = g.ld32(obj) | 0x10u;
    g.st32(obj, flags);
    ret(ctx, flags);
}
