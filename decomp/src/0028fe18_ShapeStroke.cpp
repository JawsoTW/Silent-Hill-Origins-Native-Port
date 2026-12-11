// 0x28FE18 ShapeStroke(shape, paint, geometry, vertexCount, t0 triangleCount): strokes a 2D shape's contours into
// the geometry as strips of quads, coloured along their length by the paint's gradient. The sibling of 0x28F428
// ShapeFillGradient.
//   The paint's material (+0x6C) is made when missing (0x257C60, its texture +0x68 set through 0x257DA8, colour
//   the word at 0x6B3A10 for a gradient paint (+0x64 bit 0), else the paint's colour +0x60), else its reference
//   count (+0x18) goes up.
//   The shape's contours are a ring from shape +0x14 {points +0, count +4 (-1: +0 is a growable array, 0x24A4A8 /
//   0x24A530), offset +0x10, next +0x14}; points are 0x18 bytes (x +4, y +8, normal +0xC / +0x10, distance along
//   the contour +0x14). A contour of n points gives 2n vertices and 2n - 2 triangles.
//   Per point two vertices from the geometry's arrays at *vertexCount: the point pushed in by half width (paint
//   +0x70) + offset and pushed out by half width - offset along its normal, z = *0x706AA8. t = distance / the last
//   point's distance; a gradient paint gives the first colour +0 + t * step +0x18 and the second +0x30 + t * +0x48
//   (cvt.w.s per byte), else 0xFFFFFFFF; paint +0x64 bit 1 gives texture coordinates +0x10 + t * +0x28 and
//   +0x40 + t * +0x58. Quad q (first vertex A = base + 2q) is the triangles (A, A+1, A+2) and (A+1, A+3, A+2), each
//   set with the material (0x2564C0 / 0x2564D8).
//   Last the material is released (0x257D20) and the counts added to *vertexCount / *triangleCount. Returns shape.
// a0-a3 are kept as the game leaves them at the calls; f0 as the game leaves it.
// PS2RECOMP-QUIRK: float multiplies / adds / subtracts / div.s and cvt.w.s through the upper_fpu helpers.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x28FE18, ShapeStroke, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x150); // the game's stack frame: the counts and pointers +0x40 .. +0x80
    const uint32_t shape = arg(ctx, 0), paint = arg(ctx, 1), geometry = arg(ctx, 2);
    const uint32_t vertexCountAt = arg(ctx, 3), triangleCountAt = reg(ctx, 8);
    auto at = [&](uint32_t offset) { return stackFrame.at(offset); };
    auto ldf = [&](uint32_t a) { return fbits(g.ld32(a)); };
    auto stf = [&](uint32_t a, float v) { g.st32(a, std::bit_cast<uint32_t>(v)); };
    g.st32(at(0x40), shape);
    g.st32(at(0x44), geometry);
    g.st32(at(0x48), vertexCountAt);
    g.st32(at(0x4C), triangleCountAt);

    // the paint's material
    uint32_t material = g.ld32(paint + 0x6Cu);
    if (material == 0)
    {
        material = call(rdram, ctx, runtime, 0x257C60u, {});
        g.st32(at(0x58), material);
        const uint32_t texture = g.ld32(paint + 0x68u);
        setReg(ctx, 5, texture);
        if (texture != 0)
            call(rdram, ctx, runtime, 0x257DA8u, {material, texture});
        if (g.ld32(paint + 0x64u) & 1u)
        {
            const uint32_t colour = g.ld32(0x6B3A10u);
            setReg(ctx, 6, 0x6B3A10u);
            g.st32(at(0x30), colour);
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
        g.st32(at(0x58), material);
        g.st16(material + 0x18u, static_cast<uint16_t>(g.ld16(material + 0x18u) + 1u));
        setReg(ctx, 4, material);
    }

    // count the contours' vertices (2n) and triangles (2n - 2)
    const uint32_t first = g.ld32(shape + 0x14u);
    uint32_t vertices = 0, triangles = 0;
    g.st32(at(0x60), 0);
    g.st32(at(0x64), 0);
    setReg(ctx, 5, first);
    uint32_t contour = first;
    do
    {
        g.st32(at(0x50), contour);
        setReg(ctx, 6, contour);
        uint32_t n = g.ld32(contour + 4u);
        if (n == 0xFFFFFFFFu)
            n = call(rdram, ctx, runtime, 0x24A530u, {g.ld32(contour)});
        triangles = triangles - 2u + n * 2u;
        vertices += n * 2u;
        g.st32(at(0x64), triangles);
        g.st32(at(0x60), vertices);
        contour = g.ld32(contour + 0x14u);
        setReg(ctx, 4, contour);
        setReg(ctx, 5, shape);
        setReg(ctx, 6, g.ld32(shape + 0x14u));
    } while (contour != g.ld32(shape + 0x14u));
    const float halfWidth = ldf(paint + 0x70u), depth = ldf(0x706AA8u);

    if (triangles != 0 && vertices != 0)
    {
        uint32_t base = g.ld32(vertexCountAt);
        uint32_t vertexAt = g.ld32(g.ld32(geometry + 0x5Cu) + 0x14u) + base * 12u;
        uint32_t triangleAt = g.ld32(geometry + 0x2Cu) + g.ld32(triangleCountAt) * 8u;
        uint32_t prelitAt = g.ld32(geometry + 0x30u) + base * 4u;
        uint32_t uvAt = g.ld32(geometry + 0x34u) + base * 8u;
        g.st32(at(0x68), vertexAt);
        g.st32(at(0x54), triangleAt);
        g.st32(at(0x6C), prelitAt);
        g.st32(at(0x70), uvAt);
        setReg(ctx, 4, base);
        setReg(ctx, 5, uvAt);
        setReg(ctx, 6, prelitAt);
        setReg(ctx, 7, base * 8u);
        contour = first;
        do
        {
            g.st32(at(0x50), contour);
            setReg(ctx, 6, contour);
            const float offset = ldf(contour + 0x10u);
            const uint32_t points = g.ld32(contour + 4u) == 0xFFFFFFFFu
                                        ? call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(contour)})
                                        : g.ld32(contour);
            uint32_t n = g.ld32(contour + 4u);
            if (n == 0xFFFFFFFFu)
            {
                setReg(ctx, 5, contour);
                n = call(rdram, ctx, runtime, 0x24A530u, {g.ld32(contour)});
            }
            else
                setReg(ctx, 4, 0xFFFFFFFFu);
            const uint32_t quads = n - 1u;
            g.st32(at(0x5C), 0);
            g.st32(at(0x74), quads);
            ctx->f[0] = ldf(points + n * 0x18u - 4u); // the last point's distance
            const float invLength = div_s(1.0f, ctx->f[0]);
            setReg(ctx, 4, quads);

            // one side of a point: pushed by `push` (subtracted from the point for the first side, added for
            // the second), the colours / texture coordinates from the paint's fields at `colour` / `uv`
            auto side = [&](uint32_t point, float push, bool inward, uint32_t colour, uint32_t colourStep, uint32_t uv,
                            uint32_t uvStep) {
                const float pushX = mul_s(ldf(point + 0xCu), push), pushY = mul_s(ldf(point + 0x10u), push);
                const float x = inward ? sub_s(ldf(point + 4u), pushX) : add_s(ldf(point + 4u), pushX);
                stf(vertexAt, x);
                const float y = inward ? sub_s(ldf(point + 8u), pushY) : add_s(ldf(point + 8u), pushY);
                stf(vertexAt + 4u, y);
                stf(vertexAt + 8u, depth);
                ctx->f[0] = pushY;
                if (g.ld32(paint + 0x64u) & 1u)
                {
                    float c[4];
                    for (uint32_t k = 0; k < 4u; ++k)
                        c[k] = mul_s(ldf(paint + colourStep + 4u * k), mul_s(ldf(point + 0x14u), invLength));
                    for (uint32_t k = 0; k < 4u; ++k)
                        c[k] = add_s(ldf(paint + colour + 4u * k), c[k]);
                    for (uint32_t k = 0; k < 4u; ++k)
                        g.st8(prelitAt + k, static_cast<uint8_t>(cvtws(c[k])));
                    ctx->f[0] = c[3];
                }
                else
                    for (uint32_t k = 0; k < 4u; ++k)
                        g.st8(prelitAt + k, 0xFFu);
                prelitAt += 4u;
                g.st32(at(0x6C), prelitAt);
                if (g.ld32(paint + 0x64u) & 2u)
                {
                    const float s = mul_s(ldf(paint + uvStep), mul_s(ldf(point + 0x14u), invLength));
                    const float t = mul_s(ldf(paint + uvStep + 4u), mul_s(ldf(point + 0x14u), invLength));
                    ctx->f[0] = add_s(ldf(paint + uv + 4u), t);
                    stf(uvAt, add_s(ldf(paint + uv), s));
                    stf(uvAt + 4u, ctx->f[0]);
                    uvAt += 8u;
                    g.st32(at(0x70), uvAt);
                }
                vertexAt += 12u;
                g.st32(at(0x68), vertexAt);
            };
            uint32_t point = points;
            for (uint32_t i = 0; i < n; ++i, point += 0x18u)
            {
                side(point, add_s(halfWidth, offset), true, 0x00u, 0x18u, 0x10u, 0x28u);
                side(point, sub_s(halfWidth, offset), false, 0x30u, 0x48u, 0x40u, 0x58u);
                g.st32(at(0x5C), i + 1u);
            }
            if (n != 0)
            {
                setReg(ctx, 4, point + 0x14u);
                setReg(ctx, 5, prelitAt);
                setReg(ctx, 6, vertexAt);
                setReg(ctx, 7, uvAt);
            }
            const uint32_t next = base + n * 2u;
            g.st32(at(0x78), next);
            g.st32(at(0x5C), 0);

            // the quads: (A, A+1, A+2) and (A+1, A+3, A+2), A = base + 2q
            for (uint32_t q = 0; q < quads; ++q)
            {
                const uint32_t a = base + 2u * q;
                call(rdram, ctx, runtime, 0x2564C0u,
                     {geometry, triangleAt, a & 0xFFFFu, (a + 1u) & 0xFFFFu, (a + 2u) & 0xFFFFu});
                call(rdram, ctx, runtime, 0x2564D8u, {geometry, triangleAt, material});
                call(rdram, ctx, runtime, 0x2564C0u,
                     {geometry, triangleAt + 8u, (a + 1u) & 0xFFFFu, (a + 3u) & 0xFFFFu, (a + 2u) & 0xFFFFu});
                call(rdram, ctx, runtime, 0x2564D8u, {geometry, triangleAt + 8u, material});
                triangleAt += 0x10u;
                g.st32(at(0x54), triangleAt);
                g.st32(at(0x5C), q + 1u);
            }
            if (quads > 1u)
            {
                setReg(ctx, 4, base + 2u * quads + 1u);
                setReg(ctx, 5, quads);
            }
            base = next;
            contour = g.ld32(contour + 0x14u);
        } while (contour != g.ld32(shape + 0x14u));
    }

    call(rdram, ctx, runtime, 0x257D20u, {g.ld32(at(0x58))});
    g.st32(vertexCountAt, g.ld32(vertexCountAt) + vertices);
    g.st32(triangleCountAt, g.ld32(triangleCountAt) + triangles);
    return ret(ctx, shape);
}
