// 0x1C1480 Place_1C1480(obj): obj+0 = 256 - x and obj+4 = 224 - y, from (+0x2E4, +0x2E8) when both +0x2CC and
// +0x2C8 are set, otherwise from (+0x2EC, +0x2F0); then 0x1C0598(obj).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1C1480, Place_1C1480, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const bool open = g.ld32(obj + 0x2CCu) != 0 && g.ld32(obj + 0x2C8u) != 0;
    const float x = g.ldf(obj + (open ? 0x2E4u : 0x2ECu)), y = g.ldf(obj + (open ? 0x2E8u : 0x2F0u));
    g.stf(obj, FPU_SUB_S(256.0f, x));
    g.stf(obj + 4u, FPU_SUB_S(224.0f, y));
    setReg(ctx, 2, g.ld32(obj + (g.ld32(obj + 0x2CCu) != 0 ? 0x2C8u : 0x2CCu)));
    call(rdram, ctx, runtime, 0x1C0598u, {});
    retVoid(ctx);
}
