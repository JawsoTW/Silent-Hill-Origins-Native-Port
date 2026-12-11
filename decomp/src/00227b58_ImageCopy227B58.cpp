// 0x227B58 ImageCopy227B58(dst, src) (RenderWare RwImageCopy): when both images have a palette (+0x18) and src's
// depth (+0xC) is at most 8, copies the 4 << depth byte palette (0x1D7F70 memcpy). Then copies dst->height (+8)
// rows of ((dst depth + 7) / 8) * dst width (+4) bytes from src's pixels (+0x14) to dst's, each side stepping by its
// own stride (+0x10). Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x227B58, ImageCopy227B58, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame: callees see the same stack addresses
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    if (g.ld32(dst + 0x18u) != 0 && g.ld32(src + 0x18u) != 0)
    {
        const int32_t depth = static_cast<int32_t>(g.ld32(src + 0xCu));
        if (depth < 9)
        {
            setReg(ctx, 3, static_cast<uint32_t>(depth));
            setReg(ctx, 2, 1);
            call(rdram, ctx, runtime, 0x1D7F70u,
                 {g.ld32(dst + 0x18u), g.ld32(src + 0x18u), 4u << (static_cast<uint32_t>(depth) & 31u)});
        }
    }
    const int32_t bytesPerPixel = (static_cast<int32_t>(g.ld32(dst + 0xCu)) + 7) >> 3;
    const int64_t product = static_cast<int64_t>(bytesPerPixel) * static_cast<int32_t>(g.ld32(dst + 4u));
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
    const uint32_t rowBytes = static_cast<uint32_t>(product);
    uint32_t to = g.ld32(dst + 0x14u), from = g.ld32(src + 0x14u);
    for (int32_t row = 0; row < static_cast<int32_t>(g.ld32(dst + 8u)); ++row)
    {
        call(rdram, ctx, runtime, 0x1D7F70u, {to, from, rowBytes});
        to += g.ld32(dst + 0x10u);
        from += g.ld32(src + 0x10u);
    }
    return ret(ctx, 1);
}
