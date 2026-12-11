// 0x286208 CopyUserDataArray286208(dst, src) (RenderWare user data array copy): type (+4) and count (+8) copied;
// a source name (+0) is duplicated (strlen hook, RwMalloc hint 0x30002, strcpy hook; dst's name is cleared first,
// and left as it was when the source has none). With data (+0xC) a block of count * element size (0x2870E0(type))
// is allocated (hint 0x3011F): type 3 (strings) duplicates each string (NULL stays NULL), other types memcpy
// (0x1D7F70). v0 is left as the game leaves it.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x286208, CopyUserDataArray286208, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1), gl = rw_engine::kGlobals;
    const auto duplicate = [&](uint32_t to, uint32_t from) { // *to = a copy of the string at *from
        const uint32_t length = call(rdram, ctx, runtime, g.ld32(gl + 0xF4u), {g.ld32(from)});
        const uint32_t copy = call(rdram, ctx, runtime, g.ld32(gl + 0x108u), {length + 1u, 0x30002u});
        g.st32(to, copy);
        if (copy != 0)
            call(rdram, ctx, runtime, g.ld32(gl + 0xCCu), {copy, g.ld32(from)});
    };
    g.st32(dst + 4u, g.ld32(src + 4u));
    g.st32(dst + 8u, g.ld32(src + 8u));
    if (g.ld32(src) != 0)
    {
        g.st32(dst, 0);
        if (g.ld32(src) != 0)
            duplicate(dst, src);
    }
    if (g.ld32(src + 0xCu) == 0)
        return ret(ctx, 0);
    const uint32_t elementSize = call(rdram, ctx, runtime, 0x2870E0u, {g.ld32(dst + 4u)});
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(g.ld32(dst + 8u))) * static_cast<int32_t>(elementSize);
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product))); // mult: LO / HI
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
    const uint32_t bytes = static_cast<uint32_t>(product);
    const uint32_t mallocHook = g.ld32(gl + 0x108u);
    const uint32_t data = call(rdram, ctx, runtime, mallocHook, {bytes, 0x3011Fu, mallocHook}); // the game's jalr a2
    setReg(ctx, 6, data); // daddu a2, v0: the string loop's calls see it
    g.st32(dst + 0xCu, data);
    if (g.ld32(dst + 4u) != 3u)
    {
        const uint32_t r = call(rdram, ctx, runtime, 0x1D7F70u, {data, g.ld32(src + 0xCu), bytes});
        return ret(ctx, r);
    }
    const int32_t count = static_cast<int32_t>(g.ld32(dst + 8u));
    setReg(ctx, 4, g.ld32(src + 0xCu));
    if (count <= 0)
        return ret(ctx, static_cast<uint32_t>(count));
    uint32_t from = g.ld32(src + 0xCu), to = data;
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(dst + 8u)); ++i, to += 4u, from += 4u)
    {
        g.st32(to, 0);
        if (g.ld32(from) != 0)
            duplicate(to, from);
    }
    return ret(ctx, 0);
}
