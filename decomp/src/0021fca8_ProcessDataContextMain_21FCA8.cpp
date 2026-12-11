// 0x21FCA8 ProcessDataContextMain(cinfo, output_buf, out_row_ctr, out_rows_avail): libjpeg jdmainct
// process_data_context_main, with set_bottom_pointers inline. Main controller (cinfo +0x1A8): +0x30 buffer_full,
// +0x34 rowgroup_ctr, +0x38 xbuffer[2], +0x40 whichptr, +0x44 context_state, +0x48 rowgroups_avail,
// +0x4C iMCU_row_ctr. Fills the buffer through the coefficient controller (+0x1AC, decompress_data +0xC), then
// hands row groups to the post-processor (+0x1B0, post_process_data +4): postponed row (2), prepare (0), process (1).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21FCA8, ProcessDataContextMain, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), outRowCtr = arg(ctx, 2);
    const uint64_t outputBuf = reg64(ctx, 5), outRowCtr64 = reg64(ctx, 6), outRowsAvail = reg64(ctx, 7);
    const Frame frame(ctx, 0x60);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[20], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t main = g.ld32(cinfo + 0x1A8u);
    const auto xbuffer = [&]() { return g.ld32(main + 0x38u + g.ld32(main + 0x40u) * 4u); };
    const auto postProcess = [&]() {
        const uint32_t fn = g.ld32(g.ld32(cinfo + 0x1B0u) + 4u);
        const uint32_t avail = g.ld32(main + 0x48u), xb = xbuffer();
        setReg64(ctx, 8, outputBuf);
        setReg64(ctx, 9, outRowCtr64);
        setReg64(ctx, 10, outRowsAvail);
        setReg(ctx, 11, fn);
        call(rdram, ctx, runtime, fn, {cinfo, xb, main + 0x34u, avail});
    };
    const auto setLoHi = [&](uint32_t lo, uint32_t hi) { ctx->lo = sext(lo); ctx->hi = sext(hi); };
    // div: PS2RECOMP-QUIRK: by 0 gives lo = dividend < 0 ? 1 : -1 and hi = dividend, and the game's break 7 goes to
    // handleBreak and the game keeps going; on the PS2 the break traps first.
    const auto divide = [&](int32_t a, int32_t b) {
        if (b == 0)
            runtime->handleBreak(rdram, ctx);
        int32_t q, r;
        if (b == 0)
            q = a < 0 ? 1 : -1, r = a;
        else if (b == -1 && a == INT32_MIN)
            q = a, r = 0;
        else
            q = a / b, r = a % b;
        setLoHi(static_cast<uint32_t>(q), static_cast<uint32_t>(r));
        return q;
    };

    if (g.ld32(main + 0x30u) == 0)
    {
        const uint32_t xb = xbuffer();
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x1ACu) + 0xCu), {cinfo, xb}); // decompress_data
        if (reg64(ctx, 2) == 0)
            return retVoid(ctx);
        g.st32(main + 0x30u, 1);
        g.st32(main + 0x4Cu, g.ld32(main + 0x4Cu) + 1u);
    }

    const int32_t state = static_cast<int32_t>(g.ld32(main + 0x44u));
    if (state != 1)
    {
        if (state > 2)
            return ret(ctx, 2u);
        if (state < 0)
            return ret(ctx, 1u);
        if (state == 2) // CTX_POSTPONED_ROW
        {
            postProcess();
            if (g.ld32(main + 0x34u) < g.ld32(main + 0x48u))
                return ret(ctx, 1u);
            g.st32(main + 0x44u, 0);
            if (!(static_cast<uint64_t>(sext(g.ld32(outRowCtr))) < outRowsAvail)) // sltu on the whole a3
                return ret(ctx, 0u);
        }
        // CTX_PREPARE_FOR_IMCU
        g.st32(main + 0x34u, 0);
        g.st32(main + 0x48u, g.ld32(cinfo + 0x13Cu) - 1u);
        if (g.ld32(main + 0x4Cu) == g.ld32(cinfo + 0x140u))
        {
            // set_bottom_pointers: repeat each component's last real row over the rows past the image's bottom
            const uint32_t m = g.ld32(cinfo + 0x1A8u);
            uint32_t comp = g.ld32(cinfo + 0xD8u);
            for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x24u)); ++ci, comp += 0x54u)
            {
                const int64_t prod = static_cast<int64_t>(static_cast<int32_t>(g.ld32(comp + 0xCu))) *
                                     static_cast<int32_t>(g.ld32(comp + 0x24u));
                const uint32_t iMcuHeight = static_cast<uint32_t>(prod);
                setLoHi(iMcuHeight, static_cast<uint32_t>(static_cast<uint64_t>(prod) >> 32));
                const int32_t minScaled = static_cast<int32_t>(g.ld32(cinfo + 0x13Cu));
                const uint32_t height = g.ld32(comp + 0x2Cu);
                const int32_t rgroup = divide(static_cast<int32_t>(iMcuHeight), minScaled);
                // divu: PS2RECOMP-QUIRK: by 0 (no break check here) gives lo = all ones and hi = the dividend
                const uint32_t left = iMcuHeight != 0 ? height % iMcuHeight : height;
                setLoHi(iMcuHeight != 0 ? height / iMcuHeight : 0xFFFFFFFFu, left);
                const uint32_t rowsLeft = left != 0 ? left : iMcuHeight;
                if (ci == 0)
                    g.st32(m + 0x48u, static_cast<uint32_t>(divide(static_cast<int32_t>(rowsLeft - 1u), rgroup)) + 1u);
                const uint32_t xbuf = g.ld32(g.ld32(m + 0x38u + g.ld32(m + 0x40u) * 4u) + static_cast<uint32_t>(ci) * 4u);
                int32_t n = static_cast<int32_t>(static_cast<uint32_t>(rgroup) << 1);
                if (n > 0)
                {
                    const uint32_t row = xbuf + rowsLeft * 4u;
                    for (uint32_t dst = row; n != 0; --n, dst += 4u)
                        g.st32(dst, g.ld32(row - 4u));
                }
            }
        }
        g.st32(main + 0x44u, 1);
    }

    // CTX_PROCESS_IMCU
    postProcess();
    if (g.ld32(main + 0x34u) < g.ld32(main + 0x48u))
        return ret(ctx, 1u);
    if (g.ld32(main + 0x4Cu) == 1)
        call(rdram, ctx, runtime, 0x21FB78u, {cinfo}); // set_wraparound_pointers
    g.st32(main + 0x30u, 0);
    g.st32(main + 0x40u, g.ld32(main + 0x40u) ^ 1u);
    const uint32_t ctr = g.ld32(cinfo + 0x13Cu) + 1u;
    g.st32(main + 0x34u, ctr);
    g.st32(main + 0x44u, 2);
    g.st32(main + 0x48u, g.ld32(cinfo + 0x13Cu) + 2u);
    ret(ctx, ctr);
}
