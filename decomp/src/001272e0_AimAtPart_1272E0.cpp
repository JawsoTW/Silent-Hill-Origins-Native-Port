// 0x1272E0 AimAtPart_1272E0(obj): when obj has a linked part (+0xBC8), turns the part to face obj and places obj
// next to it. The flat direction from the part's matrix position to obj's point (GetPart40Vec40_13C308 (0x13C308);
// GetPart40Matrix10_13C3F8 (0x13C3F8)) is normalised (or, when under 0.0001 long, the part's own direction from
// GetPart40Vec30_13C3D0 (0x13C3D0)), crossed with the matrix's first row into the third row, and the matrix goes to
// ClearFlags20003_24B650 (0x24B650) and the part's method +0x1C0. Then obj's entry 0x4D point (CallFindIndex16_101A20
// (0x101A20), Entry64AtEC_101A60 (0x101A60)) goes through obj's method +0x138 and is turned by obj's frame
// (ModuleHook8_24EBA8 (0x24EBA8)); obj's matrix is moved by the part's position less that point (flat), set with
// obj's
// method +0x38, and both +0xCD8 flags are set. Returns 1 (0 with no part).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1272E0, AimAtPart_1272E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t part = g.ld32(obj + 0xBC8);
    if (part == 0)
    {
        ret(ctx, 0);
        return;
    }
    const Frame frame(ctx, 0x150);
    const uint32_t m = frame.at(0), dir = frame.at(0x20), point = frame.at(0x40);
    call(rdram, ctx, runtime, 0x13C308u, {obj, point});
    call(rdram, ctx, runtime, 0x13C3F8u, {g.ld32(obj + 0xBC8), m});
    g.stf(dir + 0, FPU_SUB_S(g.ldf(point + 0), g.ldf(m + 0x30)));
    g.stf(dir + 8, FPU_SUB_S(g.ldf(point + 8), g.ldf(m + 0x38)));
    g.st32(dir + 4, 0);
    call(rdram, ctx, runtime, 0x24EAA0u, {dir});
    if (setCC(ctx, FPU_C_LT_S(ctx->f[0], asFloat(0x38D1B717u)))) // 0.0001
        call(rdram, ctx, runtime, 0x13C3D0u, {g.ld32(obj + 0xBC8), dir});
    call(rdram, ctx, runtime, 0x24EA20u, {dir, dir});
    // the third row = the first row x dir
    const float ax = g.ldf(m + 0x10), ay = g.ldf(m + 0x14), az = g.ldf(m + 0x18);
    const float bx = g.ldf(dir + 0), by = g.ldf(dir + 4), bz = g.ldf(dir + 8);
    g.stf(m + 0, FPU_SUB_S(FPU_MUL_S(ay, bz), FPU_MUL_S(az, by)));
    g.stf(m + 8, FPU_SUB_S(FPU_MUL_S(ax, by), FPU_MUL_S(ay, bx)));
    g.stf(m + 4, FPU_SUB_S(FPU_MUL_S(az, bx), FPU_MUL_S(ax, bz)));
    call(rdram, ctx, runtime, 0x24B650u, {m});
    part = g.ld32(obj + 0xBC8);
    const uint32_t vtable = g.ld32(part + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x1C0));
    const uint32_t method = g.ld32(vtable + 0x1C4);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {part + delta, m, part});
    const uint32_t index = call(rdram, ctx, runtime, 0x101A20u, {obj, 0x4D});
    const uint32_t entry = call(rdram, ctx, runtime, 0x101A60u, {obj, index});
    const uint32_t local = frame.at(0x50), turned = frame.at(0x60), from = frame.at(0x70), to = frame.at(0x80);
    g.st32(local, g.ld32(entry + 0x30));
    g.st32(local + 4, g.ld32(entry + 0x34));
    g.st32(local + 8, g.ld32(entry + 0x38));
    const uint32_t vtable3 = g.ld32(obj + 0x34);
    const int32_t delta3 = static_cast<int16_t>(g.ld16(vtable3 + 0x138));
    const uint32_t method3 = g.ld32(vtable3 + 0x13C);
    setReg(ctx, 3, vtable3);
    setReg(ctx, 2, method3);
    call(rdram, ctx, runtime, method3, {obj + delta3, local});
    call(rdram, ctx, runtime, 0x24EBA8u, {turned, local, g.ld32(obj + 0x40) + 0x10});
    for (uint32_t k = 0; k < 0xC; k += 4)
    {
        g.st32(from + k, g.ld32(m + 0x30 + k));
        g.st32(to + k, g.ld32(turned + k));
    }
    for (uint32_t k = 0; k < 0xC; k += 4)
        g.stf(to + k, FPU_SUB_S(g.ldf(to + k), g.ldf(from + k)));
    setReg64(ctx, 2, static_cast<uint64_t>(g.ld32(m + 0x30 + 4)) << 32 | g.ld32(m + 0x30));
    setReg(ctx, 3, g.ld32(m + 0x38));
    setReg64(ctx, 6, static_cast<uint64_t>(g.ld32(turned + 4)) << 32 | g.ld32(turned));
    setReg(ctx, 7, g.ld32(turned + 8));
    call(rdram, ctx, runtime, 0x1190B0u, {to, to});
    ctx->f[1] = FPU_SQRT_S(ctx->f[0]);
    const float len = ctx->f[1];
    float k = len;
    if (setCC(ctx, FPU_C_LT_S(0.0f, len)))
        k = FPU_DIV_S(1.0f, len);
    // 0.4 of the way along the unit offset, and a lift of 0.1
    const float step = asFloat(0x3ECCCCCDu), lift = asFloat(0x3DCCCCCDu);
    const float sx = FPU_MUL_S(FPU_MUL_S(g.ldf(to + 0), k), step);
    const float sz = FPU_MUL_S(FPU_MUL_S(g.ldf(to + 8), k), step);
    const float sy = FPU_MUL_S(FPU_MUL_S(g.ldf(to + 4), k), step);
    const float tx = g.ldf(turned + 0), ty = g.ldf(turned + 4), tz = g.ldf(turned + 8);
    g.stf(to + 0, FPU_ADD_S(sx, tx));
    g.stf(to + 8, FPU_ADD_S(sz, tz));
    g.stf(to + 4, FPU_ADD_S(FPU_ADD_S(sy, ty), lift));
    g.stf(from + 4, FPU_ADD_S(g.ldf(from + 4), lift));
    const uint32_t gap = frame.at(0xD0), shift = frame.at(0xC0), mine = frame.at(0xE0);
    g.stf(gap + 0, FPU_SUB_S(g.ldf(m + 0x30), tx));
    g.stf(gap + 4, FPU_SUB_S(g.ldf(m + 0x34), ty));
    g.stf(gap + 8, FPU_SUB_S(g.ldf(m + 0x38), tz));
    for (uint32_t k2 = 0; k2 < 0xC; k2 += 4)
        g.st32(shift + k2, g.ld32(gap + k2));
    call(rdram, ctx, runtime, 0x13C3F8u, {obj, mine});
    g.st32(shift + 4, 0);
    for (uint32_t k2 = 0; k2 < 0xC; k2 += 4)
        g.stf(mine + 0x30 + k2, FPU_ADD_S(g.ldf(mine + 0x30 + k2), g.ldf(shift + k2)));
    const uint32_t vtable2 = g.ld32(obj + 0x34);
    const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0x38));
    const uint32_t method2 = g.ld32(vtable2 + 0x3C);
    setReg(ctx, 2, vtable2);
    setReg(ctx, 3, method2);
    call(rdram, ctx, runtime, method2, {obj + delta2, mine});
    g.st32(g.ld32(obj + 0xBC8) + 0xCD8, 1);
    g.st32(obj + 0xCD8, 1);
    ret(ctx, 1);
}
