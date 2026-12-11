// 0x2D8BA0 UpdateBones2D8BA0 (obj): the same code as UpdateBones2D7918, a second copy in the game (another object type's table points here):
// rest matrices into the links, translated by minus the joint offset (0x24BCD0) and fixed up (0x24B650); with +8 bit 16
// each bone with a parent gets local * parent (0x24BE90). Returns obj
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)

PS2X_DECOMP(0x2D8BA0, UpdateBones2D8BA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    using namespace mpeg_mmi;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    const uint32_t offset = frame.at(0);
    const uint32_t model = g.ld32(obj + 4);
    auto copy64 = [&](uint32_t to, uint32_t from) {
        for (uint32_t k = 0; k < 0x40; k += 0x10)
        {
            const mpeg_mmi::Quad q = mpeg_mmi::lq(g, from + k); // lq / sq drop the low four address bits
            mpeg_mmi::sq(g, to + k, q);
        }
    };
    for (uint32_t i = 0; i < g.ld16(obj + 0xC); ++i)
    {
        const uint32_t link = g.ld32(obj + 0x10) + 0xC * i;
        const uint32_t joint = g.ld32(link + 4), matrix = g.ld32(link + 8);
        copy64(matrix, g.ld32(g.ld32(g.ld32(joint) + 0x10)) + (g.ld32(joint + 4) << 6));
        g.stf(offset + 0, neg_s(g.ldf(joint + 8)));
        g.stf(offset + 4, neg_s(g.ldf(joint + 0xC)));
        g.stf(offset + 8, neg_s(g.ldf(joint + 0x10)));
        ctx->f[0] = g.ldf(offset + 8);
        ctx->f[1] = g.ldf(offset + 4);
        jal(rdram, ctx, runtime, 0x24BCD0u, {matrix, offset, 1});
        jal(rdram, ctx, runtime, 0x24B650u, {matrix});
    }
    if ((g.ld32(obj + 8) & 0x10000) == 0)
    {
        ret(ctx, obj);
        return;
    }
    for (uint32_t i = 0; i < g.ld32(model + 0x20); ++i)
    {
        const uint32_t parent = g.ld32(g.ld32(model + 0x2C) + 4 * i);
        if (parent == 0xFFFFFFFFu)
            continue;
        const uint32_t local = g.ld32(obj + 0x38) + 0x40 * i;
        copy64(g.ld32(obj + 0x3C) + 0x40 * i, local);
        const uint32_t world = g.ld32(obj + 0x3C);
        setReg(ctx, 7, local);
        jal(rdram, ctx, runtime, 0x24BE90u, {world + 0x40 * i, world + (parent << 6), 2});
    }
    ret(ctx, obj);
}
