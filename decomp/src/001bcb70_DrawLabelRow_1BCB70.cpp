// 0x1BCB70 DrawLabelRow(boxes, view, ids, table, on, node, mode, grey, top, above, topName): draws a row of up to five
// menu labels around the current node with DrawLabelPair_1BD470 (scale 1 / view+0x80). Nothing when on is 0. A label
// is highlighted when its node's item (+0x54 == 14: IsTarget1B88 0x191148 in [0x338B2C]) is the target, else when it
// is [0x338B2C]+0x6C. With [mode] == 1 only the centre label (row 2, the name of ids[2]) is drawn. Otherwise, when top
// is set, the top label (topName, from the table) is drawn first for the node two back (above) or two ahead (row 4)
// of the current one; then the two nodes back (+8 chain, rows 1 and 0) and the two ahead (+4 chain, rows 3 and 4) are
// drawn (row 4 before 3) with the names of ids[row] (table entries of 8 bytes, name at +8), and the centre last.
// Returns what the last DrawLabelPair returned (v0 as it was, f0 = 1, when on is 0).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x1BCB70, DrawLabelRow, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t boxes = arg(ctx, 0), view = arg(ctx, 1), on = arg(ctx, 4), node = arg(ctx, 5);
    const uint32_t modeAt = arg(ctx, 6), grey = arg(ctx, 7);
    const uint32_t callerSp = static_cast<uint32_t>(reg64(ctx, 29));
    const uint32_t top = g.ld32(callerSp), above = g.ld32(callerSp + 8u), topName = g.ld32(callerSp + 0x10u);
    const Frame frame(ctx, 0x100);
    const uint32_t sp = frame.at(0);
    const int saves[10][2] = {{16, 0xE0}, {21, 0x90}, {22, 0x80}, {23, 0x70}, {17, 0xD0},
                              {18, 0xC0}, {19, 0xB0}, {20, 0xA0}, {30, 0x60}, {31, 0x50}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0xF0u), ctx->f[20]);
    const auto finish = [&]() {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ctx->f[20] = g.ldf(frame.at(0xF0u));
        retVoid(ctx); // v0 as the last call (or the caller) left it
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    constexpr uint32_t kItem = 0x338B2Cu, kIsTarget = 0x191148u, kDraw = 0x1BD470u;
    g.st32(sp + 0x40u, arg(ctx, 2));
    g.st32(sp + 0x44u, arg(ctx, 3));
    ctx->f[0] = 1.0f;
    // PS2RECOMP-QUIRK: div.s (by a zero view+0x80) with host float rules
    const float scale = div_s(1.0f, g.ldf(view + 0x80u));
    if (on == 0)
        return finish();

    // IsTarget1B88 on the node's item
    const auto isTarget = [&](uint32_t cur) {
        setReg(ctx, 4, g.ld32(kItem));
        setReg(ctx, 5, cur);
        return callAt(kIsTarget);
    };
    const auto highlight = [&](uint32_t cur) { // t0: the call's answer, or 1 / 0 by the plain compare
        if (g.ld32(cur + 0x54u) == 0xEu)
            return isTarget(cur);
        return g.ld32(g.ld32(kItem) + 0x6Cu) == cur ? 1u : 0u;
    };
    const auto nameOf = [&](uint32_t id) { // the table entry's name, or 0
        const uint32_t e = g.ld32(id * 8u + g.ld32(sp + 0x44u));
        return e != 0 ? g.ld32(e + 8u) : 0u;
    };
    const auto draw = [&](uint32_t name, uint32_t row, uint32_t lit, uint32_t fromTable) {
        setReg(ctx, 4, boxes);
        setReg(ctx, 5, name);
        setReg(ctx, 6, row);
        setReg(ctx, 7, grey);
        setReg(ctx, 8, lit);
        setReg(ctx, 9, fromTable);
        ctx->f[12] = scale;
        callAt(kDraw);
    };

    setReg(ctx, 9, 1u);
    if (g.ld32(modeAt) == 1u) // the centre only
    {
        const uint32_t lit = highlight(g.ld32(node));
        draw(nameOf(g.ld32(g.ld32(sp + 0x40u) + 8u)), 2u, lit, 0u);
        return finish();
    }
    if (top != 0) // the top label, for the node two back or two ahead
    {
        const uint32_t chain = above != 0 ? 8u : 4u;
        const uint32_t far = g.ld32(g.ld32(g.ld32(node + chain) + chain) + chain);
        uint32_t lit = 0;
        if (far != 0)
            lit = highlight(g.ld32(far));
        draw(topName, above != 0 ? 0u : 4u, lit, 1u);
    }
    setReg(ctx, 4, sp);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 0x14u);
    callAt(0x3124F4u); // memset: the drawn flags sp+0..
    setReg(ctx, 4, sp + 0x20u);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 0x14u);
    callAt(0x3124F4u); // and the highlights sp+0x20..
    // the chain at +8 (back) fills rows 1 then 0, the one at +4 (ahead) rows 3 then 4
    const auto walk = [&](uint32_t link, int32_t row, int32_t step, int32_t stop) {
        uint32_t at = g.ld32(node + link);
        if (at == 0)
            return;
        g.st32(sp + 4u * static_cast<uint32_t>(row), 1u);
        for (;;)
        {
            const uint32_t cur = g.ld32(at);
            if (g.ld32(cur + 0x54u) == 0xEu)
                g.st32(sp + 0x20u + 4u * static_cast<uint32_t>(row), isTarget(cur));
            else if (g.ld32(g.ld32(kItem) + 0x6Cu) == cur)
                g.st32(sp + 0x20u + 4u * static_cast<uint32_t>(row), 1u);
            at = g.ld32(at + link);
            row += step;
            if (at == 0 || row == stop)
                return;
            g.st32(sp + 4u * static_cast<uint32_t>(row), 1u);
        }
    };
    walk(8u, 1, -1, -1);
    for (uint32_t row = 0; row < 2u; ++row)
        if (g.ld32(sp + 4u * row) != 0)
        {
            const uint32_t name = nameOf(g.ld32(g.ld32(sp + 0x40u) + 4u * row));
            draw(name, row, g.ld32(sp + 0x20u + 4u * row), 0u);
            g.st32(sp + 4u * row, 0u);
            g.st32(sp + 0x20u + 4u * row, 0u);
        }
    walk(4u, 3, 1, 5);
    for (uint32_t row = 4; row >= 3u; --row)
        if (g.ld32(sp + 4u * row) != 0)
        {
            const uint32_t name = nameOf(g.ld32(g.ld32(sp + 0x40u) + 4u * row));
            draw(name, row, g.ld32(sp + 0x20u + 4u * row), 0u);
        }
    const uint32_t lit = highlight(g.ld32(node));
    draw(nameOf(g.ld32(g.ld32(sp + 0x40u) + 8u)), 2u, lit, 0u);
    return finish();
}
