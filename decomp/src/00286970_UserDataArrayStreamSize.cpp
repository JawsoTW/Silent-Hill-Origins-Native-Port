// 0x286970 UserDataArrayStreamSize(array): the bytes UserDataArrayStreamWrite (0x2873A8) writes for the array
// ({count +0, entries +4, 16 bytes each}): per entry in use (format +4 not 0) 4 for its name's size plus the name
// with its 0 (strlen through RwEngineInstance +0xF4) when it has one, 8 for format and count, then count * 4 for
// ints (1) or reals (2), or per string 4 plus the string with its 0 when there is one (3). Any total above 0 gets 4
// more (the number of entries). 0 for no array. (The loop runs while the index is below the count the game last
// read, which a callee could have changed in a1 / a2: the registers are kept as the game has them.)
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x286970, UserDataArrayStreamSize, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xA0); // the game's stack frame (only its register saves)
    const uint32_t array = arg(ctx, 0);
    constexpr uint32_t kStrlen = 0x7310BCu; // RwEngineInstance (0x730FC8) +0xF4
    // the game's prologue saves (sq / sd into its frame) and epilogue loads
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x40, 21}, {0x30, 22}, {0x90, 16}, {0x80, 17}, {0x70, 18},
                                                             {0x60, 19}, {0x50, 20}, {0x20, 23}, {0x10, 30}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x00, 31, false);
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x00, 31, false);
        return ret(ctx, value);
    };
    auto strlen = [&](uint32_t text) { return call(rdram, ctx, runtime, g.ld32(kStrlen), {text}); };

    uint32_t total = 0;
    if (array == 0)
        return finish(0);
    setReg(ctx, 6, g.ld32(array));
    if (static_cast<int32_t>(reg(ctx, 6)) <= 0)
        return finish(0);
    for (uint32_t i = 0;; ++i)
    {
        setReg(ctx, 5, i);
        const uint32_t entry = (i << 4) + g.ld32(array + 4u);
        if (g.ld32(entry + 4u) != 0)
        {
            uint32_t size = 0;
            if (entry != 0)
            {
                const uint32_t name = g.ld32(entry);
                size = name != 0 ? strlen(name) + 5u : 4u;
                size += 8u;
                switch (g.ld32(entry + 4u))
                {
                case 1: // ints
                case 2: // reals
                    size += g.ld32(entry + 8u) << 2;
                    break;
                case 3: // strings
                {
                    const uint32_t strings = g.ld32(entry + 0xCu);
                    for (int32_t k = 0; k < static_cast<int32_t>(g.ld32(entry + 8u)); ++k)
                    {
                        const uint32_t text = g.ld32(strings + 4u * static_cast<uint32_t>(k));
                        size += 4u;
                        if (text != 0)
                            size += strlen(text) + 1u;
                    }
                    break;
                }
                default:
                    break;
                }
            }
            setReg(ctx, 6, g.ld32(array));
            total += size;
        }
        if (!(static_cast<int32_t>(i + 1u) < static_cast<int32_t>(reg(ctx, 6))))
            break;
    }
    return finish(static_cast<int32_t>(total) < 1 ? total : total + 4u);
}
