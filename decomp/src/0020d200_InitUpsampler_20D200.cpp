// 0x20D200 InitUpsampler(cinfo): libjpeg jdsample jinit_upsampler. The 0xA0-byte upsampler comes from alloc_small
// (cinfo +4: +0) into cinfo +0x1C4 with start_pass_upsample / sep_upsample (0x20D4D0 / 0x20D4E8). CCIR601 sampling
// is an error (0x19). Each component gets its row group height (+0x64) and method (+0x34): noop, fullsize, h2v1 or
// h2v2 (fancy when wanted, the scaled size is over 1 and the component is over 2 samples wide; h2v2 fancy needs
// context rows, +8), or int_upsample with its expansions (+0x8C / +0x96 bytes); other ratios are an error (0x26).
// Those that need one get a colour buffer (+0xC) from alloc_sarray (+8) of the output width rounded up.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20D200, InitUpsampler, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[22], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[23], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[30], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const auto setLoHi = [&](uint32_t lo, uint32_t hi) { ctx->lo = sext(lo); ctx->hi = sext(hi); };
    // div: PS2RECOMP-QUIRK: by 0 gives lo = dividend < 0 ? 1 : -1 and hi = dividend, and the game's break 7 goes to
    // handleBreak and the game keeps going; on the PS2 the break traps first.
    const auto divide = [&](int32_t a, int32_t b, int32_t &rem) {
        int32_t q;
        if (b == 0)
            q = a < 0 ? 1 : -1, rem = a;
        else if (b == -1 && a == INT32_MIN)
            q = a, rem = 0;
        else
            q = a / b, rem = a % b;
        setLoHi(static_cast<uint32_t>(q), static_cast<uint32_t>(rem));
        return q;
    };
    const auto multiply = [&](int32_t a, int32_t b) {
        const int64_t p = static_cast<int64_t>(a) * b;
        setLoHi(static_cast<uint32_t>(p), static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<int32_t>(p);
    };
    const auto errorExit = [&](uint32_t code) {
        const uint32_t err = g.ld32(cinfo);
        setReg(ctx, 5, err);
        g.st32(err + 0x14u, code);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo});
    };

    setReg(ctx, 5, 1);
    setReg(ctx, 6, 0xA0);
    call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 4u)), {}); // alloc_small(cinfo, JPOOL_IMAGE, 0xA0)
    const uint32_t up = static_cast<uint32_t>(reg64(ctx, 2));
    g.st32(cinfo + 0x1C4u, up);
    g.st32(up + 0u, 0x20D4D0u); // start_pass_upsample
    g.st32(up + 4u, 0x20D4E8u); // sep_upsample
    g.st32(up + 8u, 0);         // need_context_rows
    if (g.ld32(cinfo + 0x12Cu) != 0)
        errorExit(0x19); // JERR_CCIR601_NOTIMPL

    bool doFancy = false;
    if (g.ld32(cinfo + 0x4Cu) != 0)
        doFancy = !(static_cast<int32_t>(g.ld32(cinfo + 0x13Cu)) < 2);

    if (static_cast<int32_t>(g.ld32(cinfo + 0x24u)) <= 0)
        return ret(ctx, g.ld32(cinfo + 0x24u)); // v0: the component count
    uint32_t comp = g.ld32(cinfo + 0xD8u);
    int32_t ci = 0;
    do
    {
        const int32_t minScaled = static_cast<int32_t>(g.ld32(cinfo + 0x13Cu));
        const int32_t scaled = static_cast<int32_t>(g.ld32(comp + 0x24u));
        bool needBuffer = true;
        if (minScaled == 0)
            runtime->handleBreak(rdram, ctx); // break 0, 7
        const int32_t hProd = multiply(static_cast<int32_t>(g.ld32(comp + 8u)), scaled);
        const int32_t maxH = static_cast<int32_t>(g.ld32(cinfo + 0x134u));
        const int32_t vProd = multiply(static_cast<int32_t>(g.ld32(comp + 0xCu)), scaled);
        const int32_t maxV = static_cast<int32_t>(g.ld32(cinfo + 0x138u));
        int32_t rem;
        const int32_t hIn = divide(hProd, minScaled, rem);
        const int32_t vIn = divide(vProd, minScaled, rem);
        const uint32_t slot = up + static_cast<uint32_t>(ci) * 4u;
        g.st32(slot + 0x64u, static_cast<uint32_t>(vIn)); // rowgroup_height
        setReg(ctx, 4, static_cast<uint32_t>(vIn));
        setReg(ctx, 5, static_cast<uint32_t>(maxV));
        setReg(ctx, 6, slot);
        setReg(ctx, 7, static_cast<uint32_t>(hIn));
        setReg(ctx, 8, static_cast<uint32_t>(maxH));
        setReg(ctx, 9, static_cast<uint32_t>(hIn));
        const uint32_t method = slot + 0x34u;
        const bool wide = doFancy && g.ld32(comp + 0x28u) >= 3u;

        if (g.ld32(comp + 0x30u) == 0)
        {
            g.st32(method, 0x20D680u); // noop_upsample
            needBuffer = false;
        }
        else if (hIn == maxH && vIn == maxV)
        {
            g.st32(method, 0x20D678u); // fullsize_upsample
            needBuffer = false;
        }
        else if (static_cast<int32_t>(static_cast<uint32_t>(hIn) << 1) == maxH && vIn == maxV)
            g.st32(method, wide ? 0x20D908u : 0x20D7B0u); // h2v1_fancy_upsample / h2v1_upsample
        else if (static_cast<int32_t>(static_cast<uint32_t>(hIn) << 1) == maxH && static_cast<int32_t>(static_cast<uint32_t>(vIn) << 1) == maxV)
        {
            if (wide)
            {
                g.st32(method, 0x20D058u); // h2v2_fancy_upsample
                g.st32(up + 8u, 1);
            }
            else
                g.st32(method, 0x20D830u); // h2v2_upsample
        }
        else
        {
            const int32_t hExpand = divide(maxH, hIn, rem);
            if (hIn == 0)
                runtime->handleBreak(rdram, ctx); // break 0, 7
            setReg(ctx, 6, static_cast<uint32_t>(hExpand));
            bool fractional = rem != 0;
            if (!fractional)
            {
                const int32_t vExpand = divide(maxV, vIn, rem);
                if (vIn == 0)
                    runtime->handleBreak(rdram, ctx); // break 0, 7
                setReg(ctx, 5, static_cast<uint32_t>(vExpand));
                fractional = rem != 0;
                if (!fractional)
                {
                    g.st32(method, 0x20D688u); // int_upsample
                    if (hIn == 0)
                        runtime->handleBreak(rdram, ctx); // break 0, 7 (checked again)
                    g.st8(up + 0x8Cu + static_cast<uint32_t>(ci), static_cast<uint8_t>(hExpand));
                    g.st8(up + 0x96u + static_cast<uint32_t>(ci), static_cast<uint8_t>(vExpand));
                }
            }
            if (fractional)
                errorExit(0x26); // JERR_FRACT_SAMPLE_NOTIMPL
        }

        if (needBuffer)
        {
            setReg64(ctx, 4, g.ld32(cinfo + 0x70u)); // output_width, zero-extended
            setReg(ctx, 5, g.ld32(cinfo + 0x134u));
            call(rdram, ctx, runtime, 0x2121A0u, {}); // jround_up
            const uint32_t width = static_cast<uint32_t>(reg64(ctx, 2));
            const uint32_t allocSarray = g.ld32(g.ld32(cinfo + 4u) + 8u);
            setReg(ctx, 8, allocSarray);
            call(rdram, ctx, runtime, allocSarray, {cinfo, 1u, width, g.ld32(cinfo + 0x138u)});
            g.st32(slot + 0xCu, static_cast<uint32_t>(reg64(ctx, 2))); // color_buf
        }
        ++ci;
        comp += 0x54u;
    } while (ci < static_cast<int32_t>(g.ld32(cinfo + 0x24u)));
    ret(ctx, 0u); // v0: the loop's last compare
}
