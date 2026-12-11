// 0x289668 CopyQwords17(dst, src): copies 17 qwords (0x110 bytes) from src to dst with lq / sq (address low 4 bits
// ignored), two at a time and then the last. v0 = the last qword (all 128 bits).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x289668, CopyQwords17, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t end = src + 0x100;
    do
    {
        const __m128i a = READ128(src & ~0xFu), b = READ128((src + 0x10) & ~0xFu);
        WRITE128(dst & ~0xFu, a);
        WRITE128((dst + 0x10) & ~0xFu, b);
        src += 0x20;
        dst += 0x20;
    } while (src != end);
    const __m128i last = READ128(src & ~0xFu);
    WRITE128(dst & ~0xFu, last);
    ctx->r[2] = last;
    ctx->pc = reg(ctx, 31);
}
