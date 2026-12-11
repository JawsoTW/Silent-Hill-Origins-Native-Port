// 0x21C6C8 DecompressData(cinfo, output): libjpeg jdcoefct decompress_data (buffered image). Lets the input side
// run ahead (inputctl +0x1B4: consume_input) until it has passed the output row (input scan +0x90 / row +0x94
// against output scan +0x98 / row +0x9C), returning 0 when it suspends. Then for each needed component (+0xD8,
// 0x54 bytes) it takes the row's coefficient blocks from the virtual array (coef +0x1AC: +0x48 + ci * 4, through
// access_virt_barray cinfo +4: +0x20), works out the block rows (a partial last row: height in blocks mod
// v_samp), and runs the component's inverse DCT (+0x1C0: +4 + ci * 4) on every block into output[ci]. Returns 3
// (row done) or 4 (scan done) after stepping the output row.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21C6C8, DecompressData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), output = arg(ctx, 1);
    const Frame frame(ctx, 0xE0);
    const int saves[9][2] = {{19, 0xA0}, {16, 0xD0}, {17, 0xC0}, {18, 0xB0}, {20, 0x90}, {21, 0x80}, {22, 0x70}, {23, 0x60}, {30, 0x50}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));

    const uint32_t coef = g.ld32(cinfo + 0x1ACu);
    const uint32_t lastRow = g.ld32(cinfo + 0x140u) - 1u;
    setReg(ctx, 5, g.ld32(cinfo + 0x98u));
    setReg(ctx, 6, g.ld32(cinfo + 0x90u));
    // wait for the input side
    for (;;)
    {
        const int32_t inScan = static_cast<int32_t>(g.ld32(cinfo + 0x90u)), outScan = static_cast<int32_t>(g.ld32(cinfo + 0x98u));
        if (!(inScan < outScan || (inScan == outScan && !(g.ld32(cinfo + 0x9Cu) < g.ld32(cinfo + 0x94u)))))
            break;
        if (call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x1B4u)), {cinfo}) == 0) // consume_input
        {
            ret(ctx, 0u); // JPEG_SUSPENDED
            return;
        }
        setReg(ctx, 5, g.ld32(cinfo + 0x90u));
    }

    uint32_t comp = g.ld32(cinfo + 0xD8u);
    for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x24u)); ++ci, comp += 0x54u)
    {
        if (g.ld32(comp + 0x30u) == 0) // not needed
            continue;
        const uint32_t outRow = g.ld32(cinfo + 0x9Cu);
        const uint32_t vSamp = g.ld32(comp + 0xCu);
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(outRow)) * static_cast<int32_t>(vSamp);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        setReg(ctx, 9, comp + 0x54u);
        setReg(ctx, 10, static_cast<uint32_t>(ci) + 1u);
        const uint32_t buffer = call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 4u) + 0x20u),
                                     {cinfo, g.ld32(coef + 0x48u + static_cast<uint32_t>(ci) * 4u), static_cast<uint32_t>(product), vSamp, 0u}); // access_virt_barray
        int32_t blockRows;
        if (g.ld32(cinfo + 0x9Cu) < lastRow)
            blockRows = static_cast<int32_t>(g.ld32(comp + 0xCu));
        else
        {
            const uint32_t v = g.ld32(comp + 0xCu), height = g.ld32(comp + 0x20u);
            uint32_t rem;
            if (v == 0)
            {
                // PS2RECOMP-QUIRK: the break 7 goes to handleBreak and the game keeps going (the PS2 traps); divu by 0
                // then leaves lo all ones and the dividend in HI
                runtime->handleBreak(rdram, ctx);
                ctx->lo = sext(0xFFFFFFFFu);
                rem = height;
            }
            else
            {
                ctx->lo = sext(height / v);
                rem = height % v;
            }
            ctx->hi = sext(rem);
            blockRows = static_cast<int32_t>(rem != 0 ? rem : v);
        }
        const uint32_t idct = g.ld32(g.ld32(cinfo + 0x1C0u) + 4u + static_cast<uint32_t>(ci) * 4u);
        uint32_t out = g.ld32(output + static_cast<uint32_t>(ci) * 4u);
        for (int32_t row = 0; row < blockRows; ++row)
        {
            uint32_t block = g.ld32(buffer + static_cast<uint32_t>(row) * 4u);
            uint32_t col = 0;
            for (uint32_t n = 0; n < g.ld32(comp + 0x1Cu); ++n, block += 0x80u)
            {
                setReg(ctx, 9, comp + 0x54u);
                setReg(ctx, 10, static_cast<uint32_t>(ci) + 1u);
                setReg(ctx, 11, buffer);
                call(rdram, ctx, runtime, idct, {cinfo, comp, block, out, col}); // inverse_DCT
                col += g.ld32(comp + 0x24u);
            }
            out += g.ld32(comp + 0x24u) << 2;
        }
        setReg(ctx, 9, comp + 0x54u); // saved around the calls
        setReg(ctx, 10, static_cast<uint32_t>(ci) + 1u);
        setReg(ctx, 11, buffer);
    }
    const uint32_t next = g.ld32(cinfo + 0x9Cu) + 1u;
    g.st32(cinfo + 0x9Cu, next);
    ret(ctx, next < g.ld32(cinfo + 0x140u) ? 3u : 4u);
}
