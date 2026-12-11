// 0x272CA8 finitef(x in f12): 1 when x is neither infinite nor a NaN, else 0 (newlib's, from the bits).
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x272CA8, finitef, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    uint32_t bits;
    std::memcpy(&bits, &ctx->f[12], 4);
    ret(ctx, ((bits & 0x7FFFFFFFu) + 0x80800000u) >> 31);
}
