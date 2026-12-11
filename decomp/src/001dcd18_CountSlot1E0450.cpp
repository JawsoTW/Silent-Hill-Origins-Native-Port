// 0x1DCD18 CountSlot1E0450(obj, count): only while *count < 2: if 0x1E0468(obj) is negative and the byte at obj+7
// is below 0xFF, *count = 1; then if n = 0x1E0450(obj) is not 0, *count = 0x1E0450(obj) + 1 (asked again). Returns
// obj (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DCD18, CountSlot1E0450, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    const uint32_t count = arg(ctx, 1);
    if (static_cast<int32_t>(g.ld32(count)) < 2)
    {
        call(rdram, ctx, runtime, 0x1E0468u, {obj});
        if (static_cast<int32_t>(reg(ctx, 2)) < 0 && g.ld8(obj + 7u) < 0xFFu)
            g.st32(count, 1);
        setReg64(ctx, 4, obj64);
        call(rdram, ctx, runtime, 0x1E0450u);
        if (reg64(ctx, 2) != 0)
        {
            setReg64(ctx, 4, obj64);
            call(rdram, ctx, runtime, 0x1E0450u);
            g.st32(count, reg(ctx, 2) + 1u);
        }
    }
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
