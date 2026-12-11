// 0x201798 UnlinkFromBucket(obj): removes obj from its chain in the bucket table at 0x5C0170 (bucket obj->+0xC,
// next at +8) and clears obj->+8. Returns obj->+8's old value if obj was first, obj if found further on, else 0
// (then the old next is written to address 8, as the original does).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x201798, UnlinkFromBucket, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t bucket = 0x5C0170u + g.ld32(obj + 0xC) * 4;
    uint32_t at = g.ld32(bucket);
    if (at == obj)
    {
        const uint32_t next = g.ld32(obj + 8);
        g.st32(bucket, next);
        g.st32(obj + 8, 0);
        return ret(ctx, next);
    }
    const uint32_t next = g.ld32(obj + 8);
    uint32_t v0 = at;
    while (at != 0)
    {
        v0 = g.ld32(at + 8);
        if (v0 == obj)
            break;
        at = v0;
    }
    g.st32(at + 8, next);
    g.st32(obj + 8, 0);
    ret(ctx, v0);
}
