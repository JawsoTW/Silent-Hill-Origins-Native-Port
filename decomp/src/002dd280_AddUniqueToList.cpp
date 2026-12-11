// 0x2DD280 AddUniqueToList (obj, x): when 0x2E0D88(obj + 0xC) (find) does not return -1, returns obj; else 0x2E0CA0(obj + 0xC, x) (add)
// and returns obj, or 0 when that fails
#include "decomp_d.h"

PS2X_DECOMP(0x2DD280, AddUniqueToList, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x2E0D88u, {obj + 0xC});
    if (~reg64(ctx, 2) != 0 && obj64 != 0)
    {
        setReg64(ctx, 2, obj64);
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x2E0CA0u, {obj + 0xC, x});
    setReg64(ctx, 2, reg64(ctx, 2) == 0 ? 0 : obj64);
    retVoid(ctx);
}
