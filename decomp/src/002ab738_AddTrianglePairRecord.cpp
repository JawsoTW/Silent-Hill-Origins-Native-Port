// 0x2AB738 AddTrianglePairRecord (-, mesh, tri, pool): adds tri to the pool of 0x4C-byte contact triangles (+0 array, +4 count, +8 capacity,
// +0x10 material table): full pool -> 0; a normal (tri+0) whose squared length is below gp-0x7F30 or above gp-0x7F2C is
// skipped (returns tri). Otherwise the record gets the three corners (pointers at tri+0x1C/+0x20/+0x24), the normal,
// mesh and the triangle id (tri+0x18), and its 4-bit material from the table (0x2ABA10(mesh) refreshes it when there is a
// mesh), 0xF without a table. Returns tri
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2AB738, AddTrianglePairRecord, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t mesh = arg(ctx, 1), tri = arg(ctx, 2), pool = arg(ctx, 3);
    const uint32_t count = g.ld32(pool + 4);
    if (!(count < g.ld32(pool + 8)))
    {
        ret(ctx, 0);
        return;
    }
    const float len2 = add_s(add_s(mul_s(g.ldf(tri), g.ldf(tri)), mul_s(g.ldf(tri + 4), g.ldf(tri + 4))), mul_s(g.ldf(tri + 8), g.ldf(tri + 8)));
    ctx->f[0] = mul_s(g.ldf(tri + 8), g.ldf(tri + 8)); // f0 is left holding z*z, or the upper limit once it is loaded
    if (lt_s(len2, g.ldf(0x6BB070u - 0x7F30u)))
    {
        ret(ctx, tri);
        return;
    }
    ctx->f[0] = g.ldf(0x6BB070u - 0x7F2Cu);
    if (lt_s(ctx->f[0], len2))
    {
        ret(ctx, tri);
        return;
    }
    const uint32_t rec = g.ld32(pool) + count * 0x4C;
    g.st32(pool + 4, count + 1);
    if (mesh != 0)
    {
        setReg(ctx, 6, count);
        jal(rdram, ctx, runtime, 0x2ABA10u, {mesh});
        g.st32(pool + 0x10, static_cast<uint32_t>(reg64(ctx, 2)));
    }
    const auto copy12 = [&](uint32_t to, uint32_t from) {
        const uint64_t xy = g.ldu64(from);
        const uint32_t z = g.ld32(from + 8);
        g.stu64(to, xy);
        g.st32(to + 8, z);
    };
    copy12(rec, g.ld32(tri + 0x1C));
    copy12(rec + 0x10, g.ld32(tri + 0x20));
    copy12(rec + 0x20, g.ld32(tri + 0x24));
    copy12(rec + 0x30, tri);
    g.st32(rec + 0x40, mesh);
    const uint32_t id = g.ld32(tri + 0x18);
    const uint32_t materials = g.ld32(pool + 0x10);
    g.st32(rec + 0x44, id);
    g.st32(rec + 0x48, materials != 0 ? (g.ld32(g.ld32(materials) + (id >> 3) * 4) >> ((id & 7) * 4)) & 0xF : 0xF);
    ret(ctx, tri);
}
