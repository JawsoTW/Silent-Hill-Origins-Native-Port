// 0x162460 Destroy_162460(obj, flags): a destructor: vtables +0x3C = 0x6938E8 and +0x34 = 0x693908; clears the
// word at 0x33865C when it points to obj; func_1E4930 (0x1E4930)(obj + 0x44, 0); then the base destructor func_13C210
// (0x13C210)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x162460, Destroy_162460, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x6938E8u);
    g.st32(o + 0x34, 0x693908u);
    if (sext(g.ld32(0x33865Cu)) == obj)
        g.st32(0x33865Cu, 0);
    call(rdram, ctx, runtime, 0x1E4930u, {o + 0x44, 0});
    setReg64(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
