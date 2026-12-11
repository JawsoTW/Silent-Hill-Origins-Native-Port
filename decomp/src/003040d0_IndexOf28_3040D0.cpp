// 0x3040D0 IndexOf28_3040D0 (tab, e): the index of entry e in tab's 0x28-byte entries at tab->+8 ((e - base) / 0x28 by the
// compiler's multiply by 0xCCCCCCCD then >> 3), or -1 when e isn't exactly on an entry or the index isn't below
// tab->+4
#include "decomp_d.h"

PS2X_DECOMP(0x3040D0, IndexOf28_3040D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tab = arg(ctx, 0), e = arg(ctx, 1);
    const uint32_t base = g.ld32(tab + 8);
    const uint32_t i = static_cast<uint32_t>(static_cast<int32_t>((e - base) * 0xCCCCCCCDu) >> 3);
    if (i * 0x28u + base != e || i >= g.ld32(tab + 4))
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    ret(ctx, i);
}
