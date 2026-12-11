// 0x20F8B8 CreateColorindex(cinfo): libjpeg jquant1 create_colorindex. The colour index table (one row per
// component, from alloc_sarray: cinfo +4: +8) maps each sample value to the nearest colour's step times the
// component's block size (sv_actual +0x14 divided down by each colour count +0x20 + ci * 4). The table's
// boundaries come from largest_input_value inline, through the 64-bit divide 0x328AE0. With ordered dithering
// (+0x58 == 1) each row is padded by 0xFF entries on both sides (is_padded +0x1C) copying the end values.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20F8B8, CreateColorindex, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0xE0);
    const int saves[9][2] = {{16, 0xD0}, {17, 0xC0}, {18, 0xB0}, {19, 0xA0}, {20, 0x90}, {21, 0x80}, {22, 0x70}, {23, 0x60}, {30, 0x50}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));

    const auto setLoHi = [ctx](uint32_t lo, uint32_t hi) {
        ctx->lo = sext(lo);
        ctx->hi = sext(hi);
    };
    // the 64-bit divide helper, with a0 / a1 as given and a2 / a3 as the game leaves them
    const auto divide64 = [&](uint64_t a, uint64_t b, uint32_t a2, uint32_t a3) {
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        setReg(ctx, 6, a2);
        setReg(ctx, 7, a3);
        return static_cast<int32_t>(call(rdram, ctx, runtime, 0x328AE0u, {}));
    };

    const uint32_t quant = g.ld32(cinfo + 0x1CCu);
    uint32_t pad;
    if (g.ld32(cinfo + 0x58u) == 1u) // JDITHER_ORDERED
    {
        g.st32(quant + 0x1Cu, 1u);
        pad = 0x1FEu;
    }
    else
    {
        g.st32(quant + 0x1Cu, 0u);
        pad = 0u;
    }
    const uint32_t table = call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 4u) + 8u), {cinfo, 1u, pad + 0x100u, g.ld32(cinfo + 0x78u)}); // alloc_sarray
    g.st32(quant + 0x18u, table);

    uint32_t last = g.ld32(cinfo + 0x78u);
    int32_t blockSize = static_cast<int32_t>(g.ld32(quant + 0x14u));
    for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x78u)); ++ci)
    {
        const uint32_t slot = static_cast<uint32_t>(ci) * 4u;
        const int32_t colours = static_cast<int32_t>(g.ld32(quant + 0x20u + slot));
        if (colours == 0)
        {
            // PS2RECOMP-QUIRK: div by 0 leaves lo = dividend < 0 ? 1 : -1 and hi = dividend, and the break 7 goes to
            // handleBreak and the game keeps going (the PS2 traps)
            setLoHi(blockSize < 0 ? 1u : 0xFFFFFFFFu, static_cast<uint32_t>(blockSize));
            runtime->handleBreak(rdram, ctx);
            blockSize = blockSize < 0 ? 1 : -1;
        }
        else if (colours == -1 && blockSize == INT32_MIN)
            setLoHi(static_cast<uint32_t>(INT32_MIN), 0u);
        else
        {
            setLoHi(static_cast<uint32_t>(blockSize / colours), static_cast<uint32_t>(blockSize % colours));
            blockSize /= colours;
        }
        if (pad != 0)
            g.st32(g.ld32(quant + 0x18u) + slot, g.ld32(g.ld32(quant + 0x18u) + slot) + 0xFFu);
        const uint32_t index = g.ld32(g.ld32(quant + 0x18u) + slot);
        const int32_t maxj = colours - 1;

        // largest_input_value(cinfo, ci, j, maxj) = ((2 * j + 1) * 0xFF + maxj) / (2 * maxj)
        int32_t largest = divide64(static_cast<uint64_t>(static_cast<int64_t>(maxj) + 0xFF), sext(static_cast<uint32_t>(maxj) << 1), slot,
                                   static_cast<uint32_t>(blockSize));
        uint32_t value = 0;      // step * blockSize
        uint32_t odd = 1;        // 2 * step + 1
        for (int32_t j = 0; j <= 0xFF; ++j)
        {
            const uint32_t at = index + static_cast<uint32_t>(j);
            while (largest < j)
            {
                odd += 2u;
                value += static_cast<uint32_t>(blockSize);
                const int64_t product = static_cast<int64_t>(static_cast<int32_t>(odd)) * 0xFF;
                setLoHi(static_cast<uint32_t>(product), static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
                largest = divide64(static_cast<uint64_t>(product + maxj), sext(static_cast<uint32_t>(maxj) << 1), at,
                                   static_cast<uint32_t>(blockSize));
            }
            g.st8(at, static_cast<uint8_t>(value));
        }
        if (pad != 0)
            for (uint32_t j = 1; j < 0x100u; ++j)
            {
                g.st8(index - j, g.ld8(index));
                g.st8(index + 0xFFu + j, g.ld8(index + 0xFFu));
            }
        last = 0;
    }
    ret(ctx, last);
}
