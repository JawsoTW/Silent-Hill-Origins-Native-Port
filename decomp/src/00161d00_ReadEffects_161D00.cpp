// 0x161D00 ReadEffects_161D00(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x701A68)) and walks its records {size, type, data...} until a
// size of 0: for type 0 it loads the named effect (LoadByName_1654F8 (0x1654F8)(the word 0x338668, data)) and, when
// it has a kind name (+0x660 set, the name at +0x664), finds it among "Generic_Hit", "Generic_Block", "Player_Hit",
// "Player_Block", "Chain_Impact", "Head_Button", "Blood_Spot", "Blood_Pool" (0x6937B0 + 0x10 * k, strcmp
// (0x31287C)) and keeps the effect's +0x40 in obj+0x44 + 4 * k. Each step moves the cursor by the size and calls
// SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x161D00, ReadEffects_161D00, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0xB0);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x701A68u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        if (g.ld32(record + 4) == 0)
        {
            const uint32_t effect = call(rdram, ctx, runtime, 0x1654F8u, {g.ld32(0x338668u), record + 8});
            if (effect != 0 && g.ld32(effect + 0x660) != 0)
            {
                uint32_t kind = 8;
                for (uint32_t k = 0; k < 8; ++k)
                    if (call(rdram, ctx, runtime, 0x31287Cu, {g.ld32(effect + 0x664), 0x6937B0u + 0x10 * k}) == 0)
                    {
                        kind = k;
                        break;
                    }
                if (kind != 8)
                    g.st32(obj + 0x44 + 4 * kind, g.ld32(effect + 0x40));
            }
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
