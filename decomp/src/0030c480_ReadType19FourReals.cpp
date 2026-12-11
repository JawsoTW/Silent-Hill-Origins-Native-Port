// 0x30C480 ReadType19FourReals (out, stream): a type 0x19 header word (0x249EF8(stream->file, buf, 4)), then four times a type 5 header and one
// real (0x249EA8(file, to, 4)) into out +0, +8, +0xC and +4 (stream +4 grows by 8 each); 0 when a read fails or a header
// does not match; else stream +4 grows by 4 more and 1 is returned
#include "decomp_d.h"

PS2X_DECOMP(0x30C480, ReadType19FourReals, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t out = arg(ctx, 0), streamAt = arg(ctx, 1);
    const uint64_t stream = reg64(ctx, 5);
    auto readTag = [&](uint32_t into, uint32_t type) {
        jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(streamAt), into, 4});
        if (reg64(ctx, 2) == 0)
            return false;
        const uint32_t tag = g.ld32(into);
        return (tag & 0xFFFF) == type && (tag >> 16) == 0;
    };
    auto readReal = [&](uint32_t tagAt, uint32_t to) {
        if (!readTag(tagAt, 5))
            return false;
        jal(rdram, ctx, runtime, 0x249EA8u, {g.ld32(streamAt), to, 4});
        if (reg64(ctx, 2) == 0)
            return false;
        if (stream != 0)
            g.st32(streamAt + 4, g.ld32(streamAt + 4) + 8);
        return true;
    };
    if (!readTag(frame.at(0), 0x19) || !readReal(frame.at(4), out) || !readReal(frame.at(8), out + 8) ||
        !readReal(frame.at(0xC), out + 0xC) || !readReal(frame.at(0x10), out + 4))
    {
        ret(ctx, 0);
        return;
    }
    if (stream != 0)
        g.st32(streamAt + 4, g.ld32(streamAt + 4) + 4);
    ret(ctx, 1);
}
