// 0x2097F8 GetInterestingAppn(cinfo): libjpeg jdmarker get_interesting_appn, with examine_app14 inline. Reads the
// marker length and up to 14 bytes of an APP0 / APP14 marker through the source manager (cinfo +0x18: +0 next byte,
// +4 bytes left, +0xC fill_input_buffer, +0x10 skip_input_data); APP0 goes to examine_app0 (0x2094E0), APP14 is
// checked for "Adobe" (version, flags, transform traced as 0x4C; saw_Adobe_marker +0x124, Adobe_transform +0x128)
// or traced as 0x4E; other markers are an error (0x44). The rest of the marker is skipped. Returns 0 when the
// source runs dry, else 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2097F8, GetInterestingAppn, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64);
    const Frame frame(ctx, 0x90);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[22], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t src = g.ld32(cinfo + 0x18u);
    uint32_t next = g.ld32(src + 0u), left = g.ld32(src + 4u);
    // fill_input_buffer when the buffer is empty; false when the source has nothing more
    const auto ensure = [&]() {
        if (left != 0)
            return true;
        setReg64(ctx, 4, cinfo64);
        call(rdram, ctx, runtime, g.ld32(src + 0xCu), {});
        if (reg64(ctx, 2) == 0)
            return false;
        next = g.ld32(src + 0u);
        left = g.ld32(src + 4u);
        return true;
    };
    const auto readByte = [&]() {
        const uint32_t b = g.ld8(next);
        --left;
        ++next;
        return b;
    };
    const auto emitMessage = [&](uint32_t code) {
        g.st32(g.ld32(cinfo) + 0x14u, code);
        setReg64(ctx, 4, cinfo64);
        setReg(ctx, 5, 1);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo) + 4u), {}); // emit_message(cinfo, 1)
    };

    if (!ensure())
        return ret(ctx, 0u);
    int64_t length = static_cast<int64_t>(readByte() << 8);
    if (!ensure())
        return ret(ctx, 0u);
    length = length + readByte() - 2;

    uint64_t toRead = 14; // APPN_DATA_LEN
    if (length < 14)
        toRead = length < 1 ? 0 : sext(static_cast<uint32_t>(length));
    const uint32_t b = frame.at(0);
    for (uint64_t i = 0; i < toRead; ++i)
    {
        if (!ensure())
            return ret(ctx, 0u);
        g.st8(b + static_cast<uint32_t>(i), static_cast<uint8_t>(readByte()));
    }
    length -= static_cast<int64_t>(static_cast<uint32_t>(toRead));

    const uint32_t marker = g.ld32(cinfo + 0x1A0u);
    if (marker == 0xE0) // M_APP0
    {
        setReg64(ctx, 4, cinfo64);
        setReg(ctx, 5, b);
        setReg64(ctx, 6, toRead);
        setReg64(ctx, 7, static_cast<uint64_t>(length));
        call(rdram, ctx, runtime, 0x2094E0u, {}); // examine_app0
    }
    else if (marker == 0xEE) // M_APP14: examine_app14
    {
        if (toRead >= 12 && g.ld8(b) == 'A' && g.ld8(b + 1u) == 'd' && g.ld8(b + 2u) == 'o' && g.ld8(b + 3u) == 'b' &&
            g.ld8(b + 4u) == 'e')
        {
            const uint32_t version = (g.ld8(b + 5u) << 8) + g.ld8(b + 6u);
            const uint32_t flags0 = (g.ld8(b + 7u) << 8) + g.ld8(b + 8u);
            const uint32_t flags1 = (g.ld8(b + 9u) << 8) + g.ld8(b + 10u);
            const uint32_t transform = g.ld8(b + 11u);
            const uint32_t err = g.ld32(cinfo);
            g.st32(err + 0x18u, version);
            g.st32(err + 0x1Cu, flags0);
            g.st32(err + 0x20u, flags1);
            g.st32(err + 0x24u, transform);
            setReg(ctx, 6, 0x4C);
            setReg(ctx, 7, flags1);
            emitMessage(0x4C); // JTRC_ADOBE
            g.st32(cinfo + 0x124u, 1);
            g.st8(cinfo + 0x128u, static_cast<uint8_t>(transform));
        }
        else
        {
            const uint32_t total = static_cast<uint32_t>(toRead) + static_cast<uint32_t>(length);
            g.st32(g.ld32(cinfo) + 0x14u, 0x4E);
            g.st32(g.ld32(cinfo) + 0x18u, total);
            setReg64(ctx, 4, cinfo64);
            setReg(ctx, 5, 1);
            setReg(ctx, 6, total);
            call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo) + 4u), {}); // JTRC_APP14
        }
    }
    else
    {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, 0x44); // JERR_UNKNOWN_MARKER
        g.st32(g.ld32(cinfo) + 0x18u, g.ld32(cinfo + 0x1A0u));
        setReg(ctx, 5, g.ld32(cinfo));
        setReg64(ctx, 4, cinfo64);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {}); // error_exit
    }
    g.st32(src + 4u, left);
    g.st32(src + 0u, next);
    if (length > 0)
    {
        setReg64(ctx, 4, cinfo64);
        setReg64(ctx, 5, static_cast<uint64_t>(length));
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x18u) + 0x10u), {}); // skip_input_data
    }
    ret(ctx, 1u);
}
