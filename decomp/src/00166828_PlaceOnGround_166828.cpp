// 0x166828 PlaceOnGround_166828(obj, source, extra): puts an object's frames on the ground below a source matrix.
// When the scene's world (0x33870C -> +0xC, GetField80_178E58) is there, a ray from 1 above to 2 below the source's
// position (0x218558) that hits (answer 1) gives the ground plane (obj+0, normal and distance, from the hit's +0x10).
// The position is dropped onto that plane along the direction at 0x693F10 and raised by 0.01. The main frame
// (obj+0x38) gets up = the plane normal, at = the source's at row, right = up x at, at = right x up (both
// normalized) and the new position; the distance it moved plus `extra` is added to obj+0x10. With obj+0x24 set the
// frame obj+0x3C copies the matrix of obj+0x48 -> +4. The frame obj+0x40 copies the main one, 50 higher, looking
// down (up = the main at, at = (0, -1, 0)), its right and up rebuilt and normalized. Each frame's flags are cleared
// (ClearFlags20003) and its node (+0x2C / +0x30 / +0x34) linked (LinkIntoList731084); returns what the last leaves.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x166828, PlaceOnGround_166828, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), source = arg(ctx, 1);
    const float extra = farg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    const uint32_t pos = frame.at(0), hit = frame.at(0x10), delta = frame.at(0x20), from = frame.at(0x40), to = frame.at(0x50);
    const auto copy3 = [&](uint32_t dst, uint32_t src) {
        g.stu64(dst, g.ldu64(src));
        g.st32(dst + 8, g.ld32(src + 8));
    };
    const auto copy64 = [&](uint32_t dst, uint32_t src) {
        for (uint32_t k = 0; k < 0x40; k += 8)
            g.stu64(dst + k, g.ldu64(src + k));
    };
    // out = a x b, as the game writes it: out.x = a.y b.z - a.z b.y and so on
    const auto crossInto = [&](uint32_t m, uint32_t out, uint32_t a, uint32_t b) {
        g.stf(m + out, sub_s(mul_s(g.ldf(m + a + 4), g.ldf(m + b + 8)), mul_s(g.ldf(m + a + 8), g.ldf(m + b + 4))));
        g.stf(m + out + 4, sub_s(mul_s(g.ldf(m + a + 8), g.ldf(m + b)), mul_s(g.ldf(m + a), g.ldf(m + b + 8))));
        g.stf(m + out + 8, sub_s(mul_s(g.ldf(m + a), g.ldf(m + b + 4)), mul_s(g.ldf(m + a + 4), g.ldf(m + b))));
    };
    const auto normalize = [&](uint32_t v) { call(rdram, ctx, runtime, 0x24EA20u, {v, v}); }; // Vec3Normalize
    const auto finish = [&](uint32_t m, uint32_t node) {
        call(rdram, ctx, runtime, 0x24B650u, {m}); // ClearFlags20003
        return call(rdram, ctx, runtime, 0x2264B8u, {node}); // LinkIntoList731084
    };

    // PS2RECOMP-QUIRK: mul.s / add.s / sub.s / div.s / neg.s go through the recompiler's FPU helpers.
    copy3(pos, source + 0x30);
    if (const uint32_t world = g.ld32(g.ld32(0x33870Cu) + 0xC); world != 0)
        if (const uint32_t ground = call(rdram, ctx, runtime, 0x178E58u, {world}); ground != 0) // GetField80_178E58
        {
            copy3(to, source + 0x30);
            copy3(from, to);
            g.stf(from + 4, add_s(g.ldf(from + 4), fbits(0x3F800000u)));
            g.stf(to + 4, sub_s(g.ldf(to + 4), fbits(0x40000000u)));
            if (call(rdram, ctx, runtime, 0x218558u, {ground, from, to, hit}) == 1)
            {
                copy3(obj, hit + 0x10);
                g.st32(obj + 0xC, g.ld32(hit + 0x1C));
            }
        }

    // drop the position onto the plane along the direction at 0x693F10
    copy3(hit, 0x693F10u);
    const float nx = g.ldf(obj), ny = g.ldf(obj + 4), nz = g.ldf(obj + 8);
    const float px = g.ldf(pos), py = g.ldf(pos + 4), pz = g.ldf(pos + 8);
    const float dx = g.ldf(hit), dy = g.ldf(hit + 4), dz = g.ldf(hit + 8);
    const float side = add_s(add_s(add_s(mul_s(px, nx), mul_s(py, ny)), mul_s(pz, nz)), g.ldf(obj + 0xC));
    const float facing = add_s(add_s(mul_s(dx, nx), mul_s(dy, ny)), mul_s(dz, nz));
    const float t = div_s(neg_s(side), facing);
    g.stf(pos, add_s(px, mul_s(dx, t)));
    g.stf(pos + 8, add_s(pz, mul_s(dz, t)));
    g.stf(pos + 4, add_s(add_s(py, mul_s(dy, t)), fbits(0x3C23D70Au)));

    const uint32_t main = g.ld32(obj + 0x38);
    copy3(main + 0x10, obj);
    copy3(main + 0x20, source + 0x20);
    crossInto(main, 0, 0x10, 0x20);
    crossInto(main, 0x20, 0, 0x10); // at = right x up
    normalize(g.ld32(obj + 0x38) + 0x20);
    normalize(g.ld32(obj + 0x38));
    copy3(delta, g.ld32(obj + 0x38) + 0x30);
    for (uint32_t c = 0; c < 12; c += 4)
        g.stf(delta + c, sub_s(g.ldf(delta + c), g.ldf(pos + c)));
    call(rdram, ctx, runtime, 0x24EAA0u, {delta}); // Vec3Length
    g.stf(obj + 0x10, add_s(add_s(g.ldf(obj + 0x10), ctx->f[0]), extra));
    copy3(g.ld32(obj + 0x38) + 0x30, pos);
    finish(g.ld32(obj + 0x38), g.ld32(obj + 0x2C));

    if (g.ld32(obj + 0x24) != 0)
    {
        copy64(g.ld32(obj + 0x3C), g.ld32(g.ld32(obj + 0x48) + 4) + 0x10);
        call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(obj + 0x30)}); // LinkIntoList731084
    }

    // the overhead frame: the main one, 50 higher, looking down
    copy64(g.ld32(obj + 0x40), g.ld32(obj + 0x38));
    {
        const uint32_t top = g.ld32(obj + 0x40);
        g.stf(top + 0x34, add_s(g.ldf(top + 0x34), fbits(0x42480000u)));
    }
    copy3(g.ld32(obj + 0x40) + 0x10, g.ld32(obj + 0x38) + 0x20);
    g.st32(g.ld32(obj + 0x40) + 0x20, 0);
    g.st32(g.ld32(obj + 0x40) + 0x24, 0xBF800000u);
    g.st32(g.ld32(obj + 0x40) + 0x28, 0);
    const uint32_t top = g.ld32(obj + 0x40);
    crossInto(top, 0, 0x10, 0x20);
    crossInto(top, 0x10, 0x20, 0);
    normalize(g.ld32(obj + 0x40) + 0x10);
    normalize(g.ld32(obj + 0x40));
    ret(ctx, finish(g.ld32(obj + 0x40), g.ld32(obj + 0x34)));
}
