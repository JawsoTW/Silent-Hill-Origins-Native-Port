// 0x299248 OstreamPutCString(ostream, text) (libio, ostream << const char*): nothing when the state (ios +0x1A) is
// set. Else flushes the tie (0x299680), takes "(null)" (0x6AD830) for no text, and writes it (the streambuf's
// xsputn, vtable (+0x50) +0x34) padded with the fill character (ios +0x18) to the width (ios +8, then cleared):
// the padding (0x29E550(sb, fill, n)) before the text, or after it when the left flag (2) is set. A short write adds
// badbit (4) and (except for a short padding after the text) ends there; else the stream is flushed (0x299960) when
// unitbuf / stdio flags (0x6000) are set. Returns the ostream.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x299248, OstreamPutCString, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x80); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    uint32_t text = arg(ctx, 1);
    auto addBad = [&] {
        const uint32_t ios = g.ld32(stream);
        g.st8(ios + 0x1Au, g.ld8(ios + 0x1Au) | 4u);
    };
    uint32_t ios = g.ld32(stream);
    if (g.ld8(ios + 0x1Au) != 0)
        return ret(ctx, stream);
    if (g.ld32(ios + 4u) != 0)
        call(rdram, ctx, runtime, 0x299680u, {g.ld32(ios + 4u)});
    if (text == 0)
        text = 0x6AD830u;
    const uint32_t length = call(rdram, ctx, runtime, 0x312AE0u, {text});
    ios = g.ld32(stream);
    const int32_t width = static_cast<int32_t>(g.ld32(ios + 8u));
    const uint64_t flags = g.ld64(ios + 0x10u);
    const uint32_t fill = static_cast<uint32_t>(static_cast<int8_t>(g.ld8(ios + 0x18u)));
    const uint32_t sb = g.ld32(ios);
    const int32_t pad = static_cast<int32_t>(length) < width ? width - static_cast<int32_t>(length) : 0;
    g.st32(ios + 8u, 0);
    if ((flags & 2u) == 0 && pad > 0)
    {
        if (call(rdram, ctx, runtime, 0x29E550u, {sb, fill, static_cast<uint32_t>(pad)}) != static_cast<uint32_t>(pad))
        {
            addBad();
            return ret(ctx, stream);
        }
    }
    const uint32_t xsputn = g.ld32(g.ld32(sb + 0x50u) + 0x34u);
    if (call(rdram, ctx, runtime, xsputn, {sb, text, length}) != length)
    {
        addBad();
        return ret(ctx, stream);
    }
    ios = g.ld32(stream);
    if ((g.ld64(ios + 0x10u) & 2u) != 0 && pad > 0)
    {
        if (call(rdram, ctx, runtime, 0x29E550u, {sb, fill, static_cast<uint32_t>(pad)}) != static_cast<uint32_t>(pad))
            addBad();
    }
    if ((g.ld64(g.ld32(stream) + 0x10u) & 0x6000u) != 0)
        call(rdram, ctx, runtime, 0x299960u, {stream});
    return ret(ctx, stream);
}
