// 0x322AC0 PrintScientific (put, out, &room, x (double)): nothing when no room is left (0); a negative x prints '-' (put(out, &room, '-'),
// room - 1) and is negated; then scales x by tens into the range the constants at 0x6B25A8 / 0x6B25B0 and 1.0 give,
// counting the exponent; prints the scaled mantissa (x * the value at 0x6B25B8, made an integer by 0x329270 / 0x322A30)
// with the format at 0x6B2590 and the exponent with 0x6B2598 (or 0x6B25A0 when negative), both through 0x323A58; returns
// the characters printed (soft-float doubles: compare 0x1F7BF0, sub 0x1F7660, mul 0x1F76C8, div 0x1F7970)
#include "decomp_d.h"

PS2X_DECOMP(0x322AC0, PrintScientific, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint64_t put = reg64(ctx, 4), out = reg64(ctx, 5), room = reg64(ctx, 6);
    uint64_t x = reg64(ctx, 7);
    const uint32_t roomAt = arg(ctx, 2);
    auto dcall = [&](uint32_t fn, uint64_t a, uint64_t b) {
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        jal(rdram, ctx, runtime, fn);
        return reg64(ctx, 2);
    };
    const uint64_t ten = 0x4024000000000000ull, one = 0x3FF0000000000000ull;
    if (g.ld32(roomAt) == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t printed = 0;
    int32_t exponent = 0;
    if (static_cast<int32_t>(dcall(0x1F7BF0u, x, 0)) < 0)
    {
        x = dcall(0x1F7660u, 0, x);
        printed = 1;
        setReg64(ctx, 4, out);
        setReg64(ctx, 5, room);
        setReg(ctx, 6, '-');
        jal(rdram, ctx, runtime, static_cast<uint32_t>(put));
        g.st32(roomAt, g.ld32(roomAt) - 1);
    }
    if (static_cast<int32_t>(dcall(0x1F7BF0u, x, g.ld64(0x6B25A8u))) < 0)
    {
        while (static_cast<int32_t>(dcall(0x1F7BF0u, x, g.ld64(0x6B25B0u))) < 0)
        {
            exponent--;
            x = dcall(0x1F76C8u, x, ten);
        }
    }
    else if (static_cast<int32_t>(dcall(0x1F7BF0u, x, one)) >= 0)
    {
        while (static_cast<int32_t>(dcall(0x1F7BF0u, x, one)) >= 0) // (the game compares once more before the first divide)
        {
            exponent++;
            x = dcall(0x1F7970u, x, ten);
        }
    }
    setReg64(ctx, 4, dcall(0x1F76C8u, x, g.ld64(0x6B25B8u)));
    jal(rdram, ctx, runtime, 0x329270u);
    setReg64(ctx, 4, reg64(ctx, 2));
    jal(rdram, ctx, runtime, 0x322A30u);
    const uint64_t mantissa = reg64(ctx, 2);
    auto print = [&](uint32_t format, uint64_t value) {
        setReg64(ctx, 4, put);
        setReg64(ctx, 5, out);
        setReg64(ctx, 6, room);
        setReg(ctx, 7, format);
        setReg64(ctx, 8, value);
        jal(rdram, ctx, runtime, 0x323A58u);
        printed += reg(ctx, 2);
    };
    print(0x6B2590u, mantissa);
    print(exponent < 0 ? 0x6B25A0u : 0x6B2598u, sext(static_cast<uint32_t>(exponent)));
    ret(ctx, printed);
}
