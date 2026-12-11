// 0x201770 LinkIntoBucket(obj): pushes obj onto the bucket list (obj+0xC) of the table at 0x5C0170 (the other half of
// UnlinkFromBucket); returns the bucket.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x201770, LinkIntoBucket, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = 0x5C0170u + (g.ld32(obj + 0xC) << 2);
    const uint32_t t2 = g.ld32(t1);
    g.st32(obj + 8, t2);
    g.st32(t1, obj);
    ret(ctx, t1);
}
