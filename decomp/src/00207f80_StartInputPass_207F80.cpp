// 0x207F80 StartInputPass(cinfo): libjpeg jdinput start_input_pass. per_scan_setup (0x207D58), then latch_quant_tables:
// each scan component (+0x148 of them at +0x14C) without a saved table (+0x4C) gets a 0x84-byte copy of its
// quantization table (+0x10 indexes cinfo +0xA4; a missing one is error 0x34, JERR_NO_QUANT_TABLE). Then the
// entropy decoder's and the coefficient controller's start passes, and the input controller consumes through the
// coefficient controller's consume_data. Returns what the game leaves in v0 (consume_data).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x207F80, StartInputPass, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x90);
    const int saves[8][2] = {{17, 0x70}, {18, 0x60}, {16, 0x80}, {19, 0x50}, {20, 0x40}, {21, 0x30}, {22, 0x20}, {23, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    call(rdram, ctx, runtime, 0x207D58u, {cinfo}); // per_scan_setup
    for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x148u)); ++ci)
    {
        const uint32_t comp = g.ld32(cinfo + 0x14Cu + static_cast<uint32_t>(ci) * 4u);
        setReg(ctx, 6, static_cast<uint32_t>(ci + 1)); // the game counts in a2
        if (g.ld32(comp + 0x4Cu) != 0) // quant_table saved already
            continue;
        const uint32_t qtblno = g.ld32(comp + 0x10u);
        if (qtblno >= 4u || g.ld32(cinfo + 0xA4u + qtblno * 4u) == 0)
        {
            const uint32_t err = g.ld32(cinfo);
            g.st32(err + 0x14u, 0x34u); // JERR_NO_QUANT_TABLE
            g.st32(g.ld32(cinfo) + 0x18u, qtblno);
            setReg(ctx, 3, g.ld32(cinfo));
            call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo}); // error_exit
        }
        const uint32_t qtbl = call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 4u)), {cinfo, 1u, 0x84u}); // alloc_small
        const uint32_t src = g.ld32(cinfo + 0xA4u + qtblno * 4u);
        // a 0x84-byte copy, 32 bytes at a time (ldl / ldr when either side is not 8-aligned), then the last word
        const bool aligned = ((src | qtbl) & 7u) == 0;
        uint64_t w[4] = {};
        for (uint32_t k = 0; k < 0x80u; k += 0x20u)
        {
            for (uint32_t q = 0; q < 4; ++q)
                w[q] = aligned ? g.ld64(src + k + q * 8u) : g.ldu64(src + k + q * 8u);
            for (uint32_t q = 0; q < 4; ++q)
                aligned ? g.st64(qtbl + k + q * 8u, w[q]) : g.stu64(qtbl + k + q * 8u, w[q]);
        }
        g.st32(qtbl + 0x80u, g.ld32(src + 0x80u));
        setReg(ctx, 4, qtbl + 0x80u);
        setReg(ctx, 5, qtbl);
        setReg(ctx, 6, static_cast<uint32_t>(ci + 1));
        for (int q = 0; q < 4; ++q)
            setReg64(ctx, 7 + q, w[q]); // a3, t0, t1, t2: the last 32 bytes
        g.st32(comp + 0x4Cu, qtbl);
    }
    call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x1BCu)), {cinfo}); // entropy start_pass
    call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x1ACu)), {cinfo}); // coef start_input_pass
    const uint32_t consume = g.ld32(g.ld32(cinfo + 0x1ACu) + 4u);
    g.st32(g.ld32(cinfo + 0x1B4u), consume); // inputctl consume_input
    ret(ctx, consume);
}
