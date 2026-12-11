// 0x28A320 ColorNodeGroupUpdate(group, scale, offset) (type 1 of DispatchByType289A20): when the group is active
// (flag 4 of +8) its level matrix is updated: with flag 2 the matrix +0x10 is pushed (0x287570), the current level
// entry's 64 bytes (0x287920) are copied to +0x50 and flag 2 is cleared; else +0x50 is pushed (0x287850). The
// colour transform is combined with the caller's: scale' = +0x90 * scale, offset' = +0xA0 * (scale * gp[-0x7F98]) +
// offset (four floats each, on the stack at +0 / +0x10). The children ({node, key} pairs, +0xB4 of them, from
// 0x24A4A8(+0xB8)) are, when +0xBC asks for it, given their keys again (each node's +4) and sorted by key
// (exchange sort, signed; then +0xBC = 0). Each child, after flag 2 is set on it when this group's matrix changed,
// is updated by DispatchByType289A20(child, scale', offset'). Last 0x287818. Returns the group.
// PS2RECOMP-QUIRK: mul.s / add.s as in the game (f0 as the game leaves it).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x28A320, ColorNodeGroupUpdate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x90); // the game's stack frame: scale' at +0, offset' at +0x10, a swap at +0x20
    const uint32_t group = arg(ctx, 0), scale = arg(ctx, 1), offset = arg(ctx, 2);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    const uint32_t flags = g.ld32(group + 8u);
    if ((flags & 4u) == 0)
        return ret(ctx, group);

    // the level matrix
    const bool matrixChanged = (flags & 2u) != 0;
    if (matrixChanged)
    {
        call(rdram, ctx, runtime, 0x287570u, {group + 0x10u});
        const uint32_t level = call(rdram, ctx, runtime, 0x287920u);
        auto copy16 = [&](uint32_t to, uint32_t from) { // lq / sq (the low 4 address bits are ignored)
            const uint64_t lo = g.ld64(from & ~15u), hi = g.ld64((from & ~15u) + 8u);
            g.st64(to & ~15u, lo);
            g.st64((to & ~15u) + 8u, hi);
        };
        copy16(group + 0x50u, level);
        const uint32_t cleared = g.ld32(group + 8u) & ~2u;
        copy16(group + 0x60u, level + 0x10u);
        copy16(group + 0x70u, level + 0x20u);
        const uint64_t lo = g.ld64((level + 0x30u) & ~15u), hi = g.ld64(((level + 0x30u) & ~15u) + 8u);
        g.st32(group + 8u, cleared);
        g.st64((group + 0x80u) & ~15u, lo);
        g.st64(((group + 0x80u) & ~15u) + 8u, hi);
    }
    else
        call(rdram, ctx, runtime, 0x287850u, {group + 0x50u});

    // the combined colour transform
    const uint32_t scaleOut = stackFrame.at(0), offsetOut = stackFrame.at(0x10);
    float c[4];
    for (uint32_t i = 0; i < 4; ++i)
        c[i] = ldf(scale + 4u * i);
    for (uint32_t i = 0; i < 4; ++i)
        stf(scaleOut + 4u * i, mul_s(ldf(group + 0x90u + 4u * i), c[i]));
    const float k = ldf(reg(ctx, 28) - 0x7F98u);
    for (uint32_t i = 0; i < 4; ++i)
        stf(offsetOut + 4u * i, add_s(mul_s(ldf(group + 0xA0u + 4u * i), mul_s(c[i], k)), ldf(offset + 4u * i)));
    ctx->f[0] = ldf(offset + 8u); // the game's last load into f0

    // the children, sorted by key when asked
    const uint32_t children = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(group + 0xB8u)});
    const uint32_t childrenEnd = children + (g.ld32(group + 0xB4u) << 3);
    if (g.ld32(group + 0xBCu) != 0)
    {
        const uint32_t first = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(group + 0xB8u)});
        const uint32_t end = first + (g.ld32(group + 0xB4u) << 3);
        if (first != end)
        {
            for (uint32_t e = first; e != end; e += 8u)
                g.st32(e + 4u, g.ld32(g.ld32(e) + 4u));
            const uint32_t swapAt = stackFrame.at(0x20);
            for (uint32_t i = first; i < end - 8u; i += 8u)
                for (uint32_t j = i + 8u; j < end; j += 8u)
                    if (static_cast<int32_t>(g.ld32(j + 4u)) < static_cast<int32_t>(g.ld32(i + 4u)))
                    {
                        // ldl / ldr and sdl / sdr pairs: 8 bytes at any alignment
                        auto move8 = [&](uint32_t to, uint32_t from) {
                            const uint32_t lo = g.ld32(from), hi = g.ld32(from + 4u);
                            g.st32(to, lo);
                            g.st32(to + 4u, hi);
                        };
                        move8(swapAt, i);
                        move8(i, j);
                        move8(j, swapAt);
                    }
        }
        g.st32(group + 0xBCu, 0);
    }
    for (uint32_t e = children; e != childrenEnd; e += 8u)
    {
        if (matrixChanged)
        {
            const uint32_t child = g.ld32(e);
            g.st32(child + 8u, g.ld32(child + 8u) | 2u);
        }
        call(rdram, ctx, runtime, 0x289A20u, {g.ld32(e), scaleOut, offsetOut});
    }
    call(rdram, ctx, runtime, 0x287818u);
    return ret(ctx, group);
}
