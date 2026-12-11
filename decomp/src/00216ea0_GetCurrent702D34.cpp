// 0x216EA0 GetCurrent702D34(): the pointer at 0x702D34 is followed once: its first word, or 0 when it is 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x216EA0, GetCurrent702D34, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(0x702D34u);
    ret(ctx, p ? g.ld32(p) : 0u);
}
