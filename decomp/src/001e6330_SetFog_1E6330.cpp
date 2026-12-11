// 0x1E6330 SetFog_1E6330(obj, f12 = level): 0x246AF8(0x23AAD0(obj), 0); for a level above 0 the strength
// 128 - 128/(level+1) (truncated, at most 125) when it is above 0 goes to the GS registers through 0x1E73E8(1) and
// 0x1E7438: 0x18 = 0, 0x40 = obj+0 << 16 | obj+4 << 48, 0x4E = *0x6B34C0 | 1 << 32, 0x42 = strength << 32 | 100,
// 0x47 = 0x30002, 0x14 = 0x201; then 0x1E7280(0) and 0x22E3E0(obj+0xC, 0x101).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1E6330, SetFog_1E6330, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float level = ctx->f[12];
    call(rdram, ctx, runtime, 0x246AF8u, {call(rdram, ctx, runtime, 0x23AAD0u, {}), 0});
    ctx->f[0] = 0.0f;
    if (FPU_C_OLE_S(level, 0.0f))
    {
        retVoid(ctx);
        return;
    }
    const int32_t raw = cvtWS(FPU_SUB_S(128.0f, FPU_DIV_S(128.0f, FPU_ADD_S(level, 1.0f))));
    ctx->f[0] = asFloat(static_cast<uint32_t>(raw));
    setReg(ctx, 3, raw < 0x7E ? 1u : 0u);
    if (raw <= 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t strength = static_cast<uint32_t>(raw < 0x7E ? raw : 0x7D);
    auto gs = [&](uint32_t reg, uint64_t value)
    {
        setReg64(ctx, 5, value);
        call(rdram, ctx, runtime, 0x1E7438u, {reg});
    };
    call(rdram, ctx, runtime, 0x1E73E8u, {1});
    gs(0x18u, 0);
    const uint64_t lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(obj))));
    gs(0x40u, (lo << 16) | (static_cast<uint64_t>(g.ld32(obj + 4u)) << 48));
    gs(0x4Eu, g.ld64(0x6B34C0u) | (1ull << 32));
    gs(0x42u, (static_cast<uint64_t>(strength) << 32) | 0x64u);
    gs(0x47u, 0x30002u);
    gs(0x14u, 0x201u);
    call(rdram, ctx, runtime, 0x1E7280u, {0});
    call(rdram, ctx, runtime, 0x22E3E0u, {g.ld32(obj + 0xCu), 0x101u});
    retVoid(ctx);
}
