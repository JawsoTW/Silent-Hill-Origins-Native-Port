// 0x20F668 CreateColormap(cinfo): libjpeg jquant1 create_colormap. Picks the colour counts (SelectNcolors_20F4B8
// into quantizer +0x20), traces them (message 0x5E with the three counts for 3 components, else 0x5F), takes the
// colormap rows from alloc_sarray (cinfo +4: +8) and fills each component's row with the evenly spaced output
// values (j * 0xFF + maxj / 2) / maxj (the 64-bit divide 0x328AE0), repeated in blocks. Keeps the colormap and
// its size in the quantizer (+0x10 / +0x14). Returns 0, or the component count with none.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20F668, CreateColormap, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0xF0);
    const int saves[9][2] = {{19, 0xB0}, {21, 0x90}, {16, 0xE0}, {17, 0xD0}, {18, 0xC0}, {20, 0xA0}, {22, 0x80}, {30, 0x60}, {23, 0x70}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x50), reg64(ctx, 31));

    const auto setLoHi = [ctx](uint32_t lo, uint32_t hi) {
        ctx->lo = sext(lo);
        ctx->hi = sext(hi);
    };
    const auto mult = [&](int32_t a, int32_t b) {
        const int64_t product = static_cast<int64_t>(a) * b;
        setLoHi(static_cast<uint32_t>(product), static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return product;
    };

    const uint32_t quant = g.ld32(cinfo + 0x1CCu);
    const int32_t total = static_cast<int32_t>(call(rdram, ctx, runtime, 0x20F4B8u, {cinfo, quant + 0x20u})); // SelectNcolors
    const uint32_t err = g.ld32(cinfo);
    if (g.ld32(cinfo + 0x78u) == 3u)
    {
        g.st32(err + 0x18u, static_cast<uint32_t>(total));
        g.st32(err + 0x1Cu, g.ld32(quant + 0x20u));
        g.st32(err + 0x20u, g.ld32(quant + 0x24u));
        g.st32(err + 0x24u, g.ld32(quant + 0x28u));
        g.st32(g.ld32(cinfo) + 0x14u, 0x5Eu); // JTRC_QUANT_3_NCOLORS
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo) + 4u), {cinfo, 1u, err + 0x18u, 0x5Eu}); // emit_message
    }
    else
    {
        g.st32(err + 0x14u, 0x5Fu); // JTRC_QUANT_NCOLORS
        g.st32(g.ld32(cinfo) + 0x18u, static_cast<uint32_t>(total));
        setReg(ctx, 6, err);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo) + 4u), {cinfo, 1u});
    }
    const uint32_t colormap = call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 4u) + 8u),
                                   {cinfo, 1u, static_cast<uint32_t>(total), g.ld32(cinfo + 0x78u)}); // alloc_sarray

    uint32_t last = g.ld32(cinfo + 0x78u);
    int32_t blockDist = total;
    for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x78u)); ++ci)
    {
        const int32_t colours = static_cast<int32_t>(g.ld32(quant + 0x20u + static_cast<uint32_t>(ci) * 4u));
        int32_t blockSize;
        if (colours == 0)
        {
            // PS2RECOMP-QUIRK: div by 0 leaves lo = dividend < 0 ? 1 : -1 and hi = dividend, and the break 7 goes to
            // handleBreak and the game keeps going (the PS2 traps)
            blockSize = blockDist < 0 ? 1 : -1;
            setLoHi(static_cast<uint32_t>(blockSize), static_cast<uint32_t>(blockDist));
            runtime->handleBreak(rdram, ctx);
        }
        else if (colours == -1 && blockDist == INT32_MIN)
        {
            blockSize = INT32_MIN;
            setLoHi(static_cast<uint32_t>(INT32_MIN), 0u);
        }
        else
        {
            blockSize = blockDist / colours;
            setLoHi(static_cast<uint32_t>(blockSize), static_cast<uint32_t>(blockDist % colours));
        }
        if (colours > 0)
        {
            const int32_t maxj = colours - 1;
            for (int32_t j = 0; j < colours; ++j)
            {
                const int64_t scaled = mult(j, 0xFF);
                setReg64(ctx, 4, static_cast<uint64_t>(scaled + maxj / 2));
                setReg(ctx, 5, static_cast<uint32_t>(maxj));
                const uint8_t value = static_cast<uint8_t>(call(rdram, ctx, runtime, 0x328AE0u, {})); // (j * 0xFF + maxj / 2) / maxj
                int32_t ptr = static_cast<int32_t>(mult(j, blockSize));
                for (; ptr < total; ptr = static_cast<int32_t>(static_cast<uint32_t>(ptr) + static_cast<uint32_t>(blockDist)))
                {
                    if (blockSize > 0)
                        setReg(ctx, 7, colormap + static_cast<uint32_t>(ci) * 4u);
                    for (int32_t k = 0; k < blockSize; ++k)
                        g.st8(g.ld32(colormap + static_cast<uint32_t>(ci) * 4u) + static_cast<uint32_t>(ptr + k), value);
                }
                setReg(ctx, 6, static_cast<uint32_t>(ptr));
            }
            mult(colours, 0xFF);
        }
        blockDist = blockSize;
        last = 0;
    }
    g.st32(quant + 0x14u, static_cast<uint32_t>(total));
    g.st32(quant + 0x10u, colormap);
    ret(ctx, last);
}
