// 0x2DB3F0 SetEntryArrays2DB3F0 (obj, a, countA, b, countB): gives obj two arrays of 0x14-byte entries (+0x10 a, +0xC b). An old pair is let go
// first (freed with 0x2DC200 unless +0x18 bit 0 says it was given). With both arrays given, each entry gets +8 = 0 and
// 0x2DBE10(entry + 0xC) (a 0 answer returns 0), the counts go to the u16s +0x14 / +0x16 and bit 0 is set. Otherwise one
// block of (countA + countB) * 0x14 bytes comes from 0x2DC1D8(.., 0x3080A) (0 when that fails), is split at countA and
// cleared (0x3124F4 = memset), and bit 0 is cleared. Returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2DB3F0, SetEntryArrays2DB3F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), a = arg(ctx, 1), countA = arg(ctx, 2), b = arg(ctx, 3), countB = arg(ctx, 4);
    const uint32_t old = g.ld32(obj + 0x10);
    if (old != 0 && g.ld32(obj + 0xC) != 0)
    {
        if ((g.ld32(obj + 0x18) & 1) == 0)
            jal(rdram, ctx, runtime, 0x2DC200u, {old});
        g.st32(obj + 0x10, 0);
        g.st32(obj + 0xC, 0);
    }
    if (a != 0 && b != 0)
    {
        for (const auto &[array, count] : {std::pair{a, countA}, std::pair{b, countB}})
            for (uint32_t i = 0; i < count; ++i)
            {
                const uint32_t entry = array + 0x14 * i;
                g.st32(entry + 8, 0);
                if (jal(rdram, ctx, runtime, 0x2DBE10u, {entry + 0xC}) == 0)
                {
                    ret(ctx, 0);
                    return;
                }
            }
        g.st32(obj + 0x10, a);
        g.st32(obj + 0xC, b);
        g.st16(obj + 0x14, static_cast<uint16_t>(countA));
        g.st16(obj + 0x16, static_cast<uint16_t>(countB));
        g.st32(obj + 0x18, g.ld32(obj + 0x18) | 1);
        ret(ctx, obj);
        return;
    }
    const uint32_t bytes = (countA + countB) * 0x14;
    const uint32_t block = jal(rdram, ctx, runtime, 0x2DC1D8u, {bytes, 0x3080Au});
    g.st32(obj + 0x10, block);
    if (block == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(obj + 0xC, block + countA * 0x14);
    jal(rdram, ctx, runtime, 0x3124F4u, {block, 0, bytes});
    g.st32(obj + 0x18, g.ld32(obj + 0x18) & 0xFFFFFFFEu);
    ret(ctx, obj);
}
