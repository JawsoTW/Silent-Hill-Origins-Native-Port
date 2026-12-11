// 0x1A0CB0 Compare_1A0CB0(_, op, f12 = ref, f13 = top, f14 = value): tests value against ref with the two-character
// operator at op: "<=", "<", ">", ">=", "==", "!=" or "<>" (ref <= value <= top). Returns 1 or 0 (0 for others).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A0CB0, Compare_1A0CB0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t op = g.ld16(arg(ctx, 1));
    const float ref = ctx->f[12], top = ctx->f[13], value = ctx->f[14];
    setReg(ctx, 3, op);
    bool r = false;
    switch (op)
    {
    case 0x3D3Cu: r = FPU_C_OLE_S(value, ref); break;           // "<="
    case 0x3Cu: r = FPU_C_OLT_S(value, ref); break;             // "<"
    case 0x3Eu: r = FPU_C_OLT_S(ref, value); break;             // ">"
    case 0x3D3Eu: r = FPU_C_OLE_S(ref, value); break;           // ">="
    case 0x3D3Du: r = FPU_C_EQ_S(value, ref); break;            // "=="
    case 0x3D21u: r = !FPU_C_EQ_S(value, ref); break;           // "!="
    case 0x3E3Cu: r = FPU_C_OLE_S(ref, value) && FPU_C_OLE_S(value, top); break; // "<>": between
    default: break;
    }
    ret(ctx, r ? 1u : 0u);
}
