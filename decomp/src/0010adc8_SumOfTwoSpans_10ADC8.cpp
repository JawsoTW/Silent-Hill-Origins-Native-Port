// 0x10ADC8 SumOfTwoSpans_10ADC8(): (end - start) of the span at 0x6B42A8 plus (end - start) of the span at
// 0x6B42C8 (each a pair of words start, end)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10ADC8, SumOfTwoSpans_10ADC8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t start1 = g.ld32(0x6B42A8u), end1 = g.ld32(0x6B42ACu);
    const uint32_t start2 = g.ld32(0x6B42C8u), end2 = g.ld32(0x6B42CCu);
    ret(ctx, (end1 - start1) + (end2 - start2));
}
