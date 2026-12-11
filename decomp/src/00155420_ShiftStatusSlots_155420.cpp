// 0x155420 ShiftStatusSlots(row, left): moves the five slots of a status row (words at +0x74, floats at +0x88)
// one place. First the slot that falls off is cleared in the table at +0x50 (8 bytes an entry): going left (left
// != 0) the one of slot 0 when +0xA0 >= 3; going right the one of slot 4 when +0x9C - +0xA0 >= 4. Going right slot 0
// is filled by 0x1555B8 (row, 0, 1, the slots, the old words - 4, the old floats - 4) and the others take the old
// ones before them; going left the others take the old ones after them and slot 4 is filled by 0x1555B8 (row,
// left, 5, ...). Leaves v0 = 0 and f0 as the game does.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x155420, ShiftStatusSlots, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t row = arg(ctx, 0);
    const uint64_t left = reg64(ctx, 5);
    const Frame frame(ctx, 0xC0);
    const uint32_t sp = frame.at(0);
    const int saves[8][2] = {{17, 0xA0}, {21, 0x60}, {16, 0xB0}, {18, 0x90}, {19, 0x80}, {20, 0x70}, {22, 0x50}, {31, 0x40}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const uint32_t words = row + 0x74u, floats = row + 0x88u, oldWords = sp, oldFloats = sp + 0x20u;
    for (uint32_t k = 0; k < 20; k += 4)
        g.st32(oldWords + k, g.ld32(words + k));
    for (uint32_t k = 0; k < 20; k += 4)
        g.st32(oldFloats + k, g.ld32(floats + k));

    if (left != 0)
    {
        if (!(static_cast<int32_t>(g.ld32(row + 0xA0u)) < 3))
            g.st32(row + (g.ld32(row + 0x74u) << 3) + 0x50u, 0u);
    }
    else if (!(static_cast<int32_t>(g.ld32(row + 0x9Cu) - g.ld32(row + 0xA0u)) < 4))
        g.st32(row + (g.ld32(row + 0x84u) << 3) + 0x50u, 0u);

    for (uint32_t i = 0; i < 5; ++i)
    {
        const bool fill = left != 0 ? i == 4 : i == 0;
        const uint32_t from = left != 0 ? i + 1u : i - 1u; // the old slot this one takes
        if (fill)
        {
            setReg64(ctx, 4, sext(row));
            setReg64(ctx, 5, left);
            setReg(ctx, 6, left != 0 ? 5u : 1u);
            setReg(ctx, 7, words + i * 4u);
            setReg(ctx, 8, oldWords + from * 4u);
            setReg(ctx, 9, oldFloats + from * 4u);
            call(rdram, ctx, runtime, 0x1555B8u, {});
            g.st32(words + i * 4u, static_cast<uint32_t>(reg64(ctx, 2)));
            continue;
        }
        const uint32_t w = g.ld32(oldWords + from * 4u);
        ctx->f[0] = g.ldf(oldFloats + from * 4u);
        g.st32(words + i * 4u, w);
        g.stf(floats + i * 4u, ctx->f[0]);
    }

    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    ret(ctx, 0u);
}
