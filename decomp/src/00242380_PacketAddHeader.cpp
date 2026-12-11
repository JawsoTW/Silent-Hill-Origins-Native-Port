// 0x242380 PacketAddHeader(): adds 4 qwords at the packet pointer (the word at 0x6B412C; sq, low 4 address bits
// ignored): the ones at 0x5C0F70, {0x11000000, 0}, 0x5C0F60 and 0x5C0FF0, updating the pointer after each of the
// first three. Quirk of the original: the final pointer (+0x40) goes to the word at gp-0x6F44 (which in the game is
// 0x6B412C again). v0 = the last qword.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x242380, PacketAddHeader, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(0x6B412Cu);
    WRITE128(p & ~0xFu, READ128(0x5C0F70u));
    g.st32(0x6B412Cu, p + 0x10);
    WRITE128((p + 0x10) & ~0xFu, _mm_set_epi64x(0, 0x11000000));
    g.st32(0x6B412Cu, p + 0x20);
    WRITE128((p + 0x20) & ~0xFu, READ128(0x5C0F60u));
    g.st32(0x6B412Cu, p + 0x30);
    const __m128i last = READ128(0x5C0FF0u);
    WRITE128((p + 0x30) & ~0xFu, last);
    g.st32(reg(ctx, 28) - 0x6F44u, p + 0x40);
    ctx->r[2] = last;
    ctx->pc = reg(ctx, 31);
}
