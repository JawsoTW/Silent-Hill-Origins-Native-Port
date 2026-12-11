// 0x261F38 PushLightConstants(light, matrix, f12, f13): appends a light to the constant buffer whose write cursor
// is the word at 0x6B41BC and quadword count the word at 0x6B41C0 (only while the count is under 0x7C). An empty
// buffer first gets a 4x4 header at the gp-relative cursor (gp-0x6EB4): the matrix's rows with f12 as their w
// (f13 for the last) or, with no matrix, the identity with those w's; the count goes up 4. Then the light: its
// colour (+0x18, three floats) and kind (byte +1) as a quadword, and by kind: 1 (directional) the frame's at
// vector (0x226528(frame +4)+0x20) and 0 (count +2); 2 (ambient) nothing (count +1 into gp-0x6EB0); 0x80 (point)
// the frame's position (+0x30) and the radius (+0x14) (count +2); 0x81 / 0x82 (spot) the position and radius, the
// at vector and the cone (+0x28) (count +3); kind 0 and others stop after the colour. The quadwords after the
// colour are written from the gp-relative cursor for kinds 0x80+. Each word written moves the cursor at 0x6B41BC
// as the original does, and the registers it works in are left as it leaves them.
// 0x50-byte frame: ra +0, s3..s0 +0x10..+0x40.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x261F38, PushLightConstants, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t light = reg(ctx, 4);
    const uint64_t matrix64 = reg64(ctx, 5);
    const uint32_t matrix = static_cast<uint32_t>(matrix64);
    Frame f(ctx, 0x50);
    uint64_t s[8]; // s0-s3
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 4; ++i)
    {
        g.st64(f.at(0x40u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x48u - 0x10u * i), s[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0), ra);
    const uint32_t cursorAt = 0x6B41BCu, countAt = 0x6B41C0u;
    const uint32_t gp = reg(ctx, 28);
    const auto setCursor = [&](uint32_t v) {
        setReg(ctx, 1, 0x6B0000u);
        g.st32(cursorAt, v);
    };
    const auto finish = [&]() {
        std::memcpy(&ctx->r[16], s, sizeof s);
        setReg64(ctx, 31, ra);
        retVoid(ctx);
    };
    const float w = ctx->f[12], wLast = ctx->f[13];
    const uint32_t count = g.ld32(countAt);
    setReg(ctx, 3, count);
    setReg64(ctx, 24, matrix64);
    const uint32_t kind = g.ld8(light + 1u);
    const uint32_t frame = g.ld32(light + 4u);
    setReg(ctx, 25, frame);
    setReg(ctx, 2, count < 0x7Cu ? 1u : 0u);
    if (count >= 0x7Cu)
        return finish();
    if (count == 0)
    {
        // the header
        const uint32_t base = g.ld32(gp - 0x6EB4u);
        const uint32_t v0 = base + 4u;
        if (matrix != 0)
        {
            const auto row = [&](uint32_t k, uint32_t to) { ctx->f[0] = g.ldf(matrix + k); g.stf(to, ctx->f[0]); };
            row(0, base);
            setCursor(v0);
            row(4, v0);
            setCursor(v0 + 4u);
            row(8, v0 + 4u);
            setCursor(v0 + 8u);
            g.stf(v0 + 8u, w);
            setCursor(v0 + 0xCu);
            for (uint32_t r = 1; r < 4; ++r) // rows 1-3 from +0x10 / +0x20 / +0x30
            {
                const uint32_t to = v0 + 0xCu + (r - 1u) * 0x10u;
                row(r * 0x10u, to);
                setCursor(to + 4u);
                row(r * 0x10u + 4u, to + 4u);
                setCursor(to + 8u);
                row(r * 0x10u + 8u, to + 8u);
                setCursor(to + 0xCu);
                g.stf(to + 0xCu, r < 3 ? w : wLast);
                if (r < 3)
                    setCursor(to + 0x10u);
            }
            g.st32(gp - 0x6EB4u, v0 + 0x3Cu);
            setReg(ctx, 2, v0);
            setReg(ctx, 3, v0 + 0x24u);
            setReg(ctx, 4, v0 + 8u);
            setReg(ctx, 5, v0 + 0xCu);
            setReg(ctx, 6, v0 + 0x10u);
            setReg(ctx, 7, v0 + 0x14u);
            for (int r = 8; r <= 15; ++r) // t0-t7: v0+0x18 .. (t3 onwards skip 0x24)
                setReg(ctx, r, v0 + (r <= 10 ? 0x18u + (r - 8) * 4u : 0x28u + (r - 11) * 4u));
            setReg(ctx, 16, v0 + 0x3Cu);
        }
        else
        {
            // the identity, with the w's
            const float one = std::bit_cast<float>(0x3F800000u);
            setReg(ctx, 1, 0x3F800000u);
            ctx->f[0] = one;
            g.stf(base, one);
            for (uint32_t k = 0; k < 15; ++k)
            {
                setCursor(v0 + k * 4u);
                const uint32_t i = k + 1u; // the element index
                if (i == 15)
                    g.stf(v0 + k * 4u, wLast);
                else if (i % 4u == 3u)
                    g.stf(v0 + k * 4u, w);
                else if (i % 5u == 0u)
                    g.stf(v0 + k * 4u, one);
                else
                    g.st32(v0 + k * 4u, 0);
            }
            setCursor(v0 + 0x3Cu);
            setReg(ctx, 2, v0);
            setReg(ctx, 3, v0 + 0x28u);
            setReg(ctx, 4, v0 + 0x38u);
            setReg(ctx, 5, v0 + 0x20u);
            setReg(ctx, 6, v0 + 0x30u);
            setReg(ctx, 7, v0 + 0x1Cu);
            setReg(ctx, 8, v0 + 0x24u);
            setReg(ctx, 9, v0 + 0x2Cu);
            setReg(ctx, 10, v0 + 0x34u);
            setReg(ctx, 11, v0 + 0x3Cu);
        }
        const uint32_t c = g.ld32(countAt) + 4u;
        setReg(ctx, 2, c);
        setReg(ctx, 1, 0x6B0000u);
        g.st32(countAt, c);
    }
    // the frame's at vector (+0x20) and position (+0x30)
    uint32_t pos = 0, at = 0; // t3, t4
    setReg(ctx, 11, 0);
    if (frame != 0)
    {
        setReg(ctx, 4, frame);
        call(rdram, ctx, runtime, 0x226528u);
        pos = reg(ctx, 2) + 0x30u;
        at = reg(ctx, 2) + 0x20u;
        setReg(ctx, 11, pos);
        setReg(ctx, 12, at);
    }
    else
        setReg(ctx, 12, 0);
    // the colour and kind
    const uint32_t colour = light + 0x18u;
    setReg(ctx, 3, g.ld32(cursorAt));
    setReg(ctx, 4, 2);
    ctx->f[0] = g.ldf(colour);
    g.stf(g.ld32(cursorAt), ctx->f[0]);
    ctx->f[0] = g.ldf(colour + 4u);
    g.stf(g.ld32(cursorAt) + 4u, ctx->f[0]);
    ctx->f[1] = g.ldf(colour + 8u);
    g.stf(g.ld32(cursorAt) + 8u, ctx->f[1]);
    setReg(ctx, 2, g.ld32(cursorAt));
    setReg(ctx, 3, g.ld32(cursorAt));
    g.st32(g.ld32(cursorAt) + 0xCu, kind);
    // the vector quadwords: {v.x, v.y, v.z, last} from 'to'
    const auto quad = [&](uint32_t to, uint32_t v, bool lastIsWord, uint32_t last, uint32_t step) {
        ctx->f[0] = g.ldf(v);
        g.stf(to, ctx->f[0]);
        setCursor(to + 4u);
        ctx->f[0] = g.ldf(v + 4u);
        g.stf(to + 4u, ctx->f[0]);
        setCursor(to + 8u);
        ctx->f[0] = g.ldf(v + 8u);
        g.stf(to + 8u, ctx->f[0]);
        setCursor(to + 0xCu);
        if (lastIsWord)
            g.st32(to + 0xCu, last);
        else
        {
            ctx->f[0] = g.ldf(last);
            g.stf(to + 0xCu, ctx->f[0]);
        }
        setCursor(to + step);
    };
    if (kind == 2)
    {
        // ambient
        const uint32_t cur = g.ld32(cursorAt) + 0x10u, c = g.ld32(countAt) + 1u;
        setReg(ctx, 2, cur);
        setReg(ctx, 3, c);
        setCursor(cur);
        g.st32(gp - 0x6EB0u, c);
        return finish();
    }
    if (kind < 3)
    {
        setReg(ctx, 2, 1);
        if (kind != 1)
            return finish();
        // directional: the at vector
        const uint32_t v0 = g.ld32(cursorAt);
        setReg(ctx, 2, v0);
        setCursor(v0 + 0x10u);
        quad(v0 + 0x10u, at, true, 0, 0x10u);
        setReg(ctx, 3, v0 + 0x1Cu);
        setReg(ctx, 4, v0 + 0x14u);
        setReg(ctx, 5, v0 + 0x18u);
        setReg(ctx, 6, v0 + 0x20u);
        const uint32_t c = g.ld32(countAt) + 2u;
        setReg(ctx, 2, c);
        setReg(ctx, 1, 0x6B0000u);
        g.st32(countAt, c);
        return finish();
    }
    setReg(ctx, 2, 0x80);
    const uint32_t v0 = g.ld32(gp - 0x6EB4u);
    if (kind != 0x80)
    {
        setReg(ctx, 2, kind < 0x80u ? 1u : 0u);
        if (kind < 0x80u)
            return finish();
        setReg(ctx, 2, kind < 0x83u ? 1u : 0u);
        setReg(ctx, 2, v0);
        if (kind >= 0x83u)
            return finish();
    }
    setReg(ctx, 2, v0);
    setCursor(v0 + 0x10u);
    // point: the position and radius; spot: then the at vector and the cone
    quad(v0 + 0x10u, pos, false, light + 0x14u, 0x10u);
    setReg(ctx, 3, v0 + 0x1Cu);
    setReg(ctx, 4, v0 + 0x14u);
    setReg(ctx, 5, v0 + 0x18u);
    setReg(ctx, 6, v0 + 0x20u);
    uint32_t add = 2;
    if (kind != 0x80)
    {
        quad(v0 + 0x20u, at, false, light + 0x28u, 0x10u);
        setReg(ctx, 7, v0 + 0x24u);
        setReg(ctx, 8, v0 + 0x28u);
        setReg(ctx, 9, v0 + 0x2Cu);
        setReg(ctx, 10, v0 + 0x30u);
        add = 3;
    }
    const uint32_t c = g.ld32(countAt) + add;
    setReg(ctx, 2, c);
    setReg(ctx, 1, 0x6B0000u);
    g.st32(countAt, c);
    finish();
}
