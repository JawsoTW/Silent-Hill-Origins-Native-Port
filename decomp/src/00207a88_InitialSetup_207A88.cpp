// 0x207A88 InitialSetup(cinfo): libjpeg jdinput initial_setup. Checks the image size (at most 65500), the sample
// precision (8) and the component count (at most 10), finds the largest sampling factors (each 1-4), then gives every
// component its scaled size (8), sizes in blocks and samples (rounded up through muldi3 0x1F9390 and
// jdiv_round_up 0x212180), needed flag and no quant table; sets the iMCU row count and whether the input has
// several scans. Errors go to the error manager's error_exit (cinfo +0: +0x14 code, +0x18 / +0x1C values).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x207A88, InitialSetup, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[19], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const auto errorExit = [&]() {
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo}); // a1 and the rest as the game left them
    };
    const auto fail = [&](uint32_t code) { g.st32(g.ld32(cinfo) + 0x14u, code); };

    const uint32_t maxDim = 0xFFDC; // JPEG_MAX_DIMENSION 65500
    setReg(ctx, 6, maxDim);
    if (g.ld32(cinfo + 0x20u) > maxDim || g.ld32(cinfo + 0x1Cu) > maxDim)
    {
        setReg(ctx, 5, g.ld32(cinfo));
        fail(0x29); // JERR_IMAGE_TOO_BIG
        g.st32(g.ld32(cinfo) + 0x18u, maxDim);
        errorExit();
    }
    if (g.ld32(cinfo + 0xD4u) != 8)
    {
        fail(0xF); // JERR_BAD_PRECISION
        setReg(ctx, 5, g.ld32(cinfo));
        g.st32(g.ld32(cinfo) + 0x18u, g.ld32(cinfo + 0xD4u));
        errorExit();
    }
    if (static_cast<int32_t>(g.ld32(cinfo + 0x24u)) >= 11)
    {
        fail(0x1A); // JERR_COMPONENT_COUNT
        setReg(ctx, 5, g.ld32(cinfo));
        g.st32(g.ld32(cinfo) + 0x18u, g.ld32(cinfo + 0x24u));
        g.st32(g.ld32(cinfo) + 0x1Cu, 10);
        setReg(ctx, 6, 10);
        errorExit();
    }

    g.st32(cinfo + 0x138u, 1);
    g.st32(cinfo + 0x134u, 1);
    if (static_cast<int32_t>(g.ld32(cinfo + 0x24u)) > 0)
    {
        uint32_t comp = g.ld32(cinfo + 0xD8u);
        int32_t ci = 0;
        bool more;
        do
        {
            const int32_t v = static_cast<int32_t>(g.ld32(comp + 0xCu));
            if (g.ld32(comp + 8u) - 1u >= 4u || v <= 0 || v >= 5)
            {
                fail(0x12); // JERR_BAD_SAMPLING
                errorExit();
            }
            ++ci;
            const int32_t h = static_cast<int32_t>(g.ld32(comp + 8u));
            const int32_t maxH = static_cast<int32_t>(g.ld32(cinfo + 0x134u));
            const int32_t maxV = static_cast<int32_t>(g.ld32(cinfo + 0x138u));
            g.st32(cinfo + 0x134u, static_cast<uint32_t>(h < maxH ? maxH : h));
            more = ci < static_cast<int32_t>(g.ld32(cinfo + 0x24u));
            const int32_t vs = static_cast<int32_t>(g.ld32(comp + 0xCu));
            comp += 0x54u;
            g.st32(cinfo + 0x138u, static_cast<uint32_t>(vs < maxV ? maxV : vs));
            setReg(ctx, 4, static_cast<uint32_t>(maxH));
            setReg(ctx, 5, more ? 1u : 0u);
            setReg(ctx, 6, static_cast<uint32_t>(maxV));
        } while (more);
    }

    // jdiv_round_up(dim * factor, max * scale): the product through muldi3 (dim zero-extended)
    const auto muldi3 = [&](uint32_t dimOff, uint32_t factor) {
        setReg64(ctx, 4, g.ld32(cinfo + dimOff));
        setReg(ctx, 5, factor);
        call(rdram, ctx, runtime, 0x1F9390u, {});
        return reg64(ctx, 2);
    };
    const auto divRoundUp = [&](uint64_t a, uint32_t b) {
        setReg64(ctx, 4, a);
        setReg(ctx, 5, b);
        call(rdram, ctx, runtime, 0x212180u, {});
        return static_cast<uint32_t>(reg64(ctx, 2));
    };
    g.st32(cinfo + 0x13Cu, 8);
    if (static_cast<int32_t>(g.ld32(cinfo + 0x24u)) > 0)
    {
        uint32_t comp = g.ld32(cinfo + 0xD8u);
        int32_t ci = 0;
        do
        {
            g.st32(comp + 0x24u, 8);
            ++ci;
            uint64_t p = muldi3(0x1Cu, g.ld32(comp + 8u));
            g.st32(comp + 0x1Cu, divRoundUp(p, g.ld32(cinfo + 0x134u) << 3));
            p = muldi3(0x20u, g.ld32(comp + 0xCu));
            g.st32(comp + 0x20u, divRoundUp(p, g.ld32(cinfo + 0x138u) << 3));
            p = muldi3(0x1Cu, g.ld32(comp + 8u));
            g.st32(comp + 0x28u, divRoundUp(p, g.ld32(cinfo + 0x134u)));
            p = muldi3(0x20u, g.ld32(comp + 0xCu));
            g.st32(comp + 0x2Cu, divRoundUp(p, g.ld32(cinfo + 0x138u)));
            g.st32(comp + 0x30u, 1);
            g.st32(comp + 0x4Cu, 0);
            comp += 0x54u;
        } while (ci < static_cast<int32_t>(g.ld32(cinfo + 0x24u)));
    }
    g.st32(cinfo + 0x140u, divRoundUp(g.ld32(cinfo + 0x20u), g.ld32(cinfo + 0x138u) << 3));

    const uint32_t inputctl = g.ld32(cinfo + 0x1B4u);
    if (static_cast<int32_t>(g.ld32(cinfo + 0x148u)) < static_cast<int32_t>(g.ld32(cinfo + 0x24u)) ||
        g.ld32(cinfo + 0xDCu) != 0)
    {
        g.st32(inputctl + 0x10u, 1);
        return ret(ctx, 1u);
    }
    g.st32(inputctl + 0x10u, 0);
    ret(ctx, inputctl);
}
