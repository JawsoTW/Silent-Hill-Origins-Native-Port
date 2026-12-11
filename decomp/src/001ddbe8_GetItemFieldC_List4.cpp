// 0x1DDBE8 GetItemFieldC_List4(obj, i): list = word at obj+4 ({+0 items, +4 count}); returns the word at +0xC of
// item i, or 0 when obj is 0 (whole register), i < 0 or i >= count.
// PS2RECOMP-QUIRK: i < 0 is tested on the low 32 bits of i, as PS2Recomp's bltz does; the real EE tests the whole
// 64-bit register (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DDBE8, GetItemFieldC_List4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int64_t i = static_cast<int64_t>(reg64(ctx, 5));
    if (reg64(ctx, 4) == 0 || static_cast<int32_t>(i) < 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t list = g.ld32(arg(ctx, 0) + 4u);
    const int32_t count = static_cast<int32_t>(g.ld32(list + 4u));
    if (!(i < static_cast<int64_t>(count)))
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t item = g.ld32(g.ld32(list) + (static_cast<uint32_t>(i) << 2));
    ret(ctx, g.ld32(item + 0xCu));
}
