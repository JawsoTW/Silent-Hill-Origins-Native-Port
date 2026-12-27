// 0x209018 GetDqt(cinfo): libjpeg jdmarker get_dqt. Reads a DQT segment's length, then table after table: a byte
// with the precision (high nibble) and the table number (low nibble), traced (JTRC_DQT); a number of 4 or more is
// an error (JERR_DQT_INDEX). The table is allocated by jpeg_alloc_quant_table 0x21C008 when missing, and its 64
// values (16-bit when the precision is set, else 8-bit) are stored in zigzag order through jpeg_natural_order
// (0x6A56B8). With trace level 2 or more each row of 8 is traced (JTRC_QUANTVALS). A length that does not come out
// even is an error (JERR_BAD_LENGTH). Returns 1, or 0 when the source ran dry; the source position is saved back.
#include "ps2x_decomp.h"
#include "ps2x_br64_10804.h" // port 10804

PS2X_DECOMP(0x209018, GetDqt, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64);
    const Frame frame(ctx, 0xB0);
    const int saves[9][2] = {{19, 0x70}, {16, 0xA0}, {17, 0x90}, {18, 0x80}, {21, 0x50},
                             {22, 0x40}, {23, 0x30}, {30, 0x20}, {20, 0x60}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t naturalOrder = 0x6A56B8u;

    const uint32_t src = g.ld32(cinfo + 0x18u);
    uint32_t next = g.ld32(src), left = g.ld32(src + 4u);
    // INPUT_BYTE: refill through src->fill_input_buffer when empty; false when that fails
    const auto inputByte = [&](uint32_t &out) {
        if (left == 0)
        {
            setReg64(ctx, 4, cinfo64);
            call(rdram, ctx, runtime, g.ld32(src + 0xCu), {});
            if (reg64(ctx, 2) == 0)
                return false;
            next = g.ld32(src);
            left = g.ld32(src + 4u);
        }
        out = g.ld8(next);
        --left;
        ++next;
        return true;
    };
    const auto err = [&]() { return g.ld32(cinfo); };
    const auto errorExit = [&](uint32_t code) { // ERREXIT: a1 holds cinfo->err
        g.st32(err() + 0x14u, code);
        setReg64(ctx, 4, cinfo64);
        setReg(ctx, 5, err());
        call(rdram, ctx, runtime, g.ld32(err()), {});
    };

    uint32_t hi, lo;
    if (!inputByte(hi))
        return ret(ctx, 0u);
    if (!inputByte(lo))
        return ret(ctx, 0u);
    int64_t length = static_cast<int64_t>(static_cast<int32_t>(hi << 8)) + lo - 2;

    // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) blez / bgtz on the 64-bit length look at its low 32 bits
    if (br64(length) > 0)
    {
        do
        {
            uint32_t b;
            if (!inputByte(b))
                return ret(ctx, 0u);
            const uint32_t prec = static_cast<uint32_t>(static_cast<int32_t>(b) >> 4), n = b & 0xFu;
            g.st32(frame.at(0), prec);

            // TRACEMS2(cinfo, 1, JTRC_DQT, n, prec)
            g.st32(err() + 0x14u, 0x51u);
            g.st32(err() + 0x18u, n);
            g.st32(err() + 0x1Cu, prec);
            setReg64(ctx, 4, cinfo64);
            setReg(ctx, 5, 1u);
            call(rdram, ctx, runtime, g.ld32(err() + 4u), {}); // emit_message
            if (n >= 4)
            {
                // ERREXIT1(cinfo, JERR_DQT_INDEX, n)
                g.st32(err() + 0x14u, 0x1Fu);
                g.st32(err() + 0x18u, n);
                setReg64(ctx, 4, cinfo64);
                setReg(ctx, 5, err());
                call(rdram, ctx, runtime, g.ld32(err()), {});
            }

            const uint32_t slot = cinfo + 0xA4u + n * 4u; // quant_tbl_ptrs[n]
            if (g.ld32(slot) == 0)
            {
                setReg64(ctx, 4, cinfo64);
                call(rdram, ctx, runtime, 0x21C008u, {}); // jpeg_alloc_quant_table
                g.st32(slot, static_cast<uint32_t>(reg64(ctx, 2)));
            }
            const uint32_t table = g.ld32(slot);

            for (uint32_t i = 0; i < 64; ++i)
            {
                uint32_t value;
                if (g.ld32(frame.at(0)) != 0)
                {
                    uint32_t first, second;
                    if (!inputByte(first))
                        return ret(ctx, 0u);
                    if (!inputByte(second))
                        return ret(ctx, 0u);
                    value = (first << 8) + second;
                }
                else if (!inputByte(value))
                    return ret(ctx, 0u);
                g.st16(table + g.ld32(naturalOrder + i * 4u) * 2u, static_cast<uint16_t>(value));
            }

            if (static_cast<int32_t>(g.ld32(err() + 0x68u)) >= 2) // trace_level
            {
                uint32_t row = table;
                for (int32_t i = 0x38; i >= 0; i -= 8)
                {
                    // TRACEMS8(cinfo, 2, JTRC_QUANTVALS, quantval[i .. i + 7])
                    const uint32_t e = err();
                    for (uint32_t k = 0; k < 8; ++k)
                        g.st32(e + 0x18u + k * 4u, g.ld16(row + k * 2u));
                    g.st32(err() + 0x14u, 0x5Du);
                    setReg64(ctx, 4, cinfo64);
                    setReg(ctx, 5, 2u);
                    setReg(ctx, 6, e + 0x18u);
                    setReg(ctx, 7, e);
                    call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo) + 4u), {}); // emit_message
                    row += 16u;
                }
            }
            length -= 65;
            if (g.ld32(frame.at(0)) != 0)
                length -= 64;
        } while (static_cast<int32_t>(length) > 0);
    }

    if (length != 0)
        errorExit(0xBu); // JERR_BAD_LENGTH
    g.st32(src + 4u, left);
    g.st32(src, next);
    ret(ctx, 1u);
}
