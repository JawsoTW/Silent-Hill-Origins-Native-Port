// 0x2867C0 CopyTrackList2867C0(dst, src): frees dst's list (+0 count, +4 an array of 16-byte entries {+0 block,
// +4 type, +8 count, +0xC block}; a type-3 entry also owns its +8 blocks listed at +0xC) and the array, then gives
// dst src's count, a new array (RwMalloc, count * 16, hint 0x3011F) and copies each entry with 0x286208. The
// entries' +0xC blocks are freed for every type; only +0 and +0xC are cleared after their free, as in the game.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

PS2X_DECOMP(0x2867C0, CopyTrackList2867C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    Frame frame(ctx, 0xA0);
    const int saved[] = {19, 23, 16, 17, 18, 20, 21, 22, 30};
    const uint32_t at[] = {0x60, 0x20, 0x90, 0x80, 0x70, 0x50, 0x40, 0x30, 0x10};
    for (int i = 0; i < 9; ++i)
        std::memcpy(mem(rdram, frame.at(at[i])), &ctx->r[saved[i]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto rwFree = [&](uint32_t block) { return call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {block}); };
    uint32_t v0 = 0; // what v0 holds when the function returns early
    if (g.ld32(dst + 4u) != 0)
    {
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(dst)); ++i)
        {
            const uint32_t entry = g.ld32(dst + 4u) + 16u * static_cast<uint32_t>(i);
            if (g.ld32(entry) != 0)
            {
                rwFree(g.ld32(entry));
                g.st32(entry, 0);
            }
            if (g.ld32(entry + 4u) == 3)
            {
                uint32_t block = g.ld32(entry + 0xCu);
                for (int32_t j = 0; j < static_cast<int32_t>(g.ld32(entry + 8u)); ++j, block += 4u)
                    if (g.ld32(block) != 0)
                        rwFree(g.ld32(block));
            }
            if (g.ld32(entry + 0xCu) != 0)
            {
                rwFree(g.ld32(entry + 0xCu));
                g.st32(entry + 0xCu, 0);
            }
        }
        v0 = rwFree(g.ld32(dst + 4u));
    }
    g.st32(dst, 0);
    g.st32(dst + 4u, 0);
    const int32_t count = static_cast<int32_t>(g.ld32(src));
    g.st32(dst, static_cast<uint32_t>(count));
    if (count <= 0)
        return ret(ctx, v0);
    const uint32_t array =
        call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {static_cast<uint32_t>(count) << 4, 0x3011Fu});
    g.st32(dst + 4u, array);
    if (static_cast<int32_t>(g.ld32(dst)) <= 0)
        return ret(ctx, array);
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(dst)); ++i)
        call(rdram, ctx, runtime, 0x286208u,
             {g.ld32(dst + 4u) + 16u * static_cast<uint32_t>(i), g.ld32(src + 4u) + 16u * static_cast<uint32_t>(i)});
    return ret(ctx, 0);
}
