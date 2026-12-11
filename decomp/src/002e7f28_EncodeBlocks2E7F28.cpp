// 0x2E7F28 EncodeBlocks2E7F28 (src, bytes, dst, stride, start, room): encodes 16-bit samples into 16-byte blocks of 28 samples each (an
// ADPCM-style encoder; 0x2E74C0(samples, out, &a, &b, &c, &d) does one block, its four state words living on the stack,
// the first two words and two floats starting at 0). Samples are taken from src at (start + pos) with the (signed byte)
// stride between them, bytes / 2 in all, a short last block padded with zeros. Each block gets byte 1 = 2 and is copied
// to dst; it goes on while another 16 bytes fit in room. Returns the bytes written (0 when room is below 16)
#include "decomp_d.h"

PS2X_DECOMP(0x2E7F28, EncodeBlocks2E7F28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = arg(ctx, 0), count = arg(ctx, 1) >> 1, room = arg(ctx, 5);
    uint32_t dst = arg(ctx, 2);
    const int32_t stride = static_cast<int8_t>(arg(ctx, 3)), start = static_cast<int8_t>(arg(ctx, 4));
    const Frame frame(ctx, 0x120);
    ctx->f[0] = 0.0f; // mtc1 zero (the start value of the two float state words)
    const uint32_t out = frame.at(0), samples = frame.at(0x10);
    const uint32_t st0 = frame.at(0x50), st1 = frame.at(0x54), st2 = frame.at(0x58), st3 = frame.at(0x5C);
    g.st32(frame.at(0x64), static_cast<uint32_t>(start));
    g.st32(frame.at(0x60), src);
    g.st32(frame.at(0x68), count);
    g.st32(st3, 0);
    g.st32(st0, 0);
    g.st32(st1, 0);
    g.st32(st2, 0);
    uint32_t written = 0;
    if (static_cast<int32_t>(room) < 0x10)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(frame.at(0x70), st0);
    g.st32(frame.at(0x74), st1);
    g.st32(frame.at(0x78), st2);
    g.st32(frame.at(0x6C), static_cast<uint32_t>(stride * 28));
    int32_t pos = 0;
    do
    {
        int32_t take = static_cast<int32_t>(count) - pos;
        if (take >= 29)
            take = 28;
        int32_t i = 0;
        if (take > 0)
        {
            uint32_t from = (static_cast<uint32_t>(pos + start) << 1) + src;
            for (; i < take; ++i, from += static_cast<uint32_t>(stride) << 1)
                g.st16(samples + 2 * i, g.ld16(from));
        }
        for (; i < 28; ++i)
            g.st16(samples + 2 * i, 0);
        jal(rdram, ctx, runtime, 0x2E74C0u, {samples, out, st0, st1, st2, st3});
        g.st8(out + 1, 2);
        pos += stride * 28;
        written += 16;
        for (uint32_t k = 0; k < 16; ++k)
            g.st8(dst + k, g.ld8(out + k));
        dst += 16;
    } while (static_cast<int32_t>(written + 16) <= static_cast<int32_t>(room));
    ret(ctx, written);
}
