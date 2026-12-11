// 0x208380 GetSof(cinfo, is_prog, is_arith): libjpeg jdmarker get_sof. Stores the two flags, reads the length,
// precision, height, width and component count (traced, JTRC_SOF); a second SOF is JERR_SOF_DUPLICATE, a zero size
// or component count JERR_EMPTY_IMAGE, and a length that is not 8 + 3 per component JERR_BAD_LENGTH. The component
// table is allocated (alloc_small, JPOOL_IMAGE, 0x54 each) unless there is one, then each component's id, sampling
// factors and quant table are read (traced, JTRC_SOF_COMPONENT). Marks the SOF as seen and saves the source position
// back; returns 1, or 0 straight away when the source ran dry.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x208380, GetSof, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64);
    const Frame frame(ctx, 0x70);
    const int saves[6][2] = {{18, 0x40}, {16, 0x60}, {17, 0x50}, {20, 0x20}, {21, 0x10}, {19, 0x30}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t src = g.ld32(cinfo + 0x18u);
    uint32_t next = g.ld32(src), left = g.ld32(src + 4u);
    g.st32(cinfo + 0xDCu, arg(ctx, 1)); // progressive_mode
    g.st32(cinfo + 0xE0u, arg(ctx, 2)); // arith_code
    const auto inputByte = [&](uint32_t &out) {
        if (left == 0)
        {
            setReg64(ctx, 4, cinfo64);
            call(rdram, ctx, runtime, g.ld32(src + 0xCu), {}); // fill_input_buffer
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
    const auto errorExit = [&](uint32_t code) {
        g.st32(err() + 0x14u, code);
        setReg64(ctx, 4, cinfo64);
        setReg(ctx, 5, err());
        call(rdram, ctx, runtime, g.ld32(err()), {});
    };
    const auto trace4 = [&](uint32_t code, uint32_t a, uint32_t b, uint32_t c, uint32_t d) { // TRACEMS4(cinfo, 1, ...)
        const uint32_t e = err();
        g.st32(e + 0x18u, a);
        g.st32(e + 0x1Cu, b);
        g.st32(e + 0x20u, c);
        g.st32(e + 0x24u, d);
        g.st32(err() + 0x14u, code);
        setReg64(ctx, 4, cinfo64);
        setReg(ctx, 5, 1u);
        setReg(ctx, 6, e + 0x18u);
        setReg(ctx, 8, code);
        call(rdram, ctx, runtime, g.ld32(err() + 4u), {}); // emit_message
    };

    uint32_t b;
    if (!inputByte(b))
        return ret(ctx, 0u);
    int64_t length = static_cast<int32_t>(b << 8);
    if (!inputByte(b))
        return ret(ctx, 0u);
    length += b;
    if (!inputByte(b))
        return ret(ctx, 0u);
    g.st32(cinfo + 0xD4u, b); // data_precision
    if (!inputByte(b))
        return ret(ctx, 0u);
    g.st32(cinfo + 0x20u, b << 8); // image_height
    if (!inputByte(b))
        return ret(ctx, 0u);
    g.st32(cinfo + 0x20u, g.ld32(cinfo + 0x20u) + b);
    if (!inputByte(b))
        return ret(ctx, 0u);
    g.st32(cinfo + 0x1Cu, b << 8); // image_width
    if (!inputByte(b))
        return ret(ctx, 0u);
    g.st32(cinfo + 0x1Cu, g.ld32(cinfo + 0x1Cu) + b);
    if (!inputByte(b))
        return ret(ctx, 0u);
    g.st32(cinfo + 0x24u, b); // num_components
    length -= 8;

    setReg(ctx, 7, err());
    trace4(0x64u, g.ld32(cinfo + 0x1A0u), g.ld32(cinfo + 0x1Cu), g.ld32(cinfo + 0x20u), g.ld32(cinfo + 0x24u));

    if (g.ld32(g.ld32(cinfo + 0x1B8u) + 0x10u) != 0) // marker->saw_SOF
        errorExit(0x3Au); // JERR_SOF_DUPLICATE
    if (g.ld32(cinfo + 0x20u) == 0 || g.ld32(cinfo + 0x1Cu) == 0 || static_cast<int32_t>(g.ld32(cinfo + 0x24u)) <= 0)
        errorExit(0x20u); // JERR_EMPTY_IMAGE
    if (length != static_cast<int64_t>(static_cast<int32_t>(g.ld32(cinfo + 0x24u) * 3u)))
        errorExit(0xBu); // JERR_BAD_LENGTH

    if (g.ld32(cinfo + 0xD8u) == 0) // comp_info = alloc_small(cinfo, JPOOL_IMAGE, num_components * 0x54)
    {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(g.ld32(cinfo + 0x24u))) * 0x54;
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        setReg64(ctx, 4, cinfo64);
        setReg(ctx, 5, 1u);
        setReg(ctx, 6, static_cast<uint32_t>(p));
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 4u)), {});
        g.st32(cinfo + 0xD8u, static_cast<uint32_t>(reg64(ctx, 2)));
    }

    uint32_t comp = g.ld32(cinfo + 0xD8u);
    for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x24u)); ++ci, comp += 0x54u)
    {
        g.st32(comp + 4u, static_cast<uint32_t>(ci)); // component_index
        if (!inputByte(b))
            return ret(ctx, 0u);
        g.st32(comp, b); // component_id
        if (!inputByte(b))
            return ret(ctx, 0u);
        g.st32(comp + 8u, b >> 4);   // h_samp_factor
        g.st32(comp + 0xCu, b & 0xFu); // v_samp_factor
        if (!inputByte(b))
            return ret(ctx, 0u);
        g.st32(comp + 0x10u, b); // quant_tbl_no
        setReg(ctx, 7, g.ld32(comp));
        trace4(0x65u, g.ld32(comp), g.ld32(comp + 8u), g.ld32(comp + 0xCu), g.ld32(comp + 0x10u));
    }

    g.st32(g.ld32(cinfo + 0x1B8u) + 0x10u, 1u); // saw_SOF
    g.st32(src + 4u, left);
    g.st32(src, next);
    ret(ctx, 1u);
}
