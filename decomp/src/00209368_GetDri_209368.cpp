// 0x209368 GetDri(cinfo): libjpeg jdmarker get_dri. Reads the marker length (2 bytes, must be 4: else error 0xB,
// bad length) and the restart interval (2 bytes) from the source manager (+0x18: {+0 next byte, +4 bytes left, +0xC
// fill_input_buffer}), refilling when it runs dry (a failed fill returns 0, suspended), traces it (0x52, level 1),
// stores it at +0x114 and puts the source position back. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x209368, GetDri, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[20], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[18], 16);

    const uint32_t src = g.ld32(cinfo + 0x18u);
    uint32_t left = g.ld32(src + 4u), next = g.ld32(src);
    // one byte, refilling first when none are left; false when the fill suspends
    const auto readByte = [&](uint32_t &value) {
        if (left == 0)
        {
            const uint32_t fn = g.ld32(src + 0xCu);
            if (call(rdram, ctx, runtime, fn, {cinfo}) == 0)
                return false;
            next = g.ld32(src);
            left = g.ld32(src + 4u);
        }
        value = g.ld8(next);
        --left;
        ++next;
        return true;
    };

    uint32_t hi = 0, lo = 0;
    if (!readByte(hi) || !readByte(lo))
        return ret(ctx, 0u);
    if (((hi << 8) + lo) != 4u)
    {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, 0xBu); // JERR_BAD_LENGTH
        setReg(ctx, 5, err);
        const uint32_t fn = g.ld32(err);
        setReg(ctx, 3, fn);
        call(rdram, ctx, runtime, fn, {cinfo});
    }
    if (!readByte(hi) || !readByte(lo))
        return ret(ctx, 0u);
    const uint32_t interval = (hi << 8) + lo;
    g.st32(g.ld32(cinfo) + 0x14u, 0x52u); // JTRC_DRI
    g.st32(g.ld32(cinfo) + 0x18u, interval);
    const uint32_t err = g.ld32(cinfo);
    const uint32_t fn = g.ld32(err + 4u);
    setReg(ctx, 3, err);
    call(rdram, ctx, runtime, fn, {cinfo, 1u}); // emit_message(cinfo, 1)
    g.st32(cinfo + 0x114u, interval);
    g.st32(src + 4u, left);
    g.st32(src, next);
    ret(ctx, 1u);
}
