// 0x21C120 DecompressOnepass(cinfo, output_buf): libjpeg jdcoefct decompress_onepass, with start_iMCU_row inline.
// For each MCU row left in this iMCU row and each MCU left in it: clears the MCU's blocks (jzero_far 0x212270),
// has the entropy decoder (+0x1BC: +4) fill them (returns 0, suspended, when it cannot), then runs each needed
// component's inverse DCT (cinfo +0x1C0: +4 + index * 4) over the blocks that are inside the image. Then moves to
// the next iMCU row (3), or finishes the input pass (+0x1B4: +0xC) after the last (4). Coefficient controller
// (+0x1AC): +0x14 MCU_ctr, +0x18 MCU_vert_offset, +0x1C MCU_rows_per_iMCU_row, +0x20 MCU_buffer.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21C120, DecompressOnepass, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64), outputBuf = arg(ctx, 1);
    const Frame frame(ctx, 0x130);
    std::memcpy(mem(rdram, frame.at(0x120)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x110)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x100)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0xF0)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0xE0)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0xD0)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0xC0)), &ctx->r[22], 16);
    std::memcpy(mem(rdram, frame.at(0xB0)), &ctx->r[23], 16);
    std::memcpy(mem(rdram, frame.at(0xA0)), &ctx->r[30], 16);
    st<uint64_t>(rdram, frame.at(0x90), reg64(ctx, 31));
    const auto i32 = [&](uint32_t a) { return static_cast<int32_t>(g.ld32(a)); };
    const auto setLoHi = [&](int64_t p) {
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
    };
    const uint32_t lastMcuCol = g.ld32(cinfo + 0x15Cu) - 1u, lastImcuRow = g.ld32(cinfo + 0x140u) - 1u;
    const uint32_t coef = g.ld32(cinfo + 0x1ACu), buffer = coef + 0x20u;
    g.st32(frame.at(0), outputBuf);
    g.st32(frame.at(4), lastMcuCol);
    g.st32(frame.at(8), lastImcuRow);
    setReg(ctx, 11, coef); // t3 holds the controller throughout (saved around the calls)

    for (int32_t yoffset = i32(coef + 0x18u); yoffset < i32(coef + 0x1Cu); g.st32(coef + 0x14u, 0), ++yoffset)
    {
        for (uint32_t col = g.ld32(coef + 0x14u); !(lastMcuCol < col); ++col)
        {
            g.st32(frame.at(0xC), buffer);
            setReg(ctx, 4, g.ld32(buffer));
            setReg(ctx, 5, g.ld32(cinfo + 0x164u) << 7);
            call(rdram, ctx, runtime, 0x212270u, {}); // jzero_far(MCU_buffer[0], blocks_in_MCU * 128)
            setReg(ctx, 11, coef);
            setReg64(ctx, 4, cinfo64);
            setReg(ctx, 5, buffer);
            call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x1BCu) + 4u), {}); // decode_mcu
            setReg(ctx, 11, coef);
            if (reg64(ctx, 2) == 0)
            {
                g.st32(coef + 0x14u, col);
                g.st32(coef + 0x18u, static_cast<uint32_t>(yoffset));
                return ret(ctx, 0u); // JPEG_SUSPENDED
            }
            uint32_t blkn = 0;
            setReg(ctx, 10, blkn);
            setReg(ctx, 6, 0);
            const bool notLastCol = col < lastMcuCol;
            for (int32_t ci = 0; ci < i32(cinfo + 0x148u); ++ci)
            {
                const uint32_t comp = g.ld32(cinfo + 0x14Cu + static_cast<uint32_t>(ci) * 4u);
                setReg(ctx, 9, static_cast<uint32_t>(ci + 1));
                if (g.ld32(comp + 0x30u) == 0)
                {
                    blkn += g.ld32(comp + 0x3Cu);
                    setReg(ctx, 10, blkn);
                }
                else
                {
                    const uint32_t index = g.ld32(comp + 4u);
                    const uint32_t idct = g.ld32(g.ld32(cinfo + 0x1C0u) + (index << 2) + 4u);
                    const int32_t usefulWidth = i32(comp + (notLastCol ? 0x34u : 0x44u));
                    const int64_t rowOff = static_cast<int64_t>(yoffset) * i32(comp + 0x24u);
                    setLoHi(rowOff);
                    setReg(ctx, 6, 0);
                    const int64_t startCol = static_cast<int64_t>(static_cast<int32_t>(col)) * i32(comp + 0x40u);
                    setLoHi(startCol);
                    uint32_t outputPtr = g.ld32(outputBuf + (index << 2)) + (static_cast<uint32_t>(rowOff) << 2);
                    for (int32_t yindex = 0; yindex < i32(comp + 0x38u); ++yindex)
                    {
                        if (g.ld32(cinfo + 0x94u) < lastImcuRow || yoffset + yindex < i32(comp + 0x48u))
                        {
                            uint32_t outputCol = static_cast<uint32_t>(startCol);
                            uint32_t block = g.ld32(frame.at(0xC)) + (blkn << 2);
                            for (int32_t x = usefulWidth; x > 0; --x, block += 4u)
                            {
                                setReg64(ctx, 4, cinfo64);
                                setReg(ctx, 5, comp);
                                setReg(ctx, 6, g.ld32(block));
                                setReg(ctx, 7, outputPtr);
                                setReg(ctx, 8, outputCol);
                                call(rdram, ctx, runtime, idct, {}); // inverse_DCT
                                setReg(ctx, 9, static_cast<uint32_t>(ci + 1));
                                setReg(ctx, 10, blkn);
                                setReg(ctx, 11, coef);
                                outputCol += g.ld32(comp + 0x24u);
                            }
                        }
                        setReg(ctx, 6, static_cast<uint32_t>(yindex + 1));
                        blkn += g.ld32(comp + 0x34u);
                        setReg(ctx, 10, blkn);
                        outputPtr += g.ld32(comp + 0x24u) << 2;
                    }
                }
                setReg(ctx, 6, static_cast<uint32_t>(ci + 1));
            }
        }
    }

    g.st32(cinfo + 0x9Cu, g.ld32(cinfo + 0x9Cu) + 1u);
    const uint32_t row = g.ld32(cinfo + 0x94u) + 1u, total = g.ld32(cinfo + 0x140u);
    g.st32(cinfo + 0x94u, row);
    if (row < total)
    {
        // start_iMCU_row
        uint32_t rows = 1;
        if (!(i32(cinfo + 0x148u) >= 2))
        {
            const uint32_t comp0 = g.ld32(cinfo + 0x14Cu);
            rows = row < total - 1u ? g.ld32(comp0 + 0xCu) : g.ld32(comp0 + 0x48u);
        }
        g.st32(coef + 0x1Cu, rows);
        g.st32(coef + 0x18u, 0);
        g.st32(coef + 0x14u, 0);
        return ret(ctx, 3u); // JPEG_ROW_COMPLETED
    }
    setReg64(ctx, 4, cinfo64);
    call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x1B4u) + 0xCu), {}); // finish_input_pass
    ret(ctx, 4u); // JPEG_SCAN_COMPLETED
}
