// 0x103480 OrRecord60Half48(obj, value, value2): ORs the 4th argument (whole register) into halfword value2 at +0x48
// of record value (0x60 bytes each) of the array at obj+0xD8; returns the 64-bit OR.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x103480, OrRecord60Half48, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1), value2 = arg(ctx, 2);
    const uint32_t t1 = g.ld32(obj + 0xD8);
    const uint64_t t2 = (static_cast<uint64_t>(g.ld16((value * 96u) + t1 + 0x48 + (value2 << 1))) | reg64(ctx, 7));
    g.st16((value * 96u) + t1 + 0x48 + (value2 << 1), static_cast<uint16_t>(static_cast<uint32_t>(t2)));
    setReg64(ctx, 2, t2);
    retVoid(ctx);
}
