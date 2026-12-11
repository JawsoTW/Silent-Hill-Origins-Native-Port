// 0x1FE428 FindNamedChunk(stream, name, skip): walks the stream's chunks (InitPair_1FC320(&at, stream, [0x701A68]),
// then at += size and SkipToNextChunk(&at, 1)) until the zero end word. Each chunk with kind 0 (+4) has its key
// looked up (FindByKey16(chunk + 8, &key, 0, 0)); a found entry whose key name equals the name (the compare at
// 0x73108C + 0x24, 0 = same) counts, and after `skip` such matches the match's +0x18 is the answer. Returns it, or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FE428, FindNamedChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0), name = arg(ctx, 1);
    const int32_t skip = static_cast<int32_t>(arg(ctx, 2));
    constexpr uint32_t kStrings = 0x73108Cu;
    const Frame frame(ctx, 0x90);
    const uint32_t at = frame.at(0), key = frame.at(0x10);

    call(rdram, ctx, runtime, 0x1FC700u, {at, stream, g.ld32(0x701A68u)}); // InitPair_1FC320
    if (g.ld32(g.ld32(at)) == 0)
        return ret(ctx, 0);
    int32_t matches = 0;
    uint32_t found = 0;
    do
    {
        const uint32_t chunk = g.ld32(at);
        if (g.ld32(chunk + 4u) == 0)
        {
            g.st32(key, 0);
            const uint32_t entry = call(rdram, ctx, runtime, 0x2018F0u, {chunk + 8u, key, 0u, 0u}); // FindByKey16
            if (entry != 0 && call(rdram, ctx, runtime, g.ld32(kStrings + 0x24u), {name, g.ld32(key)}) == 0)
            {
                if (matches < skip)
                    ++matches;
                else
                    found = g.ld32(entry + 0x18u);
            }
        }
        const uint32_t now = g.ld32(at);
        g.st32(at, now + g.ld32(now));
        call(rdram, ctx, runtime, 0x1FC320u, {at, 1u}); // SkipToNextChunk
        if (g.ld32(g.ld32(at)) == 0)
            break;
    } while (found == 0);
    ret(ctx, found);
}
