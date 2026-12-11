// 0x20F4B8 SelectNcolors(cinfo, Ncolors): libjpeg jquant1 select_ncolors. The largest per-component count iroot with
// iroot ^ out_color_components (+0x78) within desired_number_of_colors (+0x60) (powers through __muldi3); fewer
// than 2 is error 0x38 (JERR_QUANT_FEW_COLORS, with the count tried). Every component starts with iroot values,
// then one more value each while the total still fits, in RGB_order (0x6A56A8: G, R, B) for an RGB output space
// (+0x2C == 2), repeated until a pass adds nothing. Returns the total colour count.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20F4B8, SelectNcolors, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), ncolors = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    const int saves[9][2] = {{18, 0x80}, {23, 0x30}, {16, 0xA0}, {17, 0x90}, {19, 0x70},
                             {20, 0x60}, {21, 0x50}, {22, 0x40}, {30, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    g.st32(frame.at(0), ncolors);

    const auto muldi3 = [&](int64_t a, int64_t b) {
        setReg64(ctx, 4, static_cast<uint64_t>(a));
        setReg64(ctx, 5, static_cast<uint64_t>(b));
        call(rdram, ctx, runtime, 0x1F9390u, {});
        return static_cast<int64_t>(reg64(ctx, 2));
    };
    const auto setLoHi = [&](uint32_t lo, uint32_t hi) { ctx->lo = sext(lo); ctx->hi = sext(hi); };

    const int64_t maxColors = static_cast<int32_t>(g.ld32(cinfo + 0x60u));
    st<uint64_t>(rdram, frame.at(8), static_cast<uint64_t>(maxColors));
    const int32_t nc = static_cast<int32_t>(g.ld32(cinfo + 0x78u));

    // iroot ^ nc, counting up until it no longer fits
    int32_t iroot = 1;
    int64_t temp;
    do
    {
        ++iroot;
        temp = iroot;
        for (int32_t i = 1; i < nc; ++i)
            temp = muldi3(temp, iroot);
    } while (temp <= maxColors);
    --iroot;
    if (iroot < 2)
    {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, 0x38u); // JERR_QUANT_FEW_COLORS
        g.st32(g.ld32(cinfo) + 0x18u, static_cast<uint32_t>(temp));
        const uint32_t e = g.ld32(cinfo);
        const uint32_t fn = g.ld32(e);
        setReg(ctx, 2, fn);
        setReg(ctx, 3, e);
        setReg(ctx, 6, static_cast<uint32_t>(temp));
        call(rdram, ctx, runtime, fn, {cinfo, err}); // error_exit
    }

    int32_t total = 1;
    for (int32_t i = 0; i < nc; ++i)
    {
        g.st32(ncolors + static_cast<uint32_t>(i) * 4u, static_cast<uint32_t>(iroot));
        const int64_t p = static_cast<int64_t>(total) * iroot; // mult s4, s4, s2
        setLoHi(static_cast<uint32_t>(p), static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        total = static_cast<int32_t>(p);
    }

    bool changed;
    do
    {
        changed = false;
        if (nc <= 0)
            break;
        for (int32_t i = 0; i < nc; ++i)
        {
            const uint32_t j = g.ld32(cinfo + 0x2Cu) == 2u ? g.ld32(0x6A56A8u + static_cast<uint32_t>(i) * 4u) // RGB_order
                                                           : static_cast<uint32_t>(i);
            const uint32_t slot = j * 4u + ncolors;
            const int32_t n = static_cast<int32_t>(g.ld32(slot));
            int32_t q;
            // PS2RECOMP-QUIRK: div by 0 gives lo = dividend < 0 ? 1 : -1 and hi = dividend, and the break 7 goes to
            // handleBreak and the game keeps going; on the PS2 the break traps first.
            if (n == 0)
            {
                q = total < 0 ? 1 : -1;
                setLoHi(static_cast<uint32_t>(q), static_cast<uint32_t>(total));
                runtime->handleBreak(rdram, ctx); // break 0, 7 (divide by zero)
            }
            else if (n == -1 && total == INT32_MIN)
            {
                q = INT32_MIN;
                setLoHi(static_cast<uint32_t>(q), 0u);
            }
            else
            {
                q = total / n;
                setLoHi(static_cast<uint32_t>(q), static_cast<uint32_t>(total % n));
            }
            temp = muldi3(q, n + 1);
            if (maxColors < temp)
                break;
            g.st32(slot, static_cast<uint32_t>(n + 1));
            total = static_cast<int32_t>(temp);
            changed = true;
        }
    } while (changed);
    ret(ctx, static_cast<uint32_t>(total));
}
