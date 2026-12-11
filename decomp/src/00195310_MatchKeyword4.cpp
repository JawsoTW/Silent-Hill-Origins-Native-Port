// 0x195310 MatchKeyword4(s, n): which of the 4 words at 0x699AE0, 0x699AE8, 0x699AF0, 0x699AF8 s is
// (StrEqualNoCaseN (0x1971F0)(s, word, n) non-zero, all 64 bits): 0 .. 3, or 4 for none
#include "ps2x_decomp.h"

PS2X_DECOMP(0x195310, MatchKeyword4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t sWhole = reg64(ctx, 4), nWhole = reg64(ctx, 5);
    static const uint32_t kWords[4] = {0x699AE0u, 0x699AE8u, 0x699AF0u, 0x699AF8u};
    for (uint32_t k = 0; k < 4; ++k)
    {
        setReg64(ctx, 4, sWhole);
        setReg(ctx, 5, kWords[k]);
        setReg64(ctx, 6, nWhole);
        call(rdram, ctx, runtime, 0x1971F0u);
        if (reg64(ctx, 2) != 0)
        {
            ret(ctx, k);
            return;
        }
    }
    ret(ctx, 4);
}
