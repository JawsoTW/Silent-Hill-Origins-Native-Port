// 0x1E3FA8 BuildFadeTables_1E3FA8(): fills two global tables. 256 colours at 0x6F9680 (4 bytes each): for t = i / 255,
// red and blue = 247 * 0.3 * t^0.8 + 4 and green = 247 * t^0.35 + 4 (0x26CFB0 = powf), each kept in 4..251; the
// alpha bytes go to the next table's spacing (0x6F9B83 + 4 * i) as 255. Then 64 words at 0x6F9A80 = (int)(4 *
// sin(2 * pi * i / 64)) (0x26C590 = sinf).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1E3FA8, BuildFadeTables_1E3FA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ramp = 0x6F9680u, alpha = 0x6F9B83u, wave = 0x6F9A80u;
    auto clampByte = [](int32_t v) { return v < 4 ? 4 : (v < 0xFC ? v : 0xFB); };
    auto plus4 = [](int32_t v) { return static_cast<int32_t>(static_cast<uint32_t>(v) + 4u); };
    int32_t green = 0;
    for (int32_t i = 0; i < 0x100; ++i)
    {
        const float t = FPU_DIV_S(static_cast<float>(i), 255.0f);
        ctx->f[12] = t;
        ctx->f[13] = asFloat(0x3EB33333u);
        call(rdram, ctx, runtime, 0x26CFB0u, {});
        float greenF = ctx->f[0];
        ctx->f[12] = t;
        ctx->f[13] = asFloat(0x3F4CCCCDu);
        call(rdram, ctx, runtime, 0x26CFB0u, {});
        const float redF = FPU_MUL_S(FPU_MUL_S(ctx->f[0], asFloat(0x3E99999Au)), 247.0f);
        greenF = FPU_MUL_S(FPU_MUL_S(greenF, 1.0f), 247.0f);
        const int32_t redRaw = plus4(cvtWS(redF)), red = clampByte(redRaw);
        green = clampByte(plus4(cvtWS(greenF)));
        setReg(ctx, 4, static_cast<uint32_t>(red)); // left for the next call, as the game leaves them
        setReg(ctx, 5, static_cast<uint32_t>(redRaw));
        setReg(ctx, 6, static_cast<uint32_t>(red));
        g.st8(ramp + i * 4u, static_cast<uint8_t>(red));
        g.st8(ramp + i * 4u + 1u, static_cast<uint8_t>(green));
        g.st8(ramp + i * 4u + 2u, static_cast<uint8_t>(red));
        g.st8(alpha + i * 4u, 0xFF);
    }
    for (int32_t i = 0; i < 0x40; ++i)
    {
        const float a = FPU_MUL_S(FPU_MUL_S(static_cast<float>(i), 0.015625f), asFloat(0x40490FDBu));
        ctx->f[12] = FPU_ADD_S(a, a);
        call(rdram, ctx, runtime, 0x26C590u, {});
        ctx->f[0] = FPU_MUL_S(ctx->f[0], 4.0f);
        const int32_t w = cvtWS(ctx->f[0]);
        std::memcpy(&ctx->f[1], &w, 4);
        g.st32(wave + i * 4u, static_cast<uint32_t>(w));
    }
    setReg(ctx, 3, static_cast<uint32_t>(green));
    ret(ctx, 0);
}
