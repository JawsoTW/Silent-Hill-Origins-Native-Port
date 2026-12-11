// 0x20C340 DecodeMcuDcRefine(cinfo, mcuData): libjpeg jdphuff decode_mcu_DC_refine. With restarts on and none left
// to go, process_restart first (discards the buffered bits, reads the marker, clears the DC predictions and EOBRUN,
// restarts_to_go back to restart_interval). Then one bit per MCU block (bit reader on the stack, refilled through
// jpeg_fill_bit_buffer 0x21F860), which sets 1 << Al (+0x19C) in the block's DC coefficient. Returns 1, or 0 when
// the restart marker or the bits ran out.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20C340, DecodeMcuDcRefine, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), mcuData = arg(ctx, 1);
    const Frame frame(ctx, 0x90);
    const int saves[6][2] = {{16, 0x80}, {17, 0x70}, {21, 0x30}, {18, 0x60}, {19, 0x50}, {20, 0x40}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));

    const uint32_t p1 = 1u << (g.ld32(cinfo + 0x19Cu) & 31u); // 1 << Al
    const uint32_t entropy = g.ld32(cinfo + 0x1BCu);
    if (g.ld32(cinfo + 0x114u) != 0 && g.ld32(entropy + 0x34u) == 0) // restart_interval, restarts_to_go
    {
        // process_restart
        const int32_t bitsLeft = static_cast<int32_t>(g.ld32(entropy + 0x18u));
        const uint32_t marker = g.ld32(cinfo + 0x1B8u);
        g.st32(marker + 0x18u, g.ld32(marker + 0x18u) + static_cast<uint32_t>((bitsLeft < 0 ? bitsLeft + 7 : bitsLeft) >> 3));
        g.st32(entropy + 0x18u, 0u);
        setReg(ctx, 5, -1 < bitsLeft ? 1u : 0u);
        setReg(ctx, 6, static_cast<uint32_t>(bitsLeft));
        setReg(ctx, 7, marker);
        const uint32_t ok = call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x1B8u) + 8u), {cinfo}); // read_restart_marker
        if (ok == 0)
            return ret(ctx, 0u);
        for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x148u)); ++ci)
            g.st32(entropy + 0x24u + static_cast<uint32_t>(ci) * 4u, 0u); // last_dc_val
        g.st32(entropy + 0x20u, 0u); // EOBRUN
        g.st32(entropy + 0x34u, g.ld32(cinfo + 0x114u));
        if (g.ld32(cinfo + 0x1A0u) == 0) // unread_marker
            g.st32(entropy + 8u, 0u); // insufficient_data
    }

    // bitread_working_state: next_input_byte, bytes_in_buffer, get_buffer, bits_left, cinfo
    const uint32_t br = frame.at(0);
    g.st32(br + 0x14u, cinfo);
    const uint32_t src = g.ld32(cinfo + 0x18u);
    g.st32(br, g.ld32(src));
    g.st32(br + 4u, g.ld32(src + 4u));
    uint64_t getBuffer = g.ld64(entropy + 0x10u);
    int32_t bits = static_cast<int32_t>(g.ld32(entropy + 0x18u));
    for (int32_t b = 0; b < static_cast<int32_t>(g.ld32(cinfo + 0x164u)); ++b)
    {
        const uint32_t block = g.ld32(mcuData + static_cast<uint32_t>(b) * 4u);
        if (bits <= 0)
        {
            setReg(ctx, 4, br);
            setReg64(ctx, 5, getBuffer);
            setReg(ctx, 6, static_cast<uint32_t>(bits));
            setReg(ctx, 7, 1u);
            const uint32_t filled = call(rdram, ctx, runtime, 0x21F860u, {}); // jpeg_fill_bit_buffer(br, get, bits, 1)
            getBuffer = g.ld64(br + 8u);
            if (filled == 0)
                return ret(ctx, 0u);
            bits = static_cast<int32_t>(g.ld32(br + 0x10u));
        }
        --bits;
        if ((getBuffer >> (static_cast<uint32_t>(bits) & 63u)) & 1u)
            g.st16(block, static_cast<uint16_t>(g.ld16(block) | p1));
    }
    g.st32(g.ld32(cinfo + 0x18u), g.ld32(br));
    g.st32(g.ld32(cinfo + 0x18u) + 4u, g.ld32(br + 4u));
    g.st64(entropy + 0x10u, getBuffer);
    g.st32(entropy + 0x18u, static_cast<uint32_t>(bits));
    g.st32(entropy + 0x34u, g.ld32(entropy + 0x34u) - 1u); // restarts_to_go
    ret(ctx, 1u);
}
