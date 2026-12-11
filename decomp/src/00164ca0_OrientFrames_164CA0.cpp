// 0x164CA0 OrientFrames_164CA0(obj, find, a2, a3, pos, dir): clears obj+0x6B1C; the list is obj+0x6AFC when find is 0,
// else func_163B38 (0x163B38)(obj, find, a2, a3, 8, 0, 0, 0). For each of its list+0x20 entries (a byte counter), the
// entry's frame (*(*(entry+4)+4) when *entry is set, else the word at 4) gets a matrix built from dir: at =
// Vec3Normalize (0x24EA20)(dir), right = normalize(up x at) with up = (0, 1, 0), or (0, 0, 1) x at when |at.y| > 0.7,
// up = at x right, pos copied in, and RwFrameTransform (0x2267A0)(frame, matrix, 0). Returns the list.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

namespace
{
    struct Vec3
    {
        float x, y, z;
    };
} // namespace

PS2X_DECOMP(0x164CA0, OrientFrames_164CA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t find = arg(ctx, 1);
    const uint32_t pos = arg(ctx, 4);
    const uint32_t dir = arg(ctx, 5);
    const Frame frame(ctx, 0xD0);
    g.st32(obj + 0x6B1C, 0);
    const uint32_t list = find == 0 ? obj + 0x6AFC
                                    : call(rdram, ctx, runtime, 0x163B38u, {obj, find, arg(ctx, 2), arg(ctx, 3), 8, 0, 0, 0});

    // two fixed axes on the stack: up (0, 1, 0) at sp+0 and forward (0, 0, 1) at sp+0x10
    const Vec3 up{0.0f, 1.0f, 0.0f}, fwd{0.0f, 0.0f, 1.0f};
    g.stf(frame.at(0x00), up.x);
    g.stf(frame.at(0x04), up.y);
    g.stf(frame.at(0x08), up.z);
    g.stf(frame.at(0x10), fwd.x);
    g.stf(frame.at(0x14), fwd.y);
    g.stf(frame.at(0x18), fwd.z);
    ctx->f[0] = 1.0f;

    const uint32_t matrix = frame.at(0x20);
    const uint32_t right = matrix, upOut = matrix + 0x10, at = matrix + 0x20, posOut = matrix + 0x30;
    const auto load = [&](uint32_t p) { return Vec3{g.ldf(p), g.ldf(p + 4), g.ldf(p + 8)}; };
    const auto store = [&](uint32_t p, const Vec3 &v) {
        g.stf(p, v.x);
        g.stf(p + 8, v.z);
        g.stf(p + 4, v.y);
    };
    // PS2RECOMP-QUIRK: the cross products and abs.s / c.lt.s go through the recompiler's FPU helpers.
    if (g.ld32(list + 0x20) != 0)
    {
        uint8_t i = 0;
        do
        {
            const uint32_t entry = g.ld32(list + 4u * i);
            const uint32_t owner = g.ld32(entry) != 0 ? g.ld32(entry + 4) : 0;
            const uint32_t target = g.ld32(owner + 4);
            call(rdram, ctx, runtime, 0x24EA20u, {at, dir});
            const Vec3 n = load(at);
            Vec3 r;
            if (lt_s(fbits(0x3F333333u), abs_s(n.y))) // 0.7
            {
                r.x = sub_s(mul_s(n.y, fwd.z), mul_s(n.z, fwd.y));
                r.z = sub_s(mul_s(n.x, fwd.y), mul_s(n.y, fwd.x));
                r.y = sub_s(mul_s(n.z, fwd.x), mul_s(n.x, fwd.z));
            }
            else
            {
                r.x = sub_s(mul_s(up.y, n.z), mul_s(up.z, n.y));
                r.z = sub_s(mul_s(up.x, n.y), mul_s(up.y, n.x));
                r.y = sub_s(mul_s(up.z, n.x), mul_s(up.x, n.z));
            }
            store(right, r);
            call(rdram, ctx, runtime, 0x24EA20u, {right, right});
            const Vec3 a = load(at), rn = load(right);
            Vec3 u;
            u.x = sub_s(mul_s(a.y, rn.z), mul_s(a.z, rn.y));
            u.z = sub_s(mul_s(a.x, rn.y), mul_s(a.y, rn.x));
            u.y = sub_s(mul_s(a.z, rn.x), mul_s(a.x, rn.z));
            store(upOut, u);
            ctx->f[0] = u.z;
            g.stu64(posOut, g.ldu64(pos));
            g.st32(posOut + 8, g.ld32(pos + 8));
            call(rdram, ctx, runtime, 0x2267A0u, {target, right, 0});
            i = uint8_t(i + 1);
        } while (i < g.ld32(list + 0x20));
    }
    ret(ctx, list);
}
