// 0x207D58 PerScanSetup(cinfo): libjpeg jdinput per_scan_setup. One component in the scan: an MCU is one block,
// the scan is the component's blocks (+0x1C / +0x20), last_row_height is the height in blocks mod v_samp_factor
// (or all of it). Several (1-4, else error 0x1A, JERR_COMPONENT_COUNT): MCUs per row / rows from the image size
// over the largest sampling factors times 8 (jdiv_round_up 0x212180), each component's MCU of h x v blocks with its
// last column / row sizes, and the MCU's block membership list (+0x168, more than 10 is error 0xD,
// JERR_BAD_MCU_SIZE). Returns what the game leaves in v0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x207D58, PerScanSetup, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x70);
    const int saves[6][2] = {{17, 0x50}, {16, 0x60}, {18, 0x40}, {19, 0x30}, {20, 0x20}, {21, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    // PS2RECOMP-QUIRK: divu by 0 leaves lo all ones and the dividend in hi, and the game's break 7 goes to
    // handleBreak and the game keeps going (so the remainder used is the dividend); on the PS2 the break traps.
    const auto remU = [&](uint32_t a, uint32_t b) { // divu, then mfhi
        if (b == 0)
        {
            ctx->lo = 0xFFFFFFFFFFFFFFFFull;
            ctx->hi = sext(a);
            return a;
        }
        ctx->lo = sext(a / b);
        ctx->hi = sext(a % b);
        return a % b;
    };
    const auto mult = [&](uint32_t a, uint32_t b) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    const auto error = [&](uint32_t code) {
        g.st32(g.ld32(cinfo) + 0x14u, code);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo}); // error_exit
    };

    const uint32_t nc = g.ld32(cinfo + 0x148u);
    setReg(ctx, 6, nc); // the game keeps the count in a2
    if (nc == 1u)
    {
        const uint32_t comp = g.ld32(cinfo + 0x14Cu);
        g.st32(cinfo + 0x15Cu, g.ld32(comp + 0x1Cu)); // MCUs_per_row = width_in_blocks
        g.st32(cinfo + 0x160u, g.ld32(comp + 0x20u)); // MCU_rows_in_scan = height_in_blocks
        g.st32(comp + 0x34u, 1u); // MCU_width
        const uint32_t vSamp = g.ld32(comp + 0xCu), height = g.ld32(comp + 0x20u);
        g.st32(comp + 0x38u, 1u); // MCU_height
        g.st32(comp + 0x40u, g.ld32(comp + 0x24u)); // MCU_sample_width = DCT_scaled_size
        g.st32(comp + 0x3Cu, 1u); // MCU_blocks
        g.st32(comp + 0x44u, 1u); // last_col_width
        const uint32_t tmp = remU(height, vSamp);
        if (vSamp == 0)
            runtime->handleBreak(rdram, ctx); // break 0, 7
        g.st32(comp + 0x48u, tmp != 0 ? tmp : vSamp); // last_row_height
        g.st32(cinfo + 0x164u, 1u); // blocks_in_MCU
        g.st32(cinfo + 0x168u, 0u); // MCU_membership[0]
        return ret(ctx, height);
    }
    if (nc - 1u >= 4u)
    {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, 0x1Au); // JERR_COMPONENT_COUNT
        g.st32(g.ld32(cinfo) + 0x18u, g.ld32(cinfo + 0x148u));
        g.st32(g.ld32(cinfo) + 0x1Cu, 4u); // MAX_COMPS_IN_SCAN
        setReg(ctx, 6, 4u);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo, g.ld32(cinfo)}); // error_exit
    }
    const auto roundUp = [&](uint32_t a, uint32_t b) {
        setReg64(ctx, 4, a); // lwu: zero-extended
        setReg(ctx, 5, b);
        call(rdram, ctx, runtime, 0x212180u, {}); // jdiv_round_up
        return reg(ctx, 2);
    };
    g.st32(cinfo + 0x15Cu, roundUp(g.ld32(cinfo + 0x1Cu), g.ld32(cinfo + 0x134u) << 3)); // max_h_samp_factor * DCTSIZE
    const uint32_t rows = roundUp(g.ld32(cinfo + 0x20u), g.ld32(cinfo + 0x138u) << 3);
    g.st32(cinfo + 0x160u, rows);
    g.st32(cinfo + 0x164u, 0u);
    if (static_cast<int32_t>(g.ld32(cinfo + 0x148u)) <= 0)
        return ret(ctx, rows);
    int32_t ci = 0;
    for (; ci < static_cast<int32_t>(g.ld32(cinfo + 0x148u)); ++ci)
    {
        const uint32_t comp = g.ld32(cinfo + 0x14Cu + static_cast<uint32_t>(ci) * 4u);
        const uint32_t h = g.ld32(comp + 8u), v = g.ld32(comp + 0xCu), scaled = g.ld32(comp + 0x24u);
        const uint32_t width = g.ld32(comp + 0x1Cu);
        const uint32_t blocks = mult(h, v);
        const uint32_t sampleWidth = mult(h, scaled);
        g.st32(comp + 0x34u, h);
        const uint32_t colRem = remU(width, h);
        g.st32(comp + 0x38u, v);
        g.st32(comp + 0x3Cu, blocks);
        g.st32(comp + 0x40u, sampleWidth);
        if (h == 0)
            runtime->handleBreak(rdram, ctx); // break 0, 7
        const uint32_t rowRem = remU(g.ld32(comp + 0x20u), v); // no break check here in the game
        g.st32(comp + 0x44u, colRem != 0 ? colRem : h);
        g.st32(comp + 0x48u, rowRem != 0 ? rowRem : v);
        int32_t n = static_cast<int32_t>(blocks);
        if (static_cast<int32_t>(g.ld32(cinfo + 0x164u) + blocks) >= 11)
        {
            setReg(ctx, 5, rowRem); // the remainders and the component, still in a1 / a2 / a3
            setReg(ctx, 6, colRem);
            setReg(ctx, 7, comp);
            error(0xDu); // JERR_BAD_MCU_SIZE
        }
        for (; n > 0; --n)
        {
            const uint32_t at = g.ld32(cinfo + 0x164u);
            g.st32(cinfo + 0x168u + at * 4u, static_cast<uint32_t>(ci));
            g.st32(cinfo + 0x164u, at + 1u);
        }
    }
    ret(ctx, static_cast<uint32_t>(ci) * 4u);
}
