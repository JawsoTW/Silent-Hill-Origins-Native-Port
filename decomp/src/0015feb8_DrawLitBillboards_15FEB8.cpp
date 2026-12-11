// 0x15FEB8 DrawLitBillboards_15FEB8(cloud, scene): draws the cloud's points (+0x6C, 16 bytes each, count +0x70) as
// camera-facing quads lit by the first light of the list at 0x33847C (linked by +0xEC) whose +0x100 is set; without
// points or such a light nothing is drawn. Like DrawBillboards_15FA68, each point is raised by +0x40->+0x44, kept
// past the camera's near distance and faded in over the first 0.5 past it and over the height bands (+0x80 at the
// bottom, up to +0x78 at the top). The light's matrix (light+0x40 -> +0x10) adds a spot: the point's offset from
// the light is projected on its rows; behind the light the quad is dark, else its brightness falls off with the
// distance along the light (1 - d / +0x74) and with the projected spread (d + 0.03 in the divide; out past a squared
// radius of 0.5 it is dark). Quads with some brightness get a grey level of brightness * +0x7C (SoftFloatToUInt) and
// are two 0x24-byte vertices at the point minus / plus (right + up) * +0x84. Every 0x300 quads the packet is sent
// (SendPacketToGs(packet, 0x600, 0, 0x19), func_248250(7) and ClearCurrentRecord48 when it took it), and once more
// for the rest. Returns the last value left in v0 (0x730000 without a light).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x15FEB8, DrawLitBillboards_15FEB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cloud = arg(ctx, 0), scene = arg(ctx, 1);
    const Frame frame(ctx, 0xD970);
    const uint32_t right = frame.at(0), up = frame.at(0x10), at = frame.at(0x20), side = frame.at(0x30);
    const uint32_t rise = frame.at(0x40), corner = frame.at(0x50), hit = frame.at(0x60), packet = frame.at(0x70);
    const uint32_t point = frame.at(0xD870), offset = frame.at(0xD880), work = frame.at(0xD890);
    const auto copy3 = [&](uint32_t to, uint32_t from) {
        g.stu64(to, g.ldu64(from));
        g.st32(to + 8, g.ld32(from + 8));
    };
    const auto send = [&](uint32_t quads) {
        const uint32_t took = call(rdram, ctx, runtime, 0x247FA8u, {packet, quads * 2, 0, 0x19}); // SendPacketToGs
        if (took == 0)
            return took;
        call(rdram, ctx, runtime, 0x248250u, {7});
        return call(rdram, ctx, runtime, 0x248058u, {}); // ClearCurrentRecord48
    };

    if (g.ld32(cloud + 0x6C) == 0)
        return ret(ctx, 0);
    uint32_t light = 0;
    for (uint32_t l = g.ld32(0x33847Cu); l != 0; l = g.ld32(l + 0xEC))
        if (g.ld32(l + 0x100) != 0)
        {
            light = l;
            break;
        }
    if (light == 0)
        return ret(ctx, 0x730000u);

    // PS2RECOMP-QUIRK: mul.s / add.s / sub.s / div.s / neg.s / c.lt.s go through the recompiler's FPU helpers.
    const float half = fbits(0x3F000000u), one = fbits(0x3F800000u), zero = 0.0f;
    const uint32_t camera = g.ld32(0x730FC8u);
    const uint32_t cameraMatrix = g.ld32(camera + 4);
    copy3(right, cameraMatrix + 0x10);
    copy3(up, cameraMatrix + 0x20);
    copy3(at, cameraMatrix + 0x30);
    const float facing = add_s(add_s(mul_s(g.ldf(cameraMatrix + 0x40), g.ldf(at)), mul_s(g.ldf(cameraMatrix + 0x44), g.ldf(at + 4))),
                               mul_s(g.ldf(cameraMatrix + 0x48), g.ldf(at + 8)));
    const float nearest = g.ldf(camera + 0x80);
    const float fadeEnd = add_s(nearest, half);
    const uint32_t lamp = g.ld32(light + 0x40) + 0x10;
    const float shift = neg_s(facing);
    call(rdram, ctx, runtime, 0x3124F4u, {hit, 0, 0xC}); // memset
    const float size = g.ldf(cloud + 0x84);
    for (uint32_t c = 0; c < 3; ++c)
        g.stf(side + 4 * c, mul_s(g.ldf(right + 4 * c), size));
    for (uint32_t c = 0; c < 3; ++c)
        g.stf(rise + 4 * c, mul_s(g.ldf(up + 4 * c), size));
    for (uint32_t c = 0; c < 3; ++c)
        g.stf(corner + 4 * c, add_s(g.ldf(rise + 4 * c), g.ldf(side + 4 * c)));
    const float raise = g.ldf(g.ld32(cloud + 0x40) + 0x44);
    if (const uint32_t other = g.ld32(scene + 0x14); other != 0)
        copy3(hit, g.ld32(other + 0x40) + 0x40);
    const float upper = sub_s(g.ldf(cloud + 0x78), g.ldf(cloud + 0x80));
    ctx->f[0] = g.ldf(cloud + 0x78);
    const int32_t count = int32_t(g.ld32(cloud + 0x70));
    if (count <= 0)
        return ret(ctx, uint32_t(count));

    uint32_t quads = 0, vertex = packet, v0 = 0;
    for (int32_t k = 0; k < int32_t(g.ld32(cloud + 0x70)); ++k)
    {
        copy3(point, g.ld32(cloud + 0x6C) + 0x10 * uint32_t(k));
        const float height = g.ldf(point + 4), x = g.ldf(point), z = g.ldf(point + 8);
        const float y = add_s(height, raise);
        g.stf(point + 4, y);
        const float dot = add_s(add_s(mul_s(x, g.ldf(at)), mul_s(y, g.ldf(at + 4))), mul_s(z, g.ldf(at + 8)));
        const float depth = add_s(dot, shift);
        ctx->f[12] = height; // left in f12 / f13, seen by the last send
        ctx->f[13] = depth;
        ctx->f[0] = dot;
        if (!lt_s(nearest, depth))
            continue;

        const float rx = sub_s(x, g.ldf(lamp + 0x30)), ry = sub_s(y, g.ldf(lamp + 0x34)), rz = sub_s(z, g.ldf(lamp + 0x38));
        g.stf(offset, rx);
        g.stf(offset + 4, ry);
        g.stf(offset + 8, rz);
        const float along = add_s(add_s(mul_s(rx, g.ldf(lamp + 0x20)), mul_s(ry, g.ldf(lamp + 0x24))), mul_s(rz, g.ldf(lamp + 0x28)));
        const float yTerm = mul_s(ry, g.ldf(lamp + 0x14));
        const float v = add_s(add_s(mul_s(rx, g.ldf(lamp + 0x10)), yTerm), mul_s(rz, g.ldf(lamp + 0x18)));
        const float u = add_s(add_s(mul_s(rx, g.ldf(lamp)), mul_s(ry, g.ldf(lamp + 4))), mul_s(rz, g.ldf(lamp + 8)));
        float bright = one;
        ctx->f[0] = yTerm;
        if (lt_s(along, zero))
            bright = zero;
        else
        {
            const float fall = div_s(along, g.ldf(cloud + 0x74));
            const float scale = div_s(one, add_s(along, fbits(0x3CF5C28Fu))); // 0.03
            bright = sub_s(one, fall);
            const float pv = mul_s(v, scale), pu = mul_s(u, scale);
            const float spread = add_s(mul_s(pu, pu), mul_s(pv, pv));
            ctx->f[0] = spread;
            if (lt_s(half, spread))
                bright = zero;
            else
            {
                ctx->f[0] = sub_s(one, div_s(spread, half));
                bright = mul_s(bright, ctx->f[0]);
            }
        }
        if (lt_s(depth, fadeEnd))
        {
            ctx->f[0] = div_s(sub_s(depth, nearest), half);
            bright = mul_s(bright, ctx->f[0]);
        }
        const float band = g.ldf(cloud + 0x80);
        if (lt_s(height, band))
        {
            ctx->f[0] = div_s(height, band);
            bright = mul_s(bright, ctx->f[0]);
        }
        else if (lt_s(upper, height))
        {
            ctx->f[0] = div_s(sub_s(g.ldf(cloud + 0x78), height), band);
            bright = mul_s(bright, ctx->f[0]);
        }
        ctx->f[0] = g.ldf(corner);
        if (!lt_s(zero, bright))
            continue;

        // the two vertices: point - corner, point + corner
        for (uint32_t c = 0; c < 3; ++c)
            g.stf(work + 4 * c, sub_s(g.ldf(point + 4 * c), g.ldf(corner + 4 * c)));
        copy3(vertex, work);
        for (uint32_t c = 0; c < 3; ++c)
            g.stf(work + 4 * c, add_s(g.ldf(point + 4 * c), g.ldf(corner + 4 * c)));
        copy3(vertex + 0x24, work);
        g.st32(vertex + 0x1C, 0);
        g.st32(vertex + 0x20, 0);
        g.stf(vertex + 0x40, one);
        g.stf(vertex + 0x44, one);
        ctx->f[12] = mul_s(bright, g.ldf(cloud + 0x7C));
        const uint8_t grey = uint8_t(call(rdram, ctx, runtime, 0x1F8088u)); // SoftFloatToUInt
        for (uint32_t c : {vertex + 0xC, vertex + 0x30})
        {
            g.st8(c, grey);
            g.st8(c + 3, grey);
            g.st8(c + 1, grey);
            g.st8(c + 2, grey);
        }
        ++quads;
        vertex += 0x48;
        if (quads == 0x300)
        {
            send(0x300);
            quads = 0;
            vertex = packet;
        }
    }
    if (int32_t(quads) <= 0)
        return ret(ctx, v0);
    ret(ctx, send(quads));
}
