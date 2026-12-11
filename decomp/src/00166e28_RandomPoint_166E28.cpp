// 0x166E28 RandomPoint_166E28(point, count): takes up to 16 nodes of the list 0x338670 (next at +0x6C; v0 = 0 when
// it is empty), picks one by rand (0x316030) % n, copies its record's (+0x38) point +0x30..+0x3B to point, moves x
// and z by a random amount in [-1, 1) (rand * 2^-31 - 0.5, doubled), stores n in *count and projects the point onto
// the node's plane {nx, ny, nz, d} at +0: point += n * -(n . point + d). v0 = 1.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x166E28, RandomPoint_166E28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t point = arg(ctx, 0), countOut = arg(ctx, 1);
    const Frame frame(ctx, 0xA0);
    uint32_t node = g.ld32(0x338670u);
    if (node == 0)
        return ret(ctx, 0);
    const uint32_t nodes = frame.at(0);
    int32_t n = 0;
    do
    {
        g.st32(nodes + 4 * n, node);
        ++n;
        node = g.ld32(node + 0x6C);
    } while (node != 0 && n < 16);
    const int32_t r = static_cast<int32_t>(call(rdram, ctx, runtime, 0x316030u));
    const int32_t pick = r % n;
    ctx->lo = sext(static_cast<uint32_t>(r / n));
    ctx->hi = sext(static_cast<uint32_t>(pick));
    const float kScale = fbits(0x30000000u); // 2^-31
    const uint32_t plane = g.ld32(nodes + 4 * static_cast<uint32_t>(pick));
    const uint32_t record = g.ld32(plane + 0x38);
    const uint64_t xy = g.ldu64(record + 0x30);
    const uint32_t z = g.ld32(record + 0x38);
    g.stu64(point, xy);
    g.st32(point + 8, z);
    setReg(ctx, 4, z);
    const float dx = cvtsw(call(rdram, ctx, runtime, 0x316030u));
    const float jitterX = mul_s(dx, kScale);
    float t = sub_s(jitterX, 0.5f);
    g.stf(point, add_s(g.ldf(point), add_s(t, t)));
    const float dz = cvtsw(call(rdram, ctx, runtime, 0x316030u));
    t = sub_s(mul_s(dz, kScale), 0.5f);
    const float pz = add_s(g.ldf(point + 8), add_s(t, t));
    const float px = g.ldf(point), py = g.ldf(point + 4);
    g.stf(point + 8, pz);
    const float a = mul_s(g.ldf(plane + 0), px);
    const float b = mul_s(g.ldf(plane + 4), py);
    const float c = mul_s(g.ldf(plane + 8), pz);
    const float d4 = g.ldf(plane + 0xC);
    g.st32(countOut, static_cast<uint32_t>(n));
    const float dist = -add_s(add_s(add_s(a, b), c), d4);
    const float x0 = g.ldf(point), y0 = g.ldf(point + 4), z0 = g.ldf(point + 8);
    const float x1 = add_s(x0, mul_s(g.ldf(plane + 0), dist));
    g.stf(point, x1);
    const float y1 = add_s(y0, mul_s(g.ldf(plane + 4), dist));
    g.stf(point + 4, y1);
    const float nz = mul_s(g.ldf(plane + 8), dist);
    const float z1 = add_s(z0, nz);
    g.stf(point + 8, z1);
    ctx->f[0] = nz;
    ctx->f[1] = x1;
    ctx->f[2] = y1;
    ctx->f[3] = dist;
    ctx->f[4] = z1;
    ctx->f[5] = py;
    ret(ctx, 1);
}
