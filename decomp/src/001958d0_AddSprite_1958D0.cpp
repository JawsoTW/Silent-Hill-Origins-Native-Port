// 0x1958D0 AddSprite_1958D0(x, y, u, v, twice; f12 = scale): adds a 16x16 sprite to the packet at the cursor
// 0x338BBC (restarted at 0x338BB8 with room for 0xFE when the count 0x338BB4 is 0): texture corners (u, v) and
// (u + 16, v + 16) times 16 at +0 / +0x10, screen corners ((x, y) and (x + 1, y + 1) times scale, less the offset
// 0x338BA4 / 0x338BA8, times 0x338BAC / 0x338BB0, as integers) at +8 / +0x18. With `twice` a second copy follows,
// moved 8 down and right (a shadow). Each sprite takes 0x20 bytes and one from the count; at 0 the packet is sent
// (func_1957F8). Returns the count left (or the send's answer).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x1958D0, AddSprite_1958D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const int32_t x = int32_t(arg(ctx, 0)), y = int32_t(arg(ctx, 1));
    const uint32_t u = arg(ctx, 2), v = arg(ctx, 3), twice = arg(ctx, 4);
    const float scale = ctx->f[12];
    const Frame frame(ctx, 0x10);
    const uint32_t count = 0x338BB4u, base = 0x338BB8u, cursor = 0x338BBCu;
    const uint32_t offX = 0x338BA4u, offY = 0x338BA8u, scaleX = 0x338BACu, scaleY = 0x338BB0u;

    if (g.ld32(count) == 0)
    {
        g.st32(count, 0xFE);
        g.st32(cursor, g.ld32(base));
    }
    // PS2RECOMP-QUIRK: cvt.s.w / mul.s / sub.s / add.s / cvt.w.s go through the recompiler's FPU helpers.
    const float one = fbits(0x3F800000u);
    const float left = mul_s(cvtsw(x), scale), top = mul_s(cvtsw(y), scale);
    const float right = mul_s(add_s(cvtsw(x), one), scale), bottom = mul_s(add_s(cvtsw(y), one), scale);
    // a screen coordinate, as the game converts it (the integer is also left in f0)
    const auto screen = [&](float at, uint32_t offset, uint32_t factor) {
        const int32_t i = cvtws(mul_s(sub_s(at, g.ldf(offset)), g.ldf(factor)));
        ctx->f[0] = fbits(uint32_t(i));
        return uint32_t(i);
    };
    // one sprite at the cursor, its screen corners moved by `shift`
    const auto sprite = [&](uint32_t shift) {
        g.st16(g.ld32(cursor) + 8, uint16_t(screen(left, offX, scaleX) + shift));
        g.st16(g.ld32(cursor) + 0xA, uint16_t(screen(top, offY, scaleY) + shift));
        g.st16(g.ld32(cursor) + 0, uint16_t(u << 4));
        g.st16(g.ld32(cursor) + 2, uint16_t(v << 4));
        g.st16(g.ld32(cursor) + 0x18, uint16_t(screen(right, offX, scaleX) + shift));
        g.st16(g.ld32(cursor) + 0x1A, uint16_t(screen(bottom, offY, scaleY) + shift));
        g.st16(g.ld32(cursor) + 0x10, uint16_t((u + 0x10) << 4));
        g.st16(g.ld32(cursor) + 0x12, uint16_t((v + 0x10) << 4));
    };
    const auto next = [&] {
        g.st32(count, g.ld32(count) - 1);
        g.st32(cursor, g.ld32(cursor) + 0x20);
    };

    sprite(0);
    // the registers the send sees
    if (twice != 0)
    {
        next();
        sprite(8);
        setReg(ctx, 4, g.ld32(cursor));
        for (int r = 5; r <= 8; ++r)
            setReg(ctx, r, 0x340000u);
        setReg(ctx, 9, (v + 0x10) << 4);
        setReg(ctx, 10, (u + 0x10) << 4);
        setReg(ctx, 11, v << 4);
    }
    else
    {
        setReg(ctx, 4, g.ld32(cursor));
        setReg(ctx, 5, (v + 0x10) << 4);
        setReg(ctx, 6, (u + 0x10) << 4);
        setReg(ctx, 7, v << 4);
        setReg(ctx, 8, u << 4);
        for (int r = 9; r <= 11; ++r)
            setReg(ctx, r, 0x340000u);
    }
    next();
    const uint32_t left_ = g.ld32(count);
    if (left_ == 0)
        return (static_cast<void>(call(rdram, ctx, runtime, 0x1957F8u, {})), retVoid(ctx));
    ret(ctx, left_);
}
