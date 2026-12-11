// 0x1015B8 ApplyRootMotion_1015B8(obj): the root offset (+0x18..+0x20) of the current key (+0x210 * the stride +0x24,
// from +0x4C) of the motion +0x198 is turned by the matrix func_13C3F8 (0x13C3F8)(obj, &m) and added to its position
// row; the method +0x34/+0x38 (obj, &m) takes it; the offset and +0x29C are cleared.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1015B8, ApplyRootMotion_1015B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x90);
    const uint32_t offset = frame.at(0), m = frame.at(0x10);
    const uint32_t motion = g.ld32(obj + 0x198);
    const uint32_t key = motion + g.ld32(obj + 0x210) * g.ld32(motion + 0x24) + 0x4C;
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(offset + i, g.ld32(key + 0x18 + i));
    call(rdram, ctx, runtime, 0x13C3F8u, {obj, m});
    float px = g.ldf(m + 0x30), py = g.ldf(m + 0x34), pz = g.ldf(m + 0x38);
    for (uint32_t r = 0; r < 3; ++r)
    {
        const float d = g.ldf(offset + 4 * r);
        const uint32_t row = m + 0x10 * r;
        px = FPU_ADD_S(px, FPU_MUL_S(g.ldf(row), d));
        py = FPU_ADD_S(py, FPU_MUL_S(g.ldf(row + 4), d));
        pz = FPU_ADD_S(pz, FPU_MUL_S(g.ldf(row + 8), d));
    }
    g.stf(m + 0x30, px);
    g.stf(m + 0x34, py);
    g.stf(m + 0x38, pz);
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x38));
    const uint32_t method = g.ld32(vtable + 0x3C);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta, m});
    g.st32(key + 0x20, 0);
    g.st32(key + 0x18, 0);
    g.st32(key + 0x1C, 0);
    g.st32(obj + 0x29C, 0);
    ret(ctx, reg(ctx, 2));
}
