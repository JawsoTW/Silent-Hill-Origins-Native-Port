// 0x15FA68 DrawBillboards_15FA68(cloud, scene, r, g, b): draws the cloud's points (+0x50, 16 bytes each, count
// +0x54) as camera-facing quads in GS packets on the stack. The camera (0x730FC8->+4) gives its right / up / at
// rows; each point is raised by +0x40->+0x44 and kept when its depth along `at` is past the near distance
// (camera+0x80). Its alpha (r, g, b colour bytes, alpha = factor * +0x60 as an integer) fades in over the first 0.5
// past the near distance and over the height bands +0x64 at the bottom and up to +0x5C at the top. Each quad is two
// 0x24-byte vertices at the point minus / plus (right + up) * +0x68. Every 0x300 quads the packet is sent
// (SendPacketToGs 0x247FA8(packet, 0x600, 0, 0x19), func_248250(7) and ClearCurrentRecord48 when it took it), and
// once more for the rest. Returns the last value left in v0.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x15FA68, DrawBillboards_15FA68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cloud = arg(ctx, 0), scene = arg(ctx, 1);
    const uint8_t red = uint8_t(arg(ctx, 2)), green = uint8_t(arg(ctx, 3)), blue = uint8_t(arg(ctx, 4));
    const Frame frame(ctx, 0xD960);
    const uint32_t right = frame.at(0), up = frame.at(0x10), at = frame.at(0x20), side = frame.at(0x30);
    const uint32_t rise = frame.at(0x40), corner = frame.at(0x50), hit = frame.at(0x60), packet = frame.at(0x70);
    const uint32_t point = frame.at(0xD870), work = frame.at(0xD880);
    const auto copy3 = [&](uint32_t to, uint32_t from) {
        g.stu64(to, g.ldu64(from));
        g.st32(to + 8, g.ld32(from + 8));
    };
    // sends `quads` quads, as the game does after a full packet and at the end
    const auto send = [&](uint32_t quads) {
        const uint32_t took = call(rdram, ctx, runtime, 0x247FA8u, {packet, quads * 2, 0, 0x19}); // SendPacketToGs
        if (took == 0)
            return took;
        call(rdram, ctx, runtime, 0x248250u, {7, 0});
        return call(rdram, ctx, runtime, 0x248058u, {}); // ClearCurrentRecord48
    };

    if (g.ld32(cloud + 0x50) == 0)
        return ret(ctx, 0);
    // PS2RECOMP-QUIRK: mul.s / add.s / sub.s / div.s / neg.s / cvt.w.s / c.lt.s go through the recompiler's FPU
    // helpers.
    const float half = fbits(0x3F000000u), one = fbits(0x3F800000u);
    const uint32_t camera = g.ld32(0x730FC8u);
    const uint32_t cameraMatrix = g.ld32(camera + 4);
    copy3(right, cameraMatrix + 0x10);
    copy3(up, cameraMatrix + 0x20);
    copy3(at, cameraMatrix + 0x30);
    const float facing = add_s(add_s(mul_s(g.ldf(cameraMatrix + 0x40), g.ldf(at)), mul_s(g.ldf(cameraMatrix + 0x44), g.ldf(at + 4))),
                               mul_s(g.ldf(cameraMatrix + 0x48), g.ldf(at + 8)));
    const float nearest = g.ldf(camera + 0x80);
    const float fadeEnd = add_s(nearest, half);
    const float offset = neg_s(facing);
    call(rdram, ctx, runtime, 0x3124F4u, {hit, 0, 0xC}); // memset
    const float size = g.ldf(cloud + 0x68);
    for (uint32_t c = 0; c < 3; ++c)
        g.stf(side + 4 * c, mul_s(g.ldf(right + 4 * c), size));
    for (uint32_t c = 0; c < 3; ++c)
        g.stf(rise + 4 * c, mul_s(g.ldf(up + 4 * c), size));
    for (uint32_t c = 0; c < 3; ++c)
        g.stf(corner + 4 * c, add_s(g.ldf(rise + 4 * c), g.ldf(side + 4 * c)));
    const float raise = g.ldf(g.ld32(cloud + 0x40) + 0x44);
    if (const uint32_t other = g.ld32(scene + 0x14); other != 0)
    {
        const uint32_t from = g.ld32(other + 0x40) + 0x40;
        setReg64(ctx, 11, g.ldu64(from)); // t3, seen by the sends
        copy3(hit, from);
    }
    const float top = g.ldf(cloud + 0x5C), band = g.ldf(cloud + 0x64);
    const float upper = sub_s(top, band);
    ctx->f[0] = top;
    const int32_t count = int32_t(g.ld32(cloud + 0x54));
    if (count <= 0)
        return ret(ctx, uint32_t(count));

    uint32_t quads = 0, vertex = packet;
    for (int32_t k = 0; k < int32_t(g.ld32(cloud + 0x54)); ++k)
    {
        const uint32_t source = g.ld32(cloud + 0x50) + 0x10 * uint32_t(k);
        copy3(point, source);
        const float height = g.ldf(point + 4);
        g.stf(point + 4, add_s(height, raise));
        const float depth = add_s(add_s(add_s(mul_s(g.ldf(point), g.ldf(at)), mul_s(g.ldf(point + 4), g.ldf(at + 4))),
                                        mul_s(g.ldf(point + 8), g.ldf(at + 8))),
                                  offset);
        ctx->f[0] = depth;
        if (!lt_s(nearest, depth))
            continue;
        float fade = one;
        const float low = g.ldf(cloud + 0x64);
        if (lt_s(depth, fadeEnd))
            fade = div_s(sub_s(depth, nearest), half);
        if (lt_s(height, low))
            fade = mul_s(fade, div_s(height, low));
        else if (lt_s(upper, height))
            fade = mul_s(fade, div_s(sub_s(g.ldf(cloud + 0x5C), height), low));
        // the two vertices: point - corner, point + corner
        for (uint32_t c = 0; c < 3; ++c)
            g.stf(work + 4 * c, sub_s(g.ldf(point + 4 * c), g.ldf(corner + 4 * c)));
        setReg64(ctx, 11, g.ldu64(work));
        copy3(vertex, work);
        for (uint32_t c = 0; c < 3; ++c)
            g.stf(work + 4 * c, add_s(g.ldf(point + 4 * c), g.ldf(corner + 4 * c)));
        copy3(vertex + 0x24, work);
        g.st32(vertex + 0x1C, 0);
        g.st32(vertex + 0x20, 0);
        g.stf(vertex + 0x40, one);
        g.stf(vertex + 0x44, one);
        ctx->f[0] = mul_s(fade, g.ldf(cloud + 0x60));
        const uint8_t alpha = uint8_t(cvtws(ctx->f[0]));
        for (uint32_t v : {vertex + 0xC, vertex + 0x30})
        {
            g.st8(v, red);
            g.st8(v + 3, alpha);
            g.st8(v + 1, green);
            g.st8(v + 2, blue);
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
        return ret(ctx, 0);
    ret(ctx, send(quads));
}
