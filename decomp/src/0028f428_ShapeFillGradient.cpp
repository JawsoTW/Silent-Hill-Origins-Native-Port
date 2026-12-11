// 0x28F428 ShapeFillGradient(shape, paint, geometry, vertexCount, t0 triangleCount): fills a 2D shape into the
// geometry as triangles, coloured by the paint's gradient (and textured when it has a texture).
//   The paint's material (+0x6C) is made when missing (0x257C60, its texture +0x68 set through 0x257DA8, colour
//   the word at 0x6B3990 for a gradient paint (+0x64 bit 0), else the paint's colour +0x60), else its reference
//   count (+0x18) goes up.
//   The shape's contours are a ring from shape +0x14 {points +0, count +4 (-1: +0 is a growable array, 0x24A4A8 /
//   0x24A530), offset width +0x10, next +0x14}; points are 0x18 bytes (x +4, y +8, normal +0xC / +0x10). The
//   counts give the vertices (sum n), triangles (sum n - 3) and the largest n - 3 (the game compares the old value
//   against n, not n - 3), which sizes the shared triangle buffer (0x7070CC, capacity in words at 0x7070D0; made
//   anew through RwEngineInstance +0x10C / +0x108 when too small, a failure gives 0) and clears it (0x3124F4).
//   Per contour: the vertices (from the geometry's vertex / prelit / texture coordinate arrays at *vertexCount) are
//   the points pushed in along their normals by the width, z = *0x706AA8; u / v are their place in the contour's box
//   (0x288DA8); a gradient paint blends its colours (+0 / +0x30, per-u steps +0x18 / +0x48) by u then v into the
//   prelit colour (cvt.w.s per byte), else it is 0xFFFFFFFF; a texture blends the coordinates (+0x10 / +0x40, steps
//   +0x28 / +0x58) the same way. 0x28E858 triangulates into the buffer, and each triangle's three indices (+0, +4,
//   +8, plus the contour's first vertex, 16 bits) and the material go to the geometry (0x2564C0 / 0x2564D8).
//   Last the material is released (0x257D20) and the counts added to *vertexCount / *triangleCount. Returns shape.
// a1-a3 are kept as the game leaves them at the calls (fake callees in the kit hash them); f0 as the game leaves it.
// PS2RECOMP-QUIRK: float subtracts / multiplies / adds / div.s and cvt.w.s through the upper_fpu helpers.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x28F428, ShapeFillGradient, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x1B0); // the game's stack frame: the contour box +0 .. +0x14, the counts +0xB0 .. +0xE8
    constexpr uint32_t kEngine = 0x730FC8u, kBuffer = 0x7070CCu, kCapacity = 0x7070D0u, kDepth = 0x706AA8u;
    const uint32_t shape = arg(ctx, 0), paint = arg(ctx, 1), geometry = arg(ctx, 2);
    const uint32_t vertexCountAt = arg(ctx, 3), triangleCountAt = reg(ctx, 8);
    auto at = [&](uint32_t offset) { return stackFrame.at(offset); };
    auto ldf = [&](uint32_t a) { return fbits(g.ld32(a)); };
    auto stf = [&](uint32_t a, float v) { g.st32(a, std::bit_cast<uint32_t>(v)); };
    g.st32(at(0xB4), shape);
    g.st32(at(0xB8), geometry);
    g.st32(at(0xBC), vertexCountAt);
    g.st32(at(0xC0), triangleCountAt);

    // the paint's material
    uint32_t material = g.ld32(paint + 0x6Cu);
    if (material == 0)
    {
        material = call(rdram, ctx, runtime, 0x257C60u, {});
        g.st32(at(0xC4), material);
        const uint32_t texture = g.ld32(paint + 0x68u);
        setReg(ctx, 5, texture);
        if (texture != 0)
            call(rdram, ctx, runtime, 0x257DA8u, {material, texture});
        if (g.ld32(paint + 0x64u) & 1u)
        {
            const uint32_t colour = g.ld32(0x6B3990u);
            setReg(ctx, 6, 0x6B3990u);
            g.st32(at(0xA0), colour);
            g.st32(material + 4u, colour);
        }
        else
        {
            const uint32_t colour = g.ld32(paint + 0x60u);
            setReg(ctx, 5, material);
            setReg(ctx, 6, colour);
            g.st32(material + 4u, colour);
        }
        g.st32(paint + 0x6Cu, material);
    }
    else
    {
        g.st32(at(0xC4), material);
        g.st16(material + 0x18u, static_cast<uint16_t>(g.ld16(material + 0x18u) + 1u));
        setReg(ctx, 4, material);
    }

    // count the contours' vertices and triangles
    auto countOf = [&](uint32_t contour) {
        const uint32_t n = g.ld32(contour + 4u);
        return n == 0xFFFFFFFFu ? call(rdram, ctx, runtime, 0x24A530u, {g.ld32(contour)}) : n;
    };
    const uint32_t first = g.ld32(shape + 0x14u);
    uint32_t largest = 0, vertices = 0, triangles = 0;
    g.st32(at(0xB0), 0);
    g.st32(at(0xC8), 0);
    g.st32(at(0xCC), 0);
    g.st32(at(0xDC), 0);
    setReg(ctx, 5, shape);
    uint32_t contour = first;
    do
    {
        const uint32_t n = countOf(contour);
        setReg(ctx, 6, triangles);
        triangles = triangles - 3u + n;
        vertices += n;
        g.st32(at(0xCC), triangles);
        g.st32(at(0xC8), vertices);
        if (largest < n)
        {
            largest = n - 3u;
            g.st32(at(0xB0), largest);
        }
        contour = g.ld32(contour + 0x14u);
    } while (contour != g.ld32(shape + 0x14u));

    // the shared triangle buffer
    if (largest != 0)
    {
        if (g.ld32(kCapacity) < largest * 3u)
        {
            if (g.ld32(kBuffer) != 0)
                call(rdram, ctx, runtime, g.ld32(kEngine + 0x10Cu), {g.ld32(kBuffer)});
            g.st32(kCapacity, 0);
            const uint32_t buffer = call(rdram, ctx, runtime, g.ld32(kEngine + 0x108u), {largest * 12u, 0x30190u});
            g.st32(kBuffer, buffer);
            if (buffer == 0)
                return ret(ctx, 0);
            g.st32(kCapacity, largest * 3u);
        }
        g.st32(at(0xDC), g.ld32(kBuffer));
        call(rdram, ctx, runtime, 0x3124F4u, {g.ld32(kBuffer), 0, largest * 12u});
    }
    const float depth = ldf(kDepth);

    if (triangles != 0 && vertices != 0)
    {
        g.st32(at(0xE8), at(0xB0));
        uint32_t base = g.ld32(vertexCountAt);
        const uint32_t morphTarget = g.ld32(geometry + 0x5Cu);
        uint32_t vertexAt = g.ld32(morphTarget + 0x14u) + base * 12u;
        uint32_t triangleAt = g.ld32(geometry + 0x2Cu) + g.ld32(triangleCountAt) * 8u;
        uint32_t prelitAt = g.ld32(geometry + 0x30u) + base * 4u;
        uint32_t uvAt = g.ld32(geometry + 0x34u) + base * 8u;
        g.st32(at(0xD0), vertexAt);
        g.st32(at(0xD4), prelitAt);
        g.st32(at(0xD8), uvAt);
        setReg(ctx, 4, base);
        setReg(ctx, 5, uvAt);
        setReg(ctx, 6, shape);
        setReg(ctx, 7, g.ld32(geometry + 0x2Cu));
        contour = first;
        do
        {
            const float width = ldf(contour + 0x10u);
            const uint32_t points = g.ld32(contour + 4u) == 0xFFFFFFFFu
                                        ? call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(contour)})
                                        : g.ld32(contour);
            const uint32_t n = countOf(contour);
            const uint32_t count = n - 3u;
            g.st32(at(0xE0), count);
            g.st32(at(0xB0), count);
            // the contour's box, from its first point
            ctx->f[0] = ldf(points + 4u);
            stf(at(0), ctx->f[0]);
            stf(at(8), ctx->f[0]);
            ctx->f[0] = ldf(points + 8u);
            stf(at(4), ctx->f[0]);
            stf(at(0xC), ctx->f[0]);
            call(rdram, ctx, runtime, 0x288DA8u, {contour, at(0)});
            const float minX = ldf(at(0)), minY = ldf(at(4));
            const float invWidth = div_s(1.0f, sub_s(ldf(at(8)), minX));
            const float invHeight = div_s(1.0f, sub_s(ldf(at(0xC)), minY));
            stf(at(0x10), invWidth);
            stf(at(0x14), invHeight);

            uint32_t point = points;
            for (uint32_t i = 0; i < n; ++i, point += 0x18u)
            {
                const float pushX = mul_s(ldf(point + 0xCu), width), pushY = mul_s(ldf(point + 0x10u), width);
                const float x = sub_s(ldf(point + 4u), pushX);
                stf(vertexAt, x);
                const float y = sub_s(ldf(point + 8u), pushY);
                stf(vertexAt + 4u, y);
                stf(vertexAt + 8u, depth);
                const float u = mul_s(sub_s(x, ldf(at(0))), ldf(at(0x10)));
                const float dy = sub_s(ldf(vertexAt + 4u), ldf(at(4)));
                const float v = mul_s(dy, ldf(at(0x14)));
                ctx->f[0] = dy;
                if (g.ld32(paint + 0x64u) & 1u)
                {
                    float colour[4];
                    for (uint32_t k = 0; k < 4u; ++k)
                    {
                        const float top = add_s(ldf(paint + 0x30u + 4u * k), mul_s(ldf(paint + 0x48u + 4u * k), u));
                        const float bottom = add_s(ldf(paint + 4u * k), mul_s(ldf(paint + 0x18u + 4u * k), u));
                        colour[k] = add_s(top, mul_s(sub_s(bottom, top), v));
                    }
                    for (uint32_t k = 0; k < 4u; ++k)
                        g.st8(prelitAt + k, static_cast<uint8_t>(cvtws(colour[k])));
                    ctx->f[0] = colour[3];
                }
                else
                    for (uint32_t k = 0; k < 4u; ++k)
                        g.st8(prelitAt + k, 0xFFu);
                prelitAt += 4u;
                if (g.ld32(paint + 0x68u) != 0)
                {
                    float uv[2];
                    for (uint32_t k = 0; k < 2u; ++k)
                    {
                        const float top = add_s(ldf(paint + 0x40u + 4u * k), mul_s(ldf(paint + 0x58u + 4u * k), u));
                        const float bottom = add_s(ldf(paint + 0x10u + 4u * k), mul_s(ldf(paint + 0x28u + 4u * k), u));
                        uv[k] = add_s(top, mul_s(sub_s(bottom, top), v));
                    }
                    stf(uvAt, uv[0]);
                    stf(uvAt + 4u, uv[1]);
                    uvAt += 8u;
                    ctx->f[0] = uv[1];
                }
                vertexAt += 12u;
                setReg(ctx, 7, 0xFFu);
            }
            g.st32(at(0xD0), vertexAt);
            g.st32(at(0xD4), prelitAt);
            g.st32(at(0xD8), uvAt);
            if (n != 0)
            {
                setReg(ctx, 4, points + 8u + 0x18u * n);
                setReg(ctx, 5, vertexAt);
                setReg(ctx, 6, uvAt);
            }
            const uint32_t next = base + n;
            g.st32(at(0xE4), next);
            call(rdram, ctx, runtime, 0x28E858u, {contour, g.ld32(at(0xE8)), g.ld32(at(0xDC))});

            // the triangles, offset by the contour's first vertex
            const uint32_t buffer = g.ld32(at(0xDC));
            for (uint32_t t = 0; t < count; ++t)
            {
                const uint32_t entry = buffer + 12u * t;
                const uint32_t i0 = (g.ld16(entry) + base) & 0xFFFFu, i1 = (g.ld16(entry + 4u) + base) & 0xFFFFu;
                const uint32_t i2 = (g.ld16(entry + 8u) + base) & 0xFFFFu;
                call(rdram, ctx, runtime, 0x2564C0u, {geometry, triangleAt, i0, i1, i2});
                call(rdram, ctx, runtime, 0x2564D8u, {geometry, triangleAt, material});
                triangleAt += 8u;
            }
            if (count == 1u)
                setReg(ctx, 5, count);
            else if (count != 0)
                setReg(ctx, 6, count);
            base = next;
            contour = g.ld32(contour + 0x14u);
        } while (contour != g.ld32(shape + 0x14u));
    }

    call(rdram, ctx, runtime, 0x257D20u, {g.ld32(at(0xC4))});
    g.st32(vertexCountAt, g.ld32(vertexCountAt) + vertices);
    g.st32(triangleCountAt, g.ld32(triangleCountAt) + triangles);
    return ret(ctx, shape);
}
