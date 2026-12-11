// 0x2C6138 FindBoxPairs_2C6138(pairs, n1, n2, maskA, maskB): pairs up the n1 records of pairs +0xC (0x14 each:
// +0 a key, u16 +4 a group, +8 the owner, 1 for none) against the n2 records after them, with their boxes (pairs
// +0x24, 0x20 each: the min / max quadwords), up to pairs +8 pairs written to pairs +0 (record, record). Skipped:
// a record without an owner, two with the same key and group, two in group 0xFFFF, a pair whose bit (group x maskA
// +4 + group) is set in maskA's words from +0xC, or whose owners' u16 +0x5A make a set bit in maskB's. The boxes
// are tested by the VU0 microprogram at 0xDF0 (vf2/vf1 the first box, vf4/vf3 the second, vf5 x the margin pairs
// +0x70; vi1 is the answer). Running out of room sets pairs +0x78 = 1. Returns the pair count, also stored at
// pairs +4.
// \nPS2RECOMP-QUIRK: the vcallms runs the VU0 microprogram through the runtime (executeVU0Microprogram), as
// PS2Recomp's code does; on the PS2 the VU0 runs it in parallel with the EE (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2C6138, FindBoxPairs_2C6138, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pairs = arg(ctx, 0), n1 = arg(ctx, 1), n2 = arg(ctx, 2), maskA = arg(ctx, 3), maskB = arg(ctx, 4);
    const Frame frame(ctx, 0xA0);
    auto at = [&](uint32_t o) { return frame.at(o); };
    auto quad = [&](uint32_t a) { a &= ~0xFu; return _mm_setr_ps(g.ldf(a), g.ldf(a + 4), g.ldf(a + 8), g.ldf(a + 12)); };
    auto bit = [&](uint32_t mask, uint32_t i) { return (g.ld32(mask + 0xC + 4 * (i >> 5)) & (1u << (i & 31))) != 0; };
    const float margin = g.ldf(pairs + 0x70);
    ctx->f[0] = margin;
    const uint32_t first = g.ld32(pairs + 0xC), boxes = g.ld32(pairs + 0x24), room = g.ld32(pairs + 8);
    g.st32(at(4), g.ld32(pairs));
    g.st32(at(0), first + 0x14 * n1);
    g.st32(at(8), boxes + 0x20 * n1);
    uint32_t found = 0;
    if (n1 != 0 && room != 0)
    {
        for (uint32_t i = 0; i < n1 && found < room; ++i)
        {
            const uint32_t a = first + 0x14 * i, boxA = boxes + 0x20 * i;
            g.st32(at(0xC), a + 0x14);
            if (g.ld32(a + 8) == 1)
                continue;
            for (uint32_t j = 0; j < n2; ++j)
            {
                const uint32_t b = g.ld32(at(0)) + 0x14 * j, boxB = g.ld32(at(8)) + 0x20 * j;
                const uint32_t ownerB = g.ld32(b + 8);
                if (ownerB == 1)
                    continue;
                const uint32_t groupA = g.ld16(a + 4), groupB = g.ld16(b + 4);
                if (g.ld32(a) == g.ld32(b) && groupA == groupB)
                    continue;
                if (groupA == 0xFFFF && groupB == 0xFFFF)
                    continue;
                if (maskA != 0 && bit(maskA, groupA * g.ld32(maskA + 4) + groupB))
                    continue;
                if (maskB != 0 && bit(maskB, g.ld16(g.ld32(a + 8) + 0x5A) * g.ld32(maskB + 4) + g.ld16(ownerB + 0x5A)))
                    continue;
                ctx->vu0_vf[2] = quad(boxA);
                ctx->vu0_vf[1] = quad(boxA + 0x10);
                ctx->vu0_vf[4] = quad(boxB);
                ctx->vu0_vf[3] = quad(boxB + 0x10);
                uint32_t bits;
                std::memcpy(&bits, &margin, 4);
                setReg(ctx, 8, bits);
                ctx->vu0_vf[5] = _mm_castsi128_ps(ctx->r[8]);
                ctx->vu0_tpc = 0xDF0;
                runtime->executeVU0Microprogram(rdram, ctx, 0xDF0);
                setReg(ctx, 2, ctx->vi[1]);
                if (ctx->vi[1] == 0)
                    continue;
                const uint32_t out = g.ld32(at(4)) + 8 * found;
                g.st32(out, a);
                g.st32(out + 4, b);
                if (++found >= room)
                {
                    g.st32(pairs + 0x78, 1);
                    break;
                }
            }
        }
    }
    g.st32(pairs + 4, found);
    ret(ctx, found);
}
