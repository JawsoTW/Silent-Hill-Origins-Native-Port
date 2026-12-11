// 0x165878 OrHalf34(obj): ORs the third argument (whole register) into the halfword at obj+0x34 (obj = the second
// argument); returns the 64-bit OR.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x165878, OrHalf34, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    const uint64_t t1 = (static_cast<uint64_t>(g.ld16(obj + 0x34)) | reg64(ctx, 6));
    g.st16(obj + 0x34, static_cast<uint16_t>(static_cast<uint32_t>(t1)));
    setReg64(ctx, 2, t1);
    retVoid(ctx);
}
