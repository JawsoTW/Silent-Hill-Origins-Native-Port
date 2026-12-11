// 0x176D70 ClampCameraRange_176D70(obj): [obj +8] +0 = obj, then asks Check_178960(obj); when that gives 0 the game
// spins here forever (an endless loop of nops, copied as it is). Otherwise it keeps the floats +0xFC <= +0x100 <=
// +0x104 * 1000 with gaps (+0x100 at least +0x104 + 1, +0xFC at most +0x100 - 1 and at least +0x104 + 0.1), printing
// a warning (Print_107A18, strings at 0x696690 / 0x6966D8 / 0x696720 / 0x696760) each time it moves one; then hands
// +0x100 and +0x104 to the camera of [Addr6F8948_1D8030() +0xC] (SetFar_224F30 / SetNear_224EF0, f12), sets its +0x88
// to +0xFC, copies obj +0xF8 (when +0x10C is set) or +0x108 to [0x33830C] +0x10 and sets [0x33830C] +0x1A0 to 1.
// The endless-loop path is UNTESTED (the kit's case makes Check_178960 answer non-zero); the rest is tested.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x176D70, ClampCameraRange_176D70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    float *const f = ctx->f;
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const auto ld = [&](uint32_t at) { return g.ldf(at); };
    const auto st = [&](uint32_t at, float v) { g.stf(at, v); };
    const auto warn = [&](uint32_t text) { call(rdram, ctx, runtime, 0x107A18u, {text}); };

    g.st32(g.ld32(obj + 8u), obj);
    if (call(rdram, ctx, runtime, 0x178960u, {}) == 0u)
        for (;;) // the game hangs here
        {
        }
    // PS2RECOMP-QUIRK: float math (add.s, sub.s, mul.s, c.lt.s) goes through the PS2 float helpers
    const float one = 1.0f;
    f[1] = ld(obj + 0x104u);
    f[0] = ld(obj + 0x100u);
    f[1] = add_s(f[1], one);
    if (lt_s(f[0], f[1]))
    {
        st(obj + 0x100u, f[1]);
        warn(0x696690u);
    }
    f[0] = ld(obj + 0x104u);
    f[1] = 1000.0f;
    f[2] = ld(obj + 0x100u);
    f[0] = mul_s(f[0], f[1]);
    if (lt_s(f[0], f[2]))
    {
        st(obj + 0x100u, f[0]);
        warn(0x6966D8u);
    }
    f[0] = ld(obj + 0x100u);
    f[1] = ld(obj + 0xFCu);
    f[0] = sub_s(f[0], one);
    if (lt_s(f[0], f[1]))
    {
        st(obj + 0xFCu, f[0]);
        warn(0x696720u);
    }
    f[0] = ld(obj + 0x104u);
    f[1] = std::bit_cast<float>(0x3DCCCCCDu); // 0.1
    f[2] = ld(obj + 0xFCu);
    f[0] = add_s(f[0], f[1]);
    setReg(ctx, 4, 0x690000u);
    if (lt_s(f[2], f[0]))
    {
        st(obj + 0xFCu, f[0]);
        warn(0x696760u);
    }
    const uint32_t camera = g.ld32(call(rdram, ctx, runtime, 0x1D8030u, {}) + 0xCu);
    f[12] = ld(obj + 0x100u);
    call(rdram, ctx, runtime, 0x224F30u, {camera});
    f[12] = ld(obj + 0x104u);
    call(rdram, ctx, runtime, 0x224EF0u, {camera});
    f[0] = ld(obj + 0xFCu);
    st(camera + 0x88u, f[0]);
    const uint32_t state = g.ld32(0x33830Cu);
    const uint32_t word = g.ldu32(obj + (g.ld32(obj + 0x10Cu) != 0u ? 0xF8u : 0x108u)); // lwl / lwr
    setReg(ctx, 4, word);
    g.stu32(state + 0x10u, word); // swl / swr
    g.st32(g.ld32(0x33830Cu) + 0x1A0u, 1u);
    ret(ctx, 1u);
}
