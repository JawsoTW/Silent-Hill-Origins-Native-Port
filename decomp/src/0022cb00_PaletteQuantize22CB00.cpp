// 0x22CB00 PaletteQuantize22CB00(palette, count, quant) (RenderWare's palette quantiser: picks up to count colours
// for the colour tree at quant + 0x4000, the tree depth at gp - 0x7C08). A zero colour is added to the tree
// (0x22C858(tree, &zero, depth)) and the count palette entries are cleared. When the tree has no more than count
// leaves (0x22C990), they are numbered straight into the palette (0x22CA10(tree, palette, 0, depth)) and that
// leaf count is returned.
// Otherwise boxes are cut (median cut): box 0 (quant + 0, 0x20 bytes: four minimums 0, four sizes 1 << depth) gets
// its stats (0x22C4E0(quant + 0x2400 + 0x1C * i, tree, box)), its error at +0x14 of those stats copied to the
// error list at quant + 0x2000. Then for each new box i from 1 up to count: the box with the largest error so far
// (the first of equals, only errors above 0) is split into itself and box i (0x22C6E0); both get new stats and
// errors. A box that would not split gets error 0 and the same i is tried again; when no box has an error above 0 the
// cutting stops. Each box is then turned into its palette colour (0x22C270(tree, box, i), 0x22BC38(&palette[i],
// stats)). Returns count.
// PS2RECOMP-QUIRK: the error compare (c.lt.s) follows IEEE rules as PS2Recomp does (NaN never larger, denormals
// not 0); the EE FPU has no NaN / denormals.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x22CB00, PaletteQuantize22CB00, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xC0);
    static const uint32_t kSave[9] = {0xB0, 0xA0, 0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30}; // s0-s7, fp
    auto saved = [](int i) { return i < 8 ? 16 + i : 30; };
    const uint32_t palette = reg(ctx, 4), quant = reg(ctx, 6);
    const uint32_t zero = frame.at(0), paletteAt = frame.at(0x10), countAt = frame.at(0x14), resultAt = frame.at(0x18);
    g.st32(countAt, reg(ctx, 5));
    g.st32(paletteAt, palette);
    for (int i = 0; i < 9; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[saved(i)], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    // the s registers as the game keeps them: callees save them where later stack reads can see them
    auto s = [&](int n, uint32_t v) { setReg64(ctx, 16 + n, sext(v)); };
    setReg64(ctx, 18, reg64(ctx, 6));
    const uint32_t gp = reg(ctx, 28);
    auto depth = [&]() { return g.ld32(gp - 0x7C08u); };
    auto tree = [&]() { return g.ld32(quant + 0x4000u); };
    auto count = [&]() { return static_cast<int32_t>(g.ld32(countAt)); };
    const uint32_t errors = quant + 0x2000u, stats = quant + 0x2400u;
    auto box = [&](int32_t i) { return quant + 32u * static_cast<uint32_t>(i); };
    auto statsOf = [&](int32_t i) { return stats + 0x1Cu * static_cast<uint32_t>(i); };

    call(rdram, ctx, runtime, 0x3124F4u, {zero, 0, 4});
    call(rdram, ctx, runtime, 0x22C858u, {tree(), zero, depth()});
    if (count() > 0)
    {
        uint32_t p = g.ld32(paletteAt);
        for (int32_t n = count(); n != 0; --n, p += 4u)
            for (uint32_t k = 0; k < 4; ++k)
                g.st8(p + k, 0);
        s(1, 0);
    }
    g.st32(resultAt, g.ld32(countAt));
    const int32_t leaves = static_cast<int32_t>(call(rdram, ctx, runtime, 0x22C990u, {tree(), depth()}));
    if (!(static_cast<int32_t>(g.ld32(resultAt)) < leaves)) // room for every leaf
    {
        g.st32(resultAt, static_cast<uint32_t>(leaves));
        call(rdram, ctx, runtime, 0x22CA10u, {tree(), g.ld32(paletteAt), 0, depth()});
    }
    else
    {
        g.st32(quant, 0);
        for (uint32_t k = 1; k < 4; ++k)
            g.st32(quant + 4u * k, 0);
        for (uint32_t k = 0; k < 4; ++k)
            g.st32(quant + 0x10u + 4u * k, 1u << (depth() & 31u));
        s(1, 1);
        setReg(ctx, 7, 1u << (depth() & 31u)); // a3: what the last sllv left
        call(rdram, ctx, runtime, 0x22C4E0u, {stats, tree(), quant});
        float f0;
        std::memcpy(&f0, &rdram[stats + 0x14u], 4);
        ctx->f[0] = f0;
        std::memcpy(&rdram[errors], &f0, 4);

        int32_t i = 1;
        if (i < static_cast<int32_t>(g.ld32(resultAt)))
        {
            g.st32(frame.at(0x1C), stats + 0x14u);
            setReg64(ctx, 30, sext(errors));
            for (;;)
            {
                s(5, 0xFFFFFFFFu);
                int32_t worst = -1; // the first box with the largest error above 0
                float most = 0.0f;
                for (int32_t k = 0; k < i; ++k)
                {
                    float e;
                    std::memcpy(&e, &rdram[errors + 4u * static_cast<uint32_t>(k)], 4);
                    ctx->f[0] = e;
                    if (most < e)
                    {
                        most = e;
                        worst = k;
                    }
                }
                ctx->f[1] = most;
                s(5, static_cast<uint32_t>(worst));
                s(7, 0x1C);
                if (worst == -1)
                    break;
                s(3, box(worst));
                s(6, 0x1Cu * static_cast<uint32_t>(worst));
                s(4, box(i));
                s(0, statsOf(worst));
                if (call(rdram, ctx, runtime, 0x22C6E0u, {tree(), statsOf(worst), box(worst), box(i)}) == 0)
                {
                    g.st32(errors + 4u * static_cast<uint32_t>(worst), 0); // will not split: try i again
                    --i;
                    s(1, static_cast<uint32_t>(i));
                }
                else
                {
                    call(rdram, ctx, runtime, 0x22C4E0u, {statsOf(worst), tree(), box(worst)});
                    s(0, 0x1Cu * static_cast<uint32_t>(i));
                    call(rdram, ctx, runtime, 0x22C4E0u, {statsOf(i), tree(), box(i)});
                    float e;
                    std::memcpy(&e, &rdram[statsOf(worst) + 0x14u], 4);
                    std::memcpy(&rdram[errors + 4u * static_cast<uint32_t>(worst)], &e, 4);
                    s(0, statsOf(i) + 0x14u);
                    std::memcpy(&e, &rdram[statsOf(i) + 0x14u], 4);
                    ctx->f[0] = e;
                    std::memcpy(&rdram[errors + 4u * static_cast<uint32_t>(i)], &e, 4);
                }
                ++i;
                s(1, static_cast<uint32_t>(i));
                if (!(i < count()))
                    break;
            }
            s(5, 0xFFFFFFFFu);
        }

        s(1, 0);
        if (count() > 0)
        {
            uint32_t entry = g.ld32(paletteAt);
            for (int32_t k = 0; k < count(); ++k, entry += 4u)
            {
                s(4, entry);
                s(3, statsOf(k));
                s(0, box(k) + 0x20u);
                call(rdram, ctx, runtime, 0x22C270u, {tree(), box(k), static_cast<uint32_t>(k)});
                s(1, static_cast<uint32_t>(k + 1));
                call(rdram, ctx, runtime, 0x22BC38u, {entry, statsOf(k)});
                s(3, statsOf(k + 1));
            }
        }
    }
    for (int i = 0; i < 9; ++i)
        std::memcpy(&ctx->r[saved(i)], &rdram[frame.at(kSave[i])], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x20)));
    setReg(ctx, 2, g.ld32(resultAt));
    ctx->pc = reg(ctx, 31);
}
