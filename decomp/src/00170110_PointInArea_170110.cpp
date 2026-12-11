// 0x170110 PointInArea_170110(area, point): whether the point's x/z (point+0, +8) lies in the area: inside the
// bounds of its rectangle (AddressOfField4(area+0xF0): x in [+0xC, +0), z in [+0x14, +8)) and then inside its
// outline (PointInPolyline((x, z), GetField0_196A80(area+0xF0))). Returns 1 or 0.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x170110, PointInArea_170110, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    std::memcpy(mem(rdram, frame.at(0x50u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x40u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x30u)), &ctx->r[31], 8);
    const uint32_t sp = frame.at(0u);
    const uint64_t areaReg = reg64(ctx, 4);
    const uint32_t area = arg(ctx, 0), point = arg(ctx, 1);
    const auto finish = [&](uint64_t result) {
        setReg64(ctx, 2, result);
        std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x50u)), 16);
        std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x40u)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x30u)), 8);
        retVoid(ctx);
    };
    setReg64(ctx, 16, areaReg);
    setReg(ctx, 4, area + 0xF0u);
    setReg(ctx, 17, 0u);
    ctx->f[0] = g.ldf(point);
    ctx->f[1] = g.ldf(point + 8u);
    g.stf(sp, ctx->f[0]);
    g.stf(sp + 4u, ctx->f[1]);
    call(rdram, ctx, runtime, 0x196A88u, {}); // AddressOfField4(area+0xF0): the rectangle
    const uint32_t rect = static_cast<uint32_t>(reg64(ctx, 2));
    setReg64(ctx, 3, g.ldu64(sp));
    g.stu64(sp + 0x10u, g.ldu64(sp));
    const float x = g.ldf(sp + 0x10u);
    ctx->f[2] = x;
    ctx->f[0] = g.ldf(rect + 0xCu);
    bool inside = false;
    setReg(ctx, 3, 0u);
    if (le_s(ctx->f[0], x))
    {
        const float z = g.ldf(sp + 0x14u);
        ctx->f[1] = z;
        ctx->f[0] = g.ldf(rect + 0x14u);
        if (le_s(ctx->f[0], z))
        {
            ctx->f[0] = g.ldf(rect);
            if (lt_s(x, ctx->f[0]))
            {
                ctx->f[0] = g.ldf(rect + 8u);
                inside = lt_s(z, ctx->f[0]);
                if (inside)
                    setReg(ctx, 3, 1u);
            }
        }
    }
    setReg(ctx, 2, 0u);
    if (!inside)
        return finish(0);
    setReg64(ctx, 2, g.ldu64(sp));
    g.stu64(sp + 0x20u, g.ldu64(sp));
    setReg(ctx, 4, area + 0xF0u);
    call(rdram, ctx, runtime, 0x196A80u, {}); // GetField0_196A80(area+0xF0): the outline
    setReg64(ctx, 5, reg64(ctx, 2));
    const uint64_t lo = g.ld32(sp + 0x20u), hi = g.ld32(sp + 0x24u);
    setReg64(ctx, 2, lo);
    setReg64(ctx, 4, hi << 32 | lo);
    call(rdram, ctx, runtime, 0x16F998u, {}); // PointInPolyline((x, z), outline)
    const uint64_t in = reg64(ctx, 2) != 0 ? 1u : 0u;
    setReg64(ctx, 17, in);
    finish(in);
}
