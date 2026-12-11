// 0x1C33D0 FormatReading_1C33D0(obj, line, kind, value): writes line `line` (0x34-byte wide strings from +0x2A0)
// with 0x314E00(text, format, ...): kind 0 "%.0f" and kind 1 "%.0f%" of 0x1F8150(value), kind 2 a time
// "%d:%.2d:%.2d" (hours, minutes and seconds of value seconds, each 0x26C4A8 rounded and truncated), kind 3
// "%.2f Km" of 0x1F8150(value / 1000); kind 4 and up leave it. The formats are at 0x69E090 .. 0x69E0D0.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
// The switch jumps through the table at 0x69E0E0; a0 still holds the case's address at the first call.
// Formats one converted value (0x1F8150's full 64-bit result goes on as the third argument).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1C33D0, FormatReading_1C33D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), line = arg(ctx, 1), kind = arg(ctx, 2);
    const float value = ctx->f[12];
    Frame f(ctx, 0x60);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        g.st64(f.at(0x40u), q[0]);
        g.st64(f.at(0x48u), q[1]);
        g.st64(f.at(0x30u), q[2]);
        g.st64(f.at(0x38u), q[3]);
        g.st64(f.at(0x20u), q[4]);
        g.st64(f.at(0x28u), q[5]);
        g.st64(f.at(0x10u), q[6]);
        g.st64(f.at(0x18u), q[7]);
        g.st64(f.at(0x0u), reg64(ctx, 31));
        g.stf(f.at(0x58u), ctx->f[21]);
        g.stf(f.at(0x50u), ctx->f[20]);
    }
    if (kind >= 5)
    {
        setReg(ctx, 2, 0); // v0 keeps the failed "kind < 5" test
        retVoid(ctx);
        return;
    }
    const uint32_t caseAddr = g.ld32(0x69E0E0u + kind * 4u);
    const uint32_t text = obj + line * 0x34u + 0x2A0u;
    auto formatValue = [&](uint32_t format, float v)
    {
        ctx->f[12] = v;
        call(rdram, ctx, runtime, 0x1F8150u, {caseAddr});
        setReg64(ctx, 6, reg64(ctx, 2));
        call(rdram, ctx, runtime, 0x314E00u, {text, format});
    };
    switch (kind)
    {
    case 0:
        formatValue(0x69E090u, value);
        break;
    case 1:
        formatValue(0x69E0A0u, value);
        break;
    case 2:
    {
        auto wholeOf = [&](float v, uint32_t a0)
        {
            ctx->f[12] = v;
            if (a0 != 0)
                call(rdram, ctx, runtime, 0x26C4A8u, {a0});
            else
                call(rdram, ctx, runtime, 0x26C4A8u, {});
            return static_cast<int32_t>(cvtWS(ctx->f[0]));
        };
        const int32_t hours = wholeOf(FPU_DIV_S(value, 3600.0f), caseAddr);
        const float rest = FPU_SUB_S(value, FPU_MUL_S(FPU_MUL_S(static_cast<float>(hours), 60.0f), 60.0f));
        const int32_t minutes = wholeOf(FPU_DIV_S(rest, 60.0f), 0);
        const int32_t seconds = wholeOf(FPU_SUB_S(rest, FPU_MUL_S(static_cast<float>(minutes), 60.0f)), 0);
        call(rdram, ctx, runtime, 0x314E00u, {text, 0x69E0B0u, static_cast<uint32_t>(hours), static_cast<uint32_t>(minutes),
                                              static_cast<uint32_t>(seconds)});
        break;
    }
    case 3:
        formatValue(0x69E0D0u, FPU_DIV_S(value, 1000.0f));
        break;
    default:
        setReg(ctx, 2, 0x69E0E0u); // v0 keeps the jump table address
        break;
    }
    retVoid(ctx);
}
