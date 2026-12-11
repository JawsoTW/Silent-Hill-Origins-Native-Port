// 0x2AB8C0 AddContactPoint (-, c, list): when list has room (+4 count, +8 capacity) and c's normal (+0) has a squared length inside
// [gp-0x7F28, gp-0x7F24], appends a 0x4C-byte record to list->+0: the three points c->+0x1C, +0x20, +0x24 (at +0, +0x10,
// +0x20), the normal (+0x30), +0x40 = 0, c->+0x18 (+0x44) and its 4-bit material from the list's +0x10 table (0xF without
// one, +0x48); returns c (0 when full)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2AB8C0, AddContactPoint, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t c64 = reg64(ctx, 5);
    const uint32_t c = static_cast<uint32_t>(c64), list = arg(ctx, 2);
    const uint32_t count = g.ld32(list + 4);
    if (!(count < g.ld32(list + 8)))
    {
        ret(ctx, 0);
        return;
    }
    const float n2 = add_s(add_s(mul_s(g.ldf(c), g.ldf(c)), mul_s(g.ldf(c + 4), g.ldf(c + 4))), mul_s(g.ldf(c + 8), g.ldf(c + 8)));
    ctx->f[0] = g.ldf(c + 8);
    ctx->f[0] = mul_s(ctx->f[0], ctx->f[0]);
    if (!lt_s(n2, g.ldf(0x6BB070u - 0x7F28u)))
    {
        ctx->f[0] = g.ldf(0x6BB070u - 0x7F24u);
        if (!lt_s(ctx->f[0], n2))
        {
            g.st32(list + 4, count + 1);
            const uint32_t e = g.ld32(list) + count * 0x4C;
            for (uint32_t i = 0; i < 3; i++)
            {
                const uint32_t from = g.ld32(c + 0x1C + i * 4);
                const uint64_t xy = g.ldu64(from);
                const uint32_t z = g.ld32(from + 8);
                g.stu64(e + i * 0x10, xy);
                g.st32(e + i * 0x10 + 8, z);
            }
            const uint64_t xy = g.ldu64(c);
            const uint32_t z = g.ld32(c + 8);
            g.stu64(e + 0x30, xy);
            g.st32(e + 0x38, z);
            g.st32(e + 0x40, 0);
            const uint32_t id = g.ld32(c + 0x18), table = g.ld32(list + 0x10);
            g.st32(e + 0x44, id);
            uint32_t material = 0xF;
            if (table != 0)
                material = (g.ld32(g.ld32(table) + (id >> 3) * 4) >> ((id & 7) * 4)) & 0xF;
            g.st32(e + 0x48, material);
        }
    }
    setReg64(ctx, 2, c64);
    retVoid(ctx);
}
