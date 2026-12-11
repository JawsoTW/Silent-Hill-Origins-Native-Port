// 0x21D450 ResetPlayback1AC(obj): obj+0x94 = 0; with s = word obj+0x1AC: s+0x1C = 1 when the count at obj+0x148 is
// 2 or more (returns 1); otherwise s+0x1C = word (word obj+0x14C)+0x48 when obj+0x140 is 1, else +0xC of it
// (returns word obj+0x14C). Then s+0x18 = 0 and s+0x14 = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21D450, ResetPlayback1AC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    const int32_t count = static_cast<int32_t>(ld32(rdram, obj + 0x148u));
    const uint32_t state = ld32(rdram, obj + 0x1ACu);
    setReg(ctx, 5, state);
    st32(rdram, obj + 0x94u, 0);
    uint32_t result;
    if (count >= 2)
    {
        result = 1;
        st32(rdram, state + 0x1Cu, 1);
    }
    else
    {
        const bool first = ld32(rdram, obj + 0x140u) - 1u == 0;
        result = ld32(rdram, obj + 0x14Cu);
        const uint32_t value = ld32(rdram, result + (first ? 0x48u : 0xCu));
        setReg(ctx, 3, value);
        st32(rdram, state + 0x1Cu, value);
    }
    st32(rdram, state + 0x18u, 0);
    st32(rdram, state + 0x14u, 0);
    ret(ctx, result);
}
