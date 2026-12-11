// 0x20A640 CalcOutputDimensions(cinfo): libjpeg jdmaster jpeg_calc_output_dimensions (IDCT scaling on). Checks
// the state (JERR_BAD_STATE unless DSTATE_READY), picks the output size and min_DCT_scaled_size from the scale
// ratio (1/8, 1/4, 1/2 or 1), widens each component's DCT_scaled_size while its sampling allows, works out the
// downsampled sizes (__muldi3, jdiv_round_up 0x212180), the output colour components (RGB has 4 here, the game's
// jump table at 0x6A3F80) and rec_outbuf_height, with use_merged_upsample inline. The mult instructions leave
// their products in lo/hi as the game does.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20A640, CalcOutputDimensions, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64);
    const Frame frame(ctx, 0x40);
    const int saves[3][2] = {{16, 0x30}, {17, 0x20}, {18, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    // mult rd, rs, rt: rd and lo get the low word, hi the high word
    const auto mult = [&](uint32_t a, uint32_t b) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<int32_t>(p);
    };
    const auto roundUp = [&](uint64_t a, uint32_t b) { // jdiv_round_up(a, b)
        setReg64(ctx, 4, a);
        setReg(ctx, 5, b);
        call(rdram, ctx, runtime, 0x212180u, {});
        return static_cast<uint32_t>(reg64(ctx, 2));
    };

    if (g.ld32(cinfo + 0x14u) != 0xCAu) // global_state != DSTATE_READY
    {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, 0x14u); // JERR_BAD_STATE
        g.st32(g.ld32(cinfo) + 0x18u, g.ld32(cinfo + 0x14u));
        setReg(ctx, 5, g.ld32(cinfo));
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {}); // error_exit
    }

    const uint32_t num = g.ld32(cinfo + 0x30u), denom = g.ld32(cinfo + 0x34u);
    uint32_t minScaled;
    if (denom >= num * 8u || denom >= num * 4u || denom >= num * 2u)
    {
        const uint32_t div = denom >= num * 8u ? 8u : denom >= num * 4u ? 4u : 2u;
        g.st32(cinfo + 0x70u, roundUp(g.ld32(cinfo + 0x1Cu), div)); // output_width
        g.st32(cinfo + 0x74u, roundUp(g.ld32(cinfo + 0x20u), div)); // output_height
        minScaled = 8u / div;
    }
    else
    {
        g.st32(cinfo + 0x70u, g.ld32(cinfo + 0x1Cu));
        g.st32(cinfo + 0x74u, g.ld32(cinfo + 0x20u));
        minScaled = 8u;
    }
    g.st32(cinfo + 0x13Cu, minScaled); // min_DCT_scaled_size

    uint32_t comp = g.ld32(cinfo + 0xD8u);
    for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x24u)); ++ci, comp += 0x54u)
    {
        int32_t ssize = static_cast<int32_t>(g.ld32(cinfo + 0x13Cu));
        if (ssize < 8)
        {
            const uint32_t h = g.ld32(comp + 8u);
            int32_t twiceH = mult(h, static_cast<uint32_t>(ssize)) << 1;
            const int32_t hLimit = mult(g.ld32(cinfo + 0x134u), static_cast<uint32_t>(ssize)); // max_h * min_DCT
            if (!(hLimit < twiceH))
            {
                const uint32_t v = g.ld32(comp + 0xCu);
                int32_t twiceV = mult(v, static_cast<uint32_t>(ssize)) << 1;
                const int32_t vLimit = mult(g.ld32(cinfo + 0x138u), static_cast<uint32_t>(ssize));
                while (!(vLimit < twiceV))
                {
                    ssize <<= 1;
                    twiceH = mult(h, static_cast<uint32_t>(ssize)) << 1;
                    if (ssize >= 8)
                        break;
                    twiceV = mult(v, static_cast<uint32_t>(ssize)) << 1;
                    if (hLimit < twiceH)
                        break;
                }
            }
        }
        g.st32(comp + 0x24u, static_cast<uint32_t>(ssize)); // DCT_scaled_size
    }

    comp = g.ld32(cinfo + 0xD8u);
    for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x24u)); ++ci, comp += 0x54u)
    {
        for (uint32_t axis = 0; axis < 2; ++axis)
        {
            const uint32_t samp = mult(g.ld32(comp + 8u + axis * 4u), g.ld32(comp + 0x24u));
            setReg64(ctx, 4, g.ld32(cinfo + 0x1Cu + axis * 4u)); // lwu
            setReg(ctx, 5, samp);
            call(rdram, ctx, runtime, 0x1F9390u, {}); // __muldi3(image size, samp * DCT_scaled_size)
            const uint64_t scaled = reg64(ctx, 2);
            g.st32(comp + 0x28u + axis * 4u, roundUp(scaled, g.ld32(cinfo + 0x134u + axis * 4u) << 3)); // downsampled
        }
    }

    const uint32_t outSpace = g.ld32(cinfo + 0x2Cu);
    static const uint32_t components[5] = {1u, 4u, 3u, 4u, 4u}; // grayscale, RGB (4 bytes), YCbCr, CMYK, YCCK
    g.st32(cinfo + 0x78u, outSpace - 1u < 5u ? components[outSpace - 1u] : g.ld32(cinfo + 0x24u));
    g.st32(cinfo + 0x7Cu, g.ld32(cinfo + 0x54u) != 0 ? 1u : g.ld32(cinfo + 0x78u)); // output_components

    // use_merged_upsample
    const uint32_t c0 = g.ld32(cinfo + 0xD8u);
    const bool merged = g.ld32(cinfo + 0x4Cu) == 0 && g.ld32(cinfo + 0x12Cu) == 0 && g.ld32(cinfo + 0x28u) == 3u &&
                        g.ld32(cinfo + 0x24u) == 3u && outSpace == 2u && g.ld32(cinfo + 0x78u) == 4u &&
                        g.ld32(c0 + 0x8u) == 2u && g.ld32(c0 + 0x5Cu) == 1u && g.ld32(c0 + 0xB0u) == 1u &&
                        static_cast<int32_t>(g.ld32(c0 + 0xCu)) < 3 && g.ld32(c0 + 0x60u) == 1u &&
                        g.ld32(c0 + 0xB4u) == 1u && g.ld32(c0 + 0x24u) == g.ld32(cinfo + 0x13Cu) &&
                        g.ld32(c0 + 0x78u) == g.ld32(c0 + 0x24u) && g.ld32(c0 + 0xCCu) == g.ld32(c0 + 0x78u);
    const uint32_t outbufHeight = merged ? g.ld32(cinfo + 0x138u) : 1u;
    g.st32(cinfo + 0x80u, outbufHeight); // rec_outbuf_height
    ret(ctx, outbufHeight);
}
