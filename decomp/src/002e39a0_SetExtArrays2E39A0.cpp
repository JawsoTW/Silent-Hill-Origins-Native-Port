// 0x2E39A0 SetExtArrays2E39A0 (obj, a, countA, b, countB): the same for the 0x18-byte entries of obj's extension +0x4C (+0x10 a, +0x14 b, u16
// counts +0xC / +0xE). With neither given, one block of (countA + countB) * 0x18 bytes from 0x2DC1D8(.., 0x30809) is
// split at countA and obj +0xC bit 0 cleared (0 when the allocation fails; the counts are left alone). Otherwise each
// entry of both gets 0x2DBE10(entry + 0xC) (a 0 answer returns 0) and a +0x14 handler of 0x2E4508 when it has none, the
// arrays and counts are stored and bit 0 set. Returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2E39A0, SetExtArrays2E39A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xA0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 3);
    const uint32_t countA = arg(ctx, 2) & 0xFFFF, countB = arg(ctx, 4) & 0xFFFF;
    if (a == 0 && b == 0)
    {
        g.st32(obj + 0xC, g.ld32(obj + 0xC) & 0xFFFFFFFEu);
        const uint32_t block = jal(rdram, ctx, runtime, 0x2DC1D8u, {(countA + countB) * 0x18, 0x30809u});
        g.st32(g.ld32(obj + 0x4C) + 0x10, block);
        const uint32_t ext = g.ld32(obj + 0x4C), first = g.ld32(ext + 0x10);
        if (first == 0)
        {
            ret(ctx, 0);
            return;
        }
        g.st32(ext + 0x14, first + countA * 0x18);
        ret(ctx, obj);
        return;
    }
    auto prepare = [&](uint32_t array, uint32_t count) {
        for (uint32_t i = 0; i < count; ++i)
        {
            const uint32_t entry = array + 0x18 * i;
            if (jal(rdram, ctx, runtime, 0x2DBE10u, {entry + 0xC}) == 0)
                return false;
            if (g.ld32(entry + 0x14) == 0)
                g.st32(entry + 0x14, 0x2E4508u);
        }
        return true;
    };
    if (!prepare(a, countA))
    {
        ret(ctx, 0);
        return;
    }
    g.st32(g.ld32(obj + 0x4C) + 0x10, a);
    g.st16(g.ld32(obj + 0x4C) + 0xC, static_cast<uint16_t>(countA));
    if (!prepare(b, countB))
    {
        ret(ctx, 0);
        return;
    }
    g.st32(obj + 0xC, g.ld32(obj + 0xC) | 1);
    g.st32(g.ld32(obj + 0x4C) + 0x14, b);
    g.st16(g.ld32(obj + 0x4C) + 0xE, static_cast<uint16_t>(countB));
    ret(ctx, obj);
}
