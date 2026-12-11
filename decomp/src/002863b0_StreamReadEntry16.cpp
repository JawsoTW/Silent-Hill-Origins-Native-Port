// 0x2863B0 StreamReadEntry16(entry, stream): reads what 0x2865E0 writes into a 0x10-byte entry {name, kind, n,
// list}: the name's length (0x249EF8, 4 bytes) and, when above 0, the name into a new block (RwEngineInstance
// malloc +0x108, hint 0x3011F; 0x24D518), then kind and n; kind 1: n words read as they are (0x249EF8), kind 2: n
// words converted (0x249EA8), both into a new n * 4 block at +0xC; kind 3: n string pointers at +0xC, each string
// read like the name (0 for an empty one). Returns the stream, or 0 when a read or an allocation fails or for any
// other kind.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2863B0, StreamReadEntry16, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame: lengths are read into its +0
    constexpr uint32_t kMalloc = 0x7310D0u; // RwEngineInstance +0x108
    const uint32_t entry = arg(ctx, 0), stream = arg(ctx, 1);
    const uint32_t lengthAt = stackFrame.at(0);
    auto allocate = [&](uint32_t bytes) {
        setReg(ctx, 3, 0x730000u);
        return call(rdram, ctx, runtime, g.ld32(kMalloc), {bytes, 0x3011Fu});
    };
    if (call(rdram, ctx, runtime, 0x249EF8u, {stream, lengthAt, 4}) == 0)
        return ret(ctx, 0);
    if (static_cast<int32_t>(g.ld32(lengthAt)) > 0)
    {
        const uint32_t name = allocate(g.ld32(lengthAt));
        g.st32(entry, name);
        if (name == 0 || call(rdram, ctx, runtime, 0x24D518u, {stream, name, g.ld32(lengthAt)}) == 0)
            return ret(ctx, 0);
    }
    if (call(rdram, ctx, runtime, 0x249EF8u, {stream, entry + 4u, 4}) == 0 ||
        call(rdram, ctx, runtime, 0x249EF8u, {stream, entry + 8u, 4}) == 0)
        return ret(ctx, 0);
    const uint32_t kind = g.ld32(entry + 4u);
    if (kind == 1 || kind == 2)
    {
        const uint32_t words = allocate(g.ld32(entry + 8u) << 2);
        g.st32(entry + 0xCu, words);
        if (words == 0)
            return ret(ctx, 0);
        const uint32_t reader = kind == 1 ? 0x249EF8u : 0x249EA8u;
        return ret(ctx, call(rdram, ctx, runtime, reader, {stream, words, g.ld32(entry + 8u) << 2}) != 0 ? stream : 0);
    }
    if (kind != 3)
        return ret(ctx, 0);
    const uint32_t list = allocate(g.ld32(entry + 8u) << 2);
    g.st32(entry + 0xCu, list);
    if (list == 0)
        return ret(ctx, 0);
    for (int32_t j = 0; j < static_cast<int32_t>(g.ld32(entry + 8u)); ++j)
    {
        const uint32_t slot = list + static_cast<uint32_t>(j) * 4u;
        if (call(rdram, ctx, runtime, 0x249EF8u, {stream, lengthAt, 4}) == 0)
            return ret(ctx, 0);
        if (static_cast<int32_t>(g.ld32(lengthAt)) <= 0)
        {
            g.st32(slot, 0);
            continue;
        }
        const uint32_t text = allocate(g.ld32(lengthAt));
        g.st32(slot, text);
        if (text == 0 || call(rdram, ctx, runtime, 0x24D518u, {stream, text, g.ld32(lengthAt)}) == 0)
            return ret(ctx, 0);
    }
    return ret(ctx, stream);
}
