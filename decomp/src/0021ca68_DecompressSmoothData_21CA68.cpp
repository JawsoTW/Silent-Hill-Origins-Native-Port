// 0x21CA68 DecompressSmoothData(cinfo, output_buf): libjpeg jdcoefct.c decompress_smooth_data. First makes the
// input side run ahead (consume_input) until it is past the row being output; then for every needed component
// fetches its blocks from the virtual array (access_virt_barray, the previous and next iMCU rows too) and, block by
// block, copies the block (jcopy_block_row 0x212248), estimates missing low AC coefficients from the nine
// neighbouring DC values (K.8 of the JPEG spec, with muldi3 0x1F9390 / __divdi3 0x328AE0 on 64-bit values, clamped
// to the coefficient's known bits) and runs the inverse DCT. Returns 3 (row completed) or 4 (scan completed), or 0
// when the input suspends. The DC values live in the frame and a0-t3 are mirrored as the game leaves them, since
// the calls see them.
#include "ps2x_decomp.h"
#include "decomp_d.h"

PS2X_DECOMP(0x21CA68, DecompressSmoothData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x1E0);
    const int saves[9][2] = {{18, 0x1B0}, {16, 0x1D0}, {17, 0x1C0}, {19, 0x1A0}, {20, 0x190},
                             {21, 0x180}, {22, 0x170}, {23, 0x160}, {30, 0x150}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x140), reg64(ctx, 31));
    const uint32_t ws = frame.at(0); // the workspace block
    const auto F = [&](uint32_t off) { return frame.at(off); };
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), 16);
        ret(ctx, v0);
    };

    uint64_t r[8]; // a0-t3 as the game leaves them
    const auto reload = [&]() { for (int k = 0; k < 8; ++k) r[k] = reg64(ctx, 4 + k); };
    const auto sync = [&]() { for (int k = 0; k < 8; ++k) setReg64(ctx, 4 + k, r[k]); };
    uint64_t &a0 = r[0], &a1 = r[1], &a2 = r[2], &a3 = r[3], &t0 = r[4];
    const auto u = [](uint64_t v) { return static_cast<uint32_t>(v); };
    const auto callAt = [&](uint32_t fn) {
        sync();
        call(rdram, ctx, runtime, fn, {});
        reload();
        return reg64(ctx, 2);
    };
    const auto mult = [&](uint32_t x, uint32_t y) { // mult: lo / hi = the signed 64-bit product
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return p;
    };
    reload();

    g.st32(F(0x80), arg(ctx, 1));
    a1 = sext(g.ld32(cinfo + 0x90u)); // input_scan_number
    const uint32_t coef = g.ld32(cinfo + 0x1ACu);
    a0 = sext(g.ld32(cinfo + 0x98u)); // output_scan_number
    g.st32(F(0x84), coef);
    g.st32(F(0x88), g.ld32(cinfo + 0x140u) - 1u); // last_iMCU_row
    // make the input run ahead of the output
    if (!(static_cast<int32_t>(u(a0)) < static_cast<int32_t>(u(a1))))
        for (;;)
        {
            const uint32_t inputctl = g.ld32(cinfo + 0x1B4u);
            a2 = sext(inputctl);
            if (g.ld32(inputctl + 0x14u) != 0) // eoi_reached
                break;
            if (u(a1) == u(a0))
            {
                const uint32_t delta = g.ld32(cinfo + 0x190u) == 0 ? 1u : 0u; // Ss == 0: a DC scan
                a0 = sext(g.ld32(cinfo + 0x94u));
                if (g.ld32(cinfo + 0x9Cu) + delta < u(a0))
                    break;
            }
            a0 = sext(cinfo);
            if (callAt(g.ld32(u(a2))) == 0) // consume_input
                return finish(0u);
            a1 = sext(g.ld32(cinfo + 0x90u));
            a0 = sext(g.ld32(cinfo + 0x98u));
            if (static_cast<int32_t>(u(a0)) < static_cast<int32_t>(u(a1)))
                break;
        }

    for (uint32_t ci = 0; static_cast<int32_t>(ci) < static_cast<int32_t>(g.ld32(cinfo + 0x24u)); ++ci)
    {
        const uint32_t comp = ci == 0 ? g.ld32(cinfo + 0xD8u) : g.ld32(F(0x130));
        g.st32(F(0x128), ci + 1u);
        a0 = sext(comp + 0x54u);
        g.st32(F(0x130), comp + 0x54u);
        if (g.ld32(comp + 0x30u) == 0) // component_needed
            continue;
        const uint32_t outRow = g.ld32(cinfo + 0x9Cu), vSamp = g.ld32(comp + 0xCu);
        a1 = sext(g.ld32(F(0x88)));
        a2 = sext(outRow);
        if (outRow < u(a1))
        {
            g.st32(F(0xB0), 0u); // last_row = FALSE
            g.st32(F(0x94), vSamp);
            a3 = sext(vSamp * 2u);
            t0 = sext(g.ld32(F(0x94)));
        }
        else
        {
            g.st32(F(0xB0), 1u);
            if (vSamp == 0)
                divZeroBreak(rdram, ctx, runtime);
            t0 = sext(vSamp);
            a0 = sext(g.ld32(comp + 0x20u));
            divuLo(ctx, u(a0), vSamp); // height_in_blocks % v_samp_factor
            const uint32_t rest = static_cast<uint32_t>(ctx->hi);
            const uint32_t rows = rest != 0 ? rest : vSamp;
            g.st32(F(0x94), rows);
            a3 = sext(rows);
        }
        uint32_t buffer;
        if (outRow != 0)
        {
            a2 = sext(outRow - 1u);
            mult(u(a2), u(t0));
            a0 = sext(g.ld32(cinfo + 4u));
            a3 = sext(u(a3) + u(t0)); // the prior iMCU row too
            t0 = 0;
            a1 = sext(g.ld32(coef + 0x48u + ci * 4u));
            a2 = ctx->lo;
            const uint32_t fn = g.ld32(u(a0) + 0x20u);
            a0 = sext(cinfo);
            const uint32_t v0 = u(callAt(fn)); // access_virt_barray
            g.st32(F(0xAC), 0u);
            buffer = v0 + g.ld32(comp + 0xCu) * 4u;
        }
        else
        {
            a2 = sext(outRow - 1u);
            t0 = 0;
            const uint32_t fn = g.ld32(g.ld32(cinfo + 4u) + 0x20u);
            a1 = sext(g.ld32(coef + 0x48u + ci * 4u));
            a0 = sext(cinfo);
            a2 = 0;
            g.st32(F(0xAC), 1u);
            buffer = u(callAt(fn));
        }
        g.st32(F(0x98), buffer);
        const uint32_t qt = g.ld32(comp + 0x4Cu);
        mult(ci, 0x18u);
        g.st64(F(0xC8), g.ld16(qt + 4u));   // Q02
        g.st32(F(0x128), ci + 1u);
        g.st64(F(0xB8), g.ld16(qt));        // Q00
        g.st32(F(0xB4), g.ld32(coef + 0x70u) + ci * 0x18u); // coef_bits
        g.st64(F(0xC0), g.ld16(qt + 2u));   // Q01
        g.st64(F(0xD0), g.ld16(qt + 0x10u)); // Q10
        a1 = 0;
        g.st32(F(0x130), comp + 0x54u);
        g.st64(F(0xE0), g.ld16(qt + 0x20u)); // Q20
        g.st64(F(0xD8), g.ld16(qt + 0x12u)); // Q11
        g.st32(F(0xA8), g.ld32(g.ld32(cinfo + 0x1C0u) + ci * 4u + 4u)); // inverse_DCT[ci]
        a0 = sext(g.ld32(F(0x94)));
        a2 = sext(g.ld32(g.ld32(F(0x80)) + ci * 4u));
        a3 = g.ld16(qt + 0x20u);
        g.st32(F(0xA0), u(a2)); // output_ptr
        if (static_cast<int32_t>(u(a0)) <= 0)
            continue;

        for (uint32_t blockRow = 0;;)
        {
            const uint32_t rowAt = F(0x98);
            const uint32_t bufferPtr0 = g.ld32(g.ld32(rowAt) + blockRow * 4u);
            uint32_t bufferPtr = bufferPtr0;
            a3 = sext(g.ld32(F(0xAC)));
            a2 = sext(g.ld32(rowAt));
            a0 = sext(g.ld32(rowAt));
            if (u(a3) != 0 && blockRow == 0)
                g.st32(F(0x9C), bufferPtr); // prev_block_row
            else
                g.st32(F(0x9C), g.ld32(g.ld32(rowAt) + blockRow * 4u - 4u));
            a2 = sext(g.ld32(F(0xB0)));
            a3 = sext(g.ld32(F(0x94)));
            uint32_t next;
            if (u(a2) != 0 && blockRow == u(a3) - 1u)
                next = bufferPtr;
            else
                next = g.ld32(g.ld32(rowAt) + blockRow * 4u + 4u);
            const uint32_t prev0 = g.ld32(F(0x9C));
            a2 = sext(prev0);
            a1 = sext(blockRow + 1u);
            const uint64_t q01Shift = g.ld64(F(0xC0)) << 8;
            int32_t dc3 = static_cast<int16_t>(g.ld16(prev0));
            g.st32(F(0x12C), blockRow + 1u);
            int32_t dc6 = static_cast<int16_t>(g.ld16(bufferPtr));
            g.st32(F(0xA4), 0u); // output_col
            int32_t dc9 = static_cast<int16_t>(g.ld16(next));
            g.st32(F(0xEC), static_cast<uint32_t>(dc3)); // DC2
            g.st32(F(0x90), g.ld32(comp + 0x1Cu) - 1u);   // last_block_column
            g.st32(F(0xE8), static_cast<uint32_t>(dc3)); // DC1
            g.st32(F(0xF4), static_cast<uint32_t>(dc6)); // DC5
            g.st32(F(0xF0), static_cast<uint32_t>(dc6)); // DC4
            g.st32(F(0xFC), static_cast<uint32_t>(dc9)); // DC8
            g.st32(F(0xF8), static_cast<uint32_t>(dc9)); // DC7
            g.st32(F(0x8C), 0u);                         // block_num
            g.st64(F(0x100), q01Shift);
            g.st64(F(0x108), g.ld64(F(0xD0)) << 8);
            g.st64(F(0x110), g.ld64(F(0xE0)) << 8);
            g.st64(F(0x118), g.ld64(F(0xD8)) << 8);
            g.st64(F(0x120), g.ld64(F(0xC8)) << 8);
            a3 = q01Shift;
            a0 = g.ld64(F(0xD8)) << 8;
            a1 = g.ld64(F(0xC8)) << 8;

            for (;;) // one block
            {
                a0 = sext(bufferPtr);
                a1 = sext(ws);
                a2 = 1;
                callAt(0x212248u); // jcopy_block_row(buffer_ptr, workspace, 1)
                a2 = sext(g.ld32(F(0x8C)));
                a3 = sext(g.ld32(F(0x90)));
                if (u(a2) < u(a3))
                {
                    dc6 = static_cast<int16_t>(g.ld16(bufferPtr + 0x80u));
                    dc3 = static_cast<int16_t>(g.ld16(g.ld32(F(0x9C)) + 0x80u));
                    dc9 = static_cast<int16_t>(g.ld16(next + 0x80u));
                }
                // one AC estimate: num = Q00 * k * (DC combination), pred = (Q << 7 +- num) / (Q << 8), clamped
                // to the coefficient's known bits. dc2 / dc1: the DC value the game leaves in a3 while working.
                const auto estimate = [&](uint32_t bitsIndex, uint32_t coefAt, bool signedLoad, int32_t k,
                                          int32_t dcs, uint32_t qAt, uint32_t qShiftAt, int a3From,
                                          bool negLoadsA2) {
                    const uint32_t al = g.ld32(g.ld32(F(0xB4)) + bitsIndex * 4u);
                    const uint32_t c = signedLoad ? static_cast<uint32_t>(static_cast<int16_t>(g.ld16(coefAt)))
                                                  : g.ld16(coefAt);
                    if (al == 0 || c != 0)
                        return;
                    if (a3From != 0)
                        a3 = sext(g.ld32(F(static_cast<uint32_t>(a3From))));
                    const int64_t product = mult(static_cast<uint32_t>(dcs), static_cast<uint32_t>(k));
                    a0 = g.ld64(F(0xB8));
                    a1 = static_cast<uint64_t>(product);
                    const uint64_t num = callAt(0x1F9390u); // muldi3
                    const uint64_t q = g.ld64(F(qAt));
                    a1 = g.ld64(F(qShiftAt));
                    if (static_cast<int64_t>(num) >= 0)
                        a0 = (q << 7) + num;
                    else
                    {
                        if (negLoadsA2)
                            a2 = q;
                        a0 = (q << 7) - num;
                    }
                    int32_t pred = static_cast<int32_t>(u(callAt(0x328AE0u))); // __divdi3
                    const uint32_t limit = 1u << (al & 31u);
                    if (static_cast<int32_t>(al) > 0 && !(pred < static_cast<int32_t>(limit)))
                        pred = static_cast<int32_t>(limit - 1u);
                    if (static_cast<int64_t>(num) < 0)
                        pred = -pred;
                    a0 = sext(static_cast<uint32_t>(pred));
                    g.st16(coefAt, static_cast<uint16_t>(pred));
                };
                const auto dc = [&](uint32_t off) { return static_cast<int32_t>(g.ld32(F(off))); };
                a2 = sext(g.ld32(F(0xB4)));
                estimate(1, ws + 2u, false, 36, dc(0xF0) - dc6, 0xC0, 0x100, 0, false);        // AC01
                a2 = sext(g.ld32(F(0xB4)));
                estimate(2, ws + 0x10u, true, 36, dc(0xEC) - dc(0xFC), 0xD0, 0x108, 0xEC, false); // AC10
                a2 = sext(g.ld32(F(0xB4)));
                estimate(3, ws + 0x20u, true, 9, dc(0xEC) + dc(0xFC) - dc(0xF4) * 2, 0xE0, 0x110, 0xEC, false); // AC20
                a2 = sext(g.ld32(F(0xB4)));
                estimate(4, ws + 0x12u, true, 5, dc(0xE8) - dc3 - dc(0xF8) + dc9, 0xD8, 0x118, 0xE8, true); // AC11
                a3 = sext(g.ld32(F(0xB4)));
                estimate(5, ws + 4u, false, 9, dc(0xF0) + dc6 - dc(0xF4) * 2, 0xC8, 0x120, 0, false); // AC02

                // the inverse DCT
                a0 = sext(cinfo);
                t0 = sext(g.ld32(F(0xA4)));
                a1 = sext(comp);
                a3 = sext(g.ld32(F(0xA0)));
                a2 = sext(ws);
                bufferPtr += 0x80u;
                g.st32(F(0xE8), g.ld32(F(0xEC))); // DC1 = DC2
                next += 0x80u;
                callAt(g.ld32(F(0xA8)));
                // slide the DC values along
                g.st32(F(0xF0), g.ld32(F(0xF4))); // DC4 = DC5
                const uint32_t scaled = g.ld32(comp + 0x24u);
                a1 = sext(g.ld32(F(0xFC)));
                a2 = sext(g.ld32(F(0x8C)) + 1u);
                a3 = sext(g.ld32(F(0x9C)) + 0x80u);
                a0 = sext(g.ld32(F(0x90)));
                g.st32(F(0xF8), u(a1));                  // DC7 = DC8
                g.st32(F(0xA4), g.ld32(F(0xA4)) + scaled); // output_col
                g.st32(F(0x8C), u(a2));
                g.st32(F(0xEC), static_cast<uint32_t>(dc3)); // DC2 = DC3
                g.st32(F(0xF4), static_cast<uint32_t>(dc6)); // DC5 = DC6
                g.st32(F(0xFC), static_cast<uint32_t>(dc9)); // DC8 = DC9
                g.st32(F(0x9C), u(a3));
                if (u(a0) < u(a2))
                {
                    a2 = sext(g.ld32(F(0xA0)) + scaled * 4u);
                    a1 = sext(g.ld32(F(0x12C)));
                    a3 = sext(g.ld32(F(0x94)));
                    g.st32(F(0xA0), u(a2)); // output_ptr
                    break;
                }
            }
            blockRow = u(a1);
            if (!(static_cast<int32_t>(blockRow) < static_cast<int32_t>(u(a3))))
                break;
        }
    }

    const uint32_t row = g.ld32(cinfo + 0x9Cu) + 1u;
    g.st32(cinfo + 0x9Cu, row);
    finish(row < g.ld32(cinfo + 0x140u) ? 3u : 4u);
}
