// 0x2DAE40 ArraysCovered2DAE40 (obj, other): checks that every entry of obj's two 0x14-byte arrays (+0x10 with u16 count +0x14, +0xC with +0x16)
// has the same id (0x2DF450 answers 0) as some 0x18-byte entry of other's extension +0x4C (+0x10 / count +0xC, +0x14 /
// count +0xE; see SetEntryArrays2DB3F0 / SetExtArrays2E39A0). Returns obj when all are found, else 0
#include "decomp_d.h"

PS2X_DECOMP(0x2DAE40, ArraysCovered2DAE40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), other = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    g.st32(frame.at(0), other);
    const uint32_t ext = g.ld32(other + 0x4C);
    bool all = true;
    // (count of obj's array, its pointer field, other's count, other's pointer field)
    auto covered = [&](uint32_t count, uint32_t mineField, uint32_t theirs, uint32_t theirField) {
        for (uint32_t i = 0; i < count; ++i)
        {
            bool found = false;
            for (uint32_t j = 0; j < theirs; ++j)
            {
                jal(rdram, ctx, runtime, 0x2DF450u, {g.ld32(g.ld32(ext + theirField) + j * 0x18), g.ld32(g.ld32(obj + mineField) + i * 0x14)});
                if (reg64(ctx, 2) == 0)
                {
                    found = true;
                    break;
                }
            }
            if (!found)
                all = false;
        }
    };
    covered(g.ld16(obj + 0x14), 0x10, g.ld16(ext + 0xC), 0x10);
    covered(g.ld16(obj + 0x16), 0xC, g.ld16(g.ld32(g.ld32(frame.at(0)) + 0x4C) + 0xE), 0x14);
    ret(ctx, all ? obj : 0);
}
