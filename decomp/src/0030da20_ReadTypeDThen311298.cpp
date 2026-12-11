// 0x30DA20 ReadTypeDThen311298 (obj, s): reads the stream's 4-byte tag (0x249EF8(s->+0, &tag, 4), a 0x40-byte stack frame); 0 unless it worked and the tag
// is type 0xD, version 0; then 0x311298(obj), s->+4 += 4 (when s is set) and 1
#include "decomp_d.h"

PS2X_DECOMP(0x30DA20, ReadTypeDThen311298, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t obj = arg(ctx, 0), s = arg(ctx, 1);
    const uint32_t word = frame.at(0);
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(s), word, 4u});
    if (reg64(ctx, 2) == 0 || (g.ld32(word) & 0xFFFFu) != 0xDu || (g.ld32(word) >> 16) != 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x311298u, {obj});
    if (s != 0)
        g.st32(s + 4, g.ld32(s + 4) + 4);
    ret(ctx, 1);
}
