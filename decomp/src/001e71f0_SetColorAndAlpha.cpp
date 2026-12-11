// 0x1E71F0 SetColorAndAlpha(obj, rgba): obj+0x20 = the low 3 bytes of rgba, obj+0x24 = its top byte repeated in
// all 4 bytes (returned too). (The game goes through a word on the stack to split the bytes.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E71F0, SetColorAndAlpha, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), c = arg(ctx, 1);
    const uint32_t a = c >> 24;
    const uint32_t aaaa = (a << 24) | (a << 16) | (a << 8) | a;
    g.st32(obj + 0x20u, c & 0xFFFFFFu);
    g.st32(obj + 0x24u, aaaa);
    ret(ctx, aaaa);
}
