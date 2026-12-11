// 0x247998 PacketAddQword(hi, lo): writes the 128-bit qword {lo (64-bit a1) low, hi (64-bit a0) high} at the packet
// pointer (the word at 0x6B412C, as sq: the address's low 4 bits ignored), advances it by 16 and counts the word at
// gp-0x7AF8 down by one. Returns the new pointer. 26 call sites.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x247998, PacketAddQword, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const __m128i q = _mm_set_epi64x(static_cast<int64_t>(reg64(ctx, 4)), static_cast<int64_t>(reg64(ctx, 5)));
    const uint32_t p = g.ld32(0x6B412Cu);
    WRITE128(p & ~0xFu, q);
    g.st32(0x6B412Cu, p + 0x10);
    const uint32_t gp = reg(ctx, 28);
    g.st32(gp - 0x7AF8u, g.ld32(gp - 0x7AF8u) - 1);
    ret(ctx, p + 0x10);
}
