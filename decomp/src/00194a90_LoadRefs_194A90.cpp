// 0x194A90 LoadRefs_194A90(obj, data): walks the chunks of data (InitPair_1FC320 0x1FC700 with the table 0x6CBF40;
// each chunk: size +0, type +4, payload +8; next by size, SkipToNextChunk 0x1FC320) until one with size 0. Types 0, 1,
// 3, 4 set the refs +0x90, +0x98, +0xA0, +0xA8; other types set +0xB0 + 8 * i where i is the type's index in the
// table of 16 ids at 0x338B58 (unknown types are skipped). Each set is AssignRef1FECD8 (0x1FF3D0)(obj, ref, payload,
// 0x699970).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x194A90, LoadRefs_194A90, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    setReg(ctx, 4, cursor);
    setReg(ctx, 6, g.ld32(0x6CBF40u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(cursor)) == 0)
    {
        setReg(ctx, 3, g.ld32(cursor));
        return ret(ctx, 0u);
    }
    do
    {
        const uint32_t chunk = g.ld32(cursor);
        const int32_t type = static_cast<int32_t>(g.ld32(chunk + 4));
        uint32_t ref = 0;
        bool found = true;
        switch (type)
        {
        case 0: ref = obj + 0x90; break;
        case 1: ref = obj + 0x98; break;
        case 3: ref = obj + 0xA0; break;
        case 4: ref = obj + 0xA8; break;
        default:
            found = false;
            for (uint32_t i = 0; i < 16; ++i)
            {
                if (static_cast<int32_t>(g.ld32(0x338B58u + i * 4)) == type)
                {
                    ref = obj + 0xB0 + i * 8;
                    found = true;
                    break;
                }
            }
            break;
        }
        if (found)
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj, ref, g.ld32(cursor) + 8, 0x699970u});
        const uint32_t current = g.ld32(cursor);
        g.st32(cursor, current + g.ld32(current));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
    } while (g.ld32(g.ld32(cursor)) != 0);
    setReg(ctx, 3, 0);
    ret(ctx, g.ld32(cursor));
}
