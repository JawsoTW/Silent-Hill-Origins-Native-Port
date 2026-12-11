// 0x248BE0 RemoveArrayEntry248BE0(entry, array) (RenderWare, an array of 0x28-byte entries {+0 object, +4 index count,
// +8 index pointer, +0x1C pointer, +0x20 / +0x24 extra block and size}; array {+0 flag, +4 count, +8 entries}): takes
// entry out and returns it, with the count one less.
// With flag 0 the entry is only released: the object's +0x14 callback, its reference count (+0x3C) down, at 0 its +0xC
// callback and, when +0x38 is set, free and entry +0 cleared; the extra block freed; the entry zeroed (memset).
// Otherwise the extra block is freed, and the object too (entry +0 cleared) when its count is already 0 and +0x38 is
// set; then the entries after it move down, with their 0x80-byte blocks (after the entries, at entries + 0x28 * n,
// n = the module's +0x38, module offset at 0x6B4190) and 12-byte records (after the blocks; this copy starts at record
// 0, not at the entry's) and +8 / +0x1C pointed back by one block / record; last, every entry's indices: the removed
// index becomes -1, larger ones one less. The entry's index is (entry - entries) / 40 the game's way (times
// 0xCCCCCCCD, >> 3).
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

PS2X_DECOMP(0x248BE0, RemoveArrayEntry248BE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[16], 16);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t entry = reg(ctx, 4), array = reg(ctx, 5);
    const uint64_t entryv = reg64(ctx, 4);
    auto free = [&](uint32_t p) { call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {p}); };
    auto move = [&](uint32_t dst, uint32_t src, uint32_t n) // the game's ld / sd (or ldl / ldr) copies, forward
    {
        for (uint32_t i = 0; i < n; ++i)
            g.st8(dst + i, g.ld8(src + i));
    };

    if (g.ld32(array) == 0)
    {
        const uint32_t onDestroy = g.ld32(g.ld32(entry) + 0x14u);
        if (onDestroy != 0)
            call(rdram, ctx, runtime, onDestroy, {});
        const uint32_t object = g.ld32(entry);
        g.st32(object + 0x3Cu, g.ld32(object + 0x3Cu) - 1u);
        uint32_t o = g.ld32(entry);
        if (g.ld32(o + 0x3Cu) == 0)
        {
            const uint32_t onLast = g.ld32(o + 0xCu);
            if (onLast != 0)
            {
                call(rdram, ctx, runtime, onLast, {o});
                o = g.ld32(entry);
            }
            if (g.ld32(o + 0x38u) != 0)
            {
                free(o);
                g.st32(entry, 0);
            }
        }
        const uint32_t extra = g.ld32(entry + 0x20u);
        if (extra != 0)
        {
            free(extra);
            g.st32(entry + 0x20u, 0);
            g.st32(entry + 0x24u, 0);
        }
        call(rdram, ctx, runtime, 0x3124F4u, {entry, 0, 0x28});
    }
    else
    {
        const uint32_t extra = g.ld32(entry + 0x20u);
        if (extra != 0)
        {
            free(extra);
            g.st32(entry + 0x20u, 0);
            g.st32(entry + 0x24u, 0);
        }
        const uint32_t o = g.ld32(entry);
        if (g.ld32(o + 0x3Cu) == 0 && g.ld32(o + 0x38u) != 0)
        {
            free(o);
            g.st32(entry, 0);
        }
        const uint32_t entries = g.ld32(array + 8u);
        const uint32_t index = static_cast<uint32_t>(static_cast<int32_t>((entry - entries) * 0xCCCCCCCDu) >> 3);
        auto last = [&]() { return g.ld32(array + 4u) - 1u; };
        if (index < last())
        {
            auto slots = [&]() { return g.ld32(g.ld32(0x6B4190u) + rw_engine::kGlobals + 0x38u); };
            uint32_t n = slots();
            uint32_t at = entries + n * 0x28u + (index << 7);
            for (uint32_t i = index; i < last(); ++i, at += 0x80u) // the 0x80-byte blocks
                move(at, at + 0x80u, 0x80u);
            n = slots();
            at = g.ld32(array + 8u) + n * 0x28u + (n << 7);
            for (uint32_t i = index; i < last(); ++i, at += 0xCu) // the 12-byte records, from record 0
                move(at, at + 0xCu, 0xCu);
            for (uint32_t i = index; i < last(); ++i) // the entries, pointing one block / record back
            {
                const uint32_t e = g.ld32(array + 8u) + i * 0x28u;
                move(e, e + 0x28u, 0x28u);
                const uint32_t e8 = i * 0x28u + g.ld32(array + 8u);
                g.st32(e8 + 8u, g.ld32(e8 + 8u) - 0x80u);
                const uint32_t e1c = i * 0x28u + g.ld32(array + 8u);
                g.st32(e1c + 0x1Cu, g.ld32(e1c + 0x1Cu) - 0xCu);
            }
            if (last() != 0)
                for (uint32_t i = 0; i < last(); ++i) // the indices: the removed one -> -1, larger ones one less
                {
                    if (g.ld32(i * 0x28u + g.ld32(array + 8u) + 4u) == 0)
                        continue;
                    for (uint32_t k = 0;;)
                    {
                        const uint32_t p = g.ld32(i * 0x28u + g.ld32(array + 8u) + 8u) + (k << 2);
                        const uint32_t v = g.ld32(p);
                        if (v >= index)
                            g.st32(p, v == index ? 0xFFFFFFFFu : v - 1u);
                        ++k;
                        if (k >= g.ld32(i * 0x28u + g.ld32(array + 8u) + 4u))
                            break;
                    }
                }
        }
    }
    g.st32(array + 4u, g.ld32(array + 4u) - 1u);
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x20)], 16);
    std::memcpy(&ctx->r[17], &rdram[frame.at(0x10)], 16);
    setReg64(ctx, 2, entryv);
    ctx->pc = reg(ctx, 31);
}
