// 0x1B80C0 ResetViewRect_1B80C0(enable, key): only for key 0xFFFF and a non-zero enable (else returns 0xFFFF): sets
// the 16-byte view rectangle at 0x6F86A0 to (80, 96, 352, 0x216F08() * 140), built on the stack after a 0x3124F4
// clear. Returns the first 8 bytes of it (as the ldl/ldr copy leaves v0). The function list runs this entry on
// into the next functions (called through tables); only this first function is written here.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1B80C0, ResetViewRect_1B80C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t enable = arg(ctx, 0), key = arg(ctx, 1);
    Frame f(ctx, 0x30);
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x20u), q[0]);
        g.st64(f.at(0x28u), q[1]);
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    if (key != 0xFFFFu || enable == 0)
    {
        ret(ctx, 0xFFFFu);
        return;
    }
    const uint32_t rect = f.at(0);
    call(rdram, ctx, runtime, 0x3124F4u, {rect, 0, 0x10u});
    g.stf(rect + 4u, 96.0f);
    g.stf(rect, 80.0f);
    g.stf(rect + 8u, 352.0f);
    call(rdram, ctx, runtime, 0x216F08u, {});
    const float height = FPU_MUL_S(ctx->f[0], 140.0f);
    ctx->f[0] = height;
    g.stf(rect + 0xCu, height);
    const uint64_t lo = g.ld64(rect), hi = g.ld64(rect + 8u);
    g.st64(0x6F86A0u, lo);
    g.st64(0x6F86A8u, hi);
    setReg64(ctx, 2, lo);
    retVoid(ctx);
}
