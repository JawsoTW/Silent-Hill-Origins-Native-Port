// 0x209AD0 NextMarker(cinfo): libjpeg jdmarker next_marker. Skips bytes up to an 0xFF (each one counted in the
// marker reader's discarded_bytes, +0x1B8's +0x18, with the source position saved), then any 0xFF fill bytes; a 0
// after them was a stuffed byte (2 more discarded, start again). The source manager is cinfo +0x18 ({+0 next, +4
// left, +0xC fill_input_buffer}); a fill that suspends returns 0. Discarded bytes give warning 0x74 (extraneous
// data: count, marker) and the count is cleared. The marker goes to +0x1A0 (unread_marker). Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x209AD0, NextMarker, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    const int saves[7][2] = {{20, 0x30}, {22, 0x10}, {16, 0x70}, {17, 0x60}, {19, 0x40}, {21, 0x20}, {18, 0x50}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t src = g.ld32(cinfo + 0x18u);
    uint32_t next = g.ld32(src), left = g.ld32(src + 4u);
    const auto readByte = [&](uint32_t &value) {
        if (left == 0)
        {
            if (call(rdram, ctx, runtime, g.ld32(src + 0xCu), {cinfo}) == 0)
                return false;
            next = g.ld32(src);
            left = g.ld32(src + 4u);
        }
        value = g.ld8(next);
        --left;
        ++next;
        return true;
    };
    const auto sync = [&] {
        g.st32(src, next);
        g.st32(src + 4u, left);
    };
    const auto discard = [&](uint32_t n) {
        const uint32_t m = g.ld32(cinfo + 0x1B8u);
        g.st32(m + 0x18u, g.ld32(m + 0x18u) + n);
    };

    uint32_t c = 0;
    for (;;)
    {
        if (!readByte(c))
            return ret(ctx, 0u);
        while (c != 0xFFu)
        {
            discard(1u);
            sync();
            if (!readByte(c))
                return ret(ctx, 0u);
        }
        do
        {
            if (!readByte(c))
                return ret(ctx, 0u);
        } while (c == 0xFFu);
        if (c != 0)
            break;
        discard(2u);
        sync();
    }

    const uint32_t discarded = g.ld32(g.ld32(cinfo + 0x1B8u) + 0x18u);
    if (discarded != 0)
    {
        g.st32(g.ld32(cinfo) + 0x14u, 0x74u); // JWRN_EXTRANEOUS_DATA
        g.st32(g.ld32(cinfo) + 0x18u, g.ld32(g.ld32(cinfo + 0x1B8u) + 0x18u));
        g.st32(g.ld32(cinfo) + 0x1Cu, c);
        const uint32_t err = g.ld32(cinfo);
        const uint32_t fn = g.ld32(err + 4u);
        setReg(ctx, 3, fn);
        setReg(ctx, 6, err);
        call(rdram, ctx, runtime, fn, {cinfo, 0xFFFFFFFFu}); // emit_message(cinfo, -1)
        g.st32(g.ld32(cinfo + 0x1B8u) + 0x18u, 0u);
    }
    g.st32(cinfo + 0x1A0u, c);
    g.st32(src + 4u, left);
    g.st32(src, next);
    ret(ctx, 1u);
}
