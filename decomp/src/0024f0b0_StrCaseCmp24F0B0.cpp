// 0x24F0B0 StrCaseCmp24F0B0(a, b): compares two strings ignoring ASCII case (A-Z folded to a-z, bytes signed).
// Returns the difference of the first two folded bytes that differ, else 0; a NULL string gives 0 too.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24F0B0, StrCaseCmp24F0B0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t a = reg(ctx, 4), b = reg(ctx, 5);
    auto fold = [](int64_t c) // sign-extended byte; A-Z (the unsigned compare skips negative bytes) to lower case
    {
        return static_cast<uint64_t>(c - 0x41) < 0x1Au ? static_cast<int64_t>(static_cast<int8_t>(c + 0x20)) : c;
    };
    int64_t result = 0;
    if (reg64(ctx, 4) != 0 && reg64(ctx, 5) != 0)
        for (;;)
        {
            const int64_t ca = fold(static_cast<int8_t>(g.ld8(a))), cb = fold(static_cast<int8_t>(g.ld8(b)));
            ++a;
            if (ca != cb)
            {
                result = static_cast<int32_t>(static_cast<uint32_t>(ca) - static_cast<uint32_t>(cb));
                break;
            }
            ++b;
            if (ca == 0)
                break;
        }
    setReg64(ctx, 2, static_cast<uint64_t>(result));
    ctx->pc = reg(ctx, 31);
}
