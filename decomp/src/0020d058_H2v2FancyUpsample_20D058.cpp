// 0x20D058 H2v2FancyUpsample(cinfo, comp, in, out*): libjpeg jdsample h2v2_fancy_upsample. Each input row makes two
// output rows, mixing it 3:1 with the row above, then the row below (column sums), and each sum 3:1 with its
// neighbours across (+8 / +7 rounding, >> 4); the first and last columns use the sum alone. Rows until
// max_v_samp_factor (+0x138); the width is comp +0x28 (counted down from width - 2 until 0). A leaf that saves its
// s-registers on the stack. Returns 0, or max_v_samp_factor when it is not positive.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20D058, H2v2FancyUpsample, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), comp = arg(ctx, 1), in = arg(ctx, 2);
    const uint32_t out = g.ld32(arg(ctx, 3));
    const Frame frame(ctx, 0x40);
    for (int s = 0; s <= 3; ++s)
        std::memcpy(mem(rdram, frame.at(0x30u - 0x10u * static_cast<uint32_t>(s))), &ctx->r[16 + s], 16);

    const int32_t maxV = static_cast<int32_t>(g.ld32(cinfo + 0x138u));
    if (maxV <= 0)
        return ret(ctx, static_cast<uint32_t>(maxV));
    uint32_t outRow = 0;
    for (uint32_t inRow = 0; static_cast<int32_t>(outRow) < static_cast<int32_t>(g.ld32(cinfo + 0x138u)); ++inRow)
    {
        const uint32_t rowSlot = in + inRow * 4u;
        uint32_t outSlot = out + outRow * 4u;
        for (int v = 0; v < 2; ++v, outSlot += 4u)
        {
            uint32_t p0 = g.ld32(rowSlot);
            uint32_t p1 = g.ld32(v == 0 ? rowSlot - 4u : rowSlot + 4u);
            uint32_t dst = g.ld32(outSlot);
            ++outRow;
            int32_t thisSum = static_cast<int32_t>(g.ld8(p0) * 3u + g.ld8(p1));
            int32_t nextSum = static_cast<int32_t>(g.ld8(p0 + 1u) * 3u + g.ld8(p1 + 1u));
            g.st8(dst, static_cast<uint8_t>((thisSum * 4 + 8) >> 4));
            g.st8(dst + 1u, static_cast<uint8_t>((thisSum * 3 + nextSum + 7) >> 4));
            int32_t lastSum = thisSum;
            thisSum = nextSum;
            p0 += 2u;
            p1 += 2u;
            dst += 2u;
            for (uint32_t n = g.ld32(comp + 0x28u) - 2u; n != 0; --n)
            {
                nextSum = static_cast<int32_t>(g.ld8(p0) * 3u + g.ld8(p1));
                g.st8(dst, static_cast<uint8_t>((thisSum * 3 + lastSum + 8) >> 4));
                g.st8(dst + 1u, static_cast<uint8_t>((thisSum * 3 + nextSum + 7) >> 4));
                lastSum = thisSum;
                thisSum = nextSum;
                ++p0;
                ++p1;
                dst += 2u;
            }
            g.st8(dst + 1u, static_cast<uint8_t>((thisSum * 4 + 7) >> 4));
            g.st8(dst, static_cast<uint8_t>((thisSum * 3 + lastSum + 8) >> 4));
        }
    }
    ret(ctx, 0u);
}
