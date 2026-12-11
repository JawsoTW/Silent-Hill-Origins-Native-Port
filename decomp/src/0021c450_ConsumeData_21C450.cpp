// 0x21C450 ConsumeData(cinfo): libjpeg jdcoefct consume_data. Takes each scan component's rows of the virtual
// coefficient arrays for the input row (access_virt_barray cinfo +4: +0x20, writable), then for each MCU row of
// the iMCU row (coef +0x1AC: offset +0x18, rows +0x1C) and each MCU from the saved column (+0x14) on, points the
// MCU block list (coef +0x20) at the blocks and decodes it (entropy +0x1BC: +4). A suspended decode saves the
// place and returns 0. After the row, the input row steps on: 3 with the next row set up (start_iMCU_row inline),
// or 4 after finish_input_pass (inputctl +0x1B4: +0xC).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21C450, ConsumeData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    const int saves[6][2] = {{16, 0x70}, {17, 0x60}, {18, 0x50}, {19, 0x40}, {20, 0x30}, {21, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));

    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };
    const uint32_t coef = g.ld32(cinfo + 0x1ACu);
    const uint32_t buffers = frame.at(0);
    for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x148u)); ++ci)
    {
        const uint32_t comp = g.ld32(cinfo + 0x14Cu + static_cast<uint32_t>(ci) * 4u);
        const uint32_t vSamp = g.ld32(comp + 0xCu);
        const uint32_t first = mult(g.ld32(cinfo + 0x94u), vSamp);
        setReg(ctx, 9, comp);
        const uint32_t array = g.ld32(coef + 0x48u + (g.ld32(comp + 4u) << 2));
        g.st32(buffers + static_cast<uint32_t>(ci) * 4u,
               call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 4u) + 0x20u), {cinfo, array, first, vSamp, 1u})); // access_virt_barray
    }

    const uint32_t mcuBuffer = coef + 0x20u;
    for (int32_t y = static_cast<int32_t>(g.ld32(coef + 0x18u)); y < static_cast<int32_t>(g.ld32(coef + 0x1Cu)); ++y)
    {
        for (uint32_t col = g.ld32(coef + 0x14u); col < g.ld32(cinfo + 0x15Cu); ++col)
        {
            uint32_t blkn = 0;
            setReg(ctx, 11, 0u);
            for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x148u)); ++ci)
            {
                const uint32_t comp = g.ld32(cinfo + 0x14Cu + static_cast<uint32_t>(ci) * 4u);
                setReg(ctx, 9, comp);
                const uint32_t startCol = mult(col, g.ld32(comp + 0x34u));
                if (static_cast<int32_t>(g.ld32(comp + 0x38u)) <= 0)
                    continue;
                const uint32_t buffer = g.ld32(buffers + static_cast<uint32_t>(ci) * 4u);
                setReg(ctx, 10, startCol << 7);
                setReg(ctx, 8, buffer);
                setReg(ctx, 7, mcuBuffer);
                for (int32_t yi = 0; yi < static_cast<int32_t>(g.ld32(comp + 0x38u)); ++yi)
                {
                    uint32_t block = g.ld32(buffer + static_cast<uint32_t>(yi + y) * 4u) + (startCol << 7);
                    setReg(ctx, 6, static_cast<uint32_t>(yi) + 1u);
                    for (int32_t xi = 0; xi < static_cast<int32_t>(g.ld32(comp + 0x34u)); ++xi, block += 0x80u)
                    {
                        g.st32(mcuBuffer + blkn * 4u, block);
                        ++blkn;
                        setReg(ctx, 11, blkn);
                    }
                }
            }
            if (call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x1BCu) + 4u), {cinfo, mcuBuffer}) == 0) // decode_mcu
            {
                g.st32(coef + 0x14u, col);
                g.st32(coef + 0x18u, static_cast<uint32_t>(y));
                ret(ctx, 0u); // JPEG_SUSPENDED
                return;
            }
        }
        g.st32(coef + 0x14u, 0u);
    }

    const uint32_t row = g.ld32(cinfo + 0x94u) + 1u, total = g.ld32(cinfo + 0x140u);
    g.st32(cinfo + 0x94u, row);
    if (row < total)
    {
        // start_iMCU_row
        const uint32_t c = g.ld32(cinfo + 0x1ACu);
        if (static_cast<int32_t>(g.ld32(cinfo + 0x148u)) >= 2)
            g.st32(c + 0x1Cu, 1u);
        else if (row < total - 1u)
            g.st32(c + 0x1Cu, g.ld32(g.ld32(cinfo + 0x14Cu) + 0xCu));
        else
            g.st32(c + 0x1Cu, g.ld32(g.ld32(cinfo + 0x14Cu) + 0x48u));
        g.st32(c + 0x18u, 0u);
        g.st32(c + 0x14u, 0u);
        ret(ctx, 3u); // JPEG_ROW_COMPLETED
        return;
    }
    setReg(ctx, 5, total);
    call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x1B4u) + 0xCu), {cinfo}); // finish_input_pass
    ret(ctx, 4u); // JPEG_SCAN_COMPLETED
}
