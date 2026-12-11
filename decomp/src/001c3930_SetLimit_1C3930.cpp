// 0x1C3930 SetLimit_1C3930(obj, i): row i (0x14 bytes from +0x828) gets +0x828 = 1 and +0x82C = 0; row 0's
// bounds +0x830/+0x838 become its +0x834 - 10, any other row's become its +0x834 + 10. Returns the row's address.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1C3930, SetLimit_1C3930, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t off = static_cast<uint32_t>(static_cast<int32_t>(arg(ctx, 1)) * 0x14);
    const uint32_t row = obj + off;
    g.st32(row + 0x828u, 1);
    g.st32(row + 0x82Cu, 0);
    const float edge = reg64(ctx, 5) == 0 ? FPU_SUB_S(g.ldf(obj + 0x834u), 10.0f) : FPU_ADD_S(g.ldf(row + 0x834u), 10.0f);
    if (reg64(ctx, 5) == 0)
    {
        g.stf(obj + 0x838u, edge);
        g.stf(obj + 0x830u, edge);
    }
    else
    {
        g.stf(row + 0x830u, edge);
        g.stf(row + 0x838u, edge);
    }
    ctx->f[0] = edge;
    ctx->f[1] = 10.0f;
    setReg(ctx, 3, row);
    setReg(ctx, 4, 1);
    setReg(ctx, 6, obj);
    setReg(ctx, 7, off);
    ret(ctx, row);
}
