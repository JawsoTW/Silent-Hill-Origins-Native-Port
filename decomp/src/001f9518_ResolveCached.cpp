// 0x1F9518 ResolveCached(obj, getter, info): 0 when info is given and its kind (int16 at info+4) is not 4. With
// getter -1 (as a whole register): returns obj+8 as cached. Otherwise r = 0x1FB278(getter(), word obj+0xC, word
// obj+0x28); a non-zero r is cached in obj+8. Returns r.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F9518, ResolveCached, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0), info = arg(ctx, 2);
    const uint64_t getter = reg64(ctx, 5);
    if (info != 0)
    {
        const int16_t kind = static_cast<int16_t>(ld16(rdram, info + 4u));
        setReg(ctx, 3, static_cast<uint32_t>(static_cast<int32_t>(kind)));
        if (kind != 4)
        {
            ret(ctx, 0);
            return;
        }
    }
    if (getter == ~0ull)
    {
        ret(ctx, ld32(rdram, obj + 8u));
        return;
    }
    const uint32_t value = call(rdram, ctx, runtime, static_cast<uint32_t>(getter));
    const uint32_t result = call(rdram, ctx, runtime, 0x1FB278u, {value, ld32(rdram, obj + 0xCu), ld32(rdram, obj + 0x28u)});
    if (result != 0)
        st32(rdram, obj + 8u, result);
    retVoid(ctx);
}
