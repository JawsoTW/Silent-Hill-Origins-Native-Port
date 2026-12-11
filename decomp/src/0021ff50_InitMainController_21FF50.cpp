// 0x21FF50 InitMainController(cinfo, needFullBuffer): libjpeg jdmainct jinit_d_main_controller. The 0x50-byte
// main controller comes from the memory manager's alloc_small (cinfo +4: +0), goes in cinfo +0x1A8 with
// start_pass_main (0x220178). A full buffer is an error (4). When the upsampler needs context rows
// (+0x1C4: +8) it checks min_DCT_scaled_size (+0x13C) >= 2 (error 0x2F) and sets up the two funny pointer lists
// (+0x38 / +0x3C, alloc_funny_pointers inline); then each component (+0xD8, 0x54 bytes) gets its sample rows
// from alloc_sarray (+8) in main +8.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21FF50, InitMainController, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), needFullBuffer = arg(ctx, 1);
    const Frame frame(ctx, 0x90);
    const int saves[8][2] = {{16, 0x80}, {18, 0x60}, {23, 0x10}, {17, 0x70}, {19, 0x50}, {20, 0x40}, {21, 0x30}, {22, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const auto setLoHi = [ctx](uint32_t lo, uint32_t hi) {
        ctx->lo = sext(lo);
        ctx->hi = sext(hi);
    };
    const auto mult = [&](int32_t a, int32_t b) {
        const int64_t product = static_cast<int64_t>(a) * b;
        setLoHi(static_cast<uint32_t>(product), static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<int32_t>(product);
    };
    // the game's `beql $v0, $zero / break 0, 7` then `div`
    const auto divide = [&](int32_t a, int32_t b) {
        int32_t q, r;
        if (b == 0)
        {
            // PS2RECOMP-QUIRK: the break 7 goes to handleBreak and the game keeps going (the PS2 traps); the div by 0
            // then leaves lo = dividend < 0 ? 1 : -1 and hi = dividend
            runtime->handleBreak(rdram, ctx);
            q = a < 0 ? 1 : -1;
            r = a;
        }
        else if (b == -1 && a == INT32_MIN)
        {
            q = INT32_MIN;
            r = 0;
        }
        else
        {
            q = a / b;
            r = a % b;
        }
        setLoHi(static_cast<uint32_t>(q), static_cast<uint32_t>(r));
        return q;
    };
    // a memory manager method: cinfo +4, then the slot
    const auto method = [&](uint32_t slot) { return g.ld32(g.ld32(cinfo + 4u) + slot); };
    const auto errorExit = [&](uint32_t code) {
        g.st32(g.ld32(cinfo) + 0x14u, code);
        setReg(ctx, 5, g.ld32(cinfo));
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo});
    };

    const uint32_t mainc = call(rdram, ctx, runtime, method(0), {cinfo, 1u, 0x50u}); // alloc_small
    g.st32(cinfo + 0x1A8u, mainc);
    g.st32(mainc, 0x220178u); // start_pass_main
    if (needFullBuffer != 0)
        errorExit(4u); // JERR_BAD_BUFFER_MODE

    int32_t ngroups;
    if (g.ld32(g.ld32(cinfo + 0x1C4u) + 8u) != 0) // the upsampler needs context rows
    {
        if (static_cast<int32_t>(g.ld32(cinfo + 0x13Cu)) < 2)
        {
            setReg(ctx, 3, 0x2Fu);
            errorExit(0x2Fu); // JERR_NOTIMPL
        }
        // alloc_funny_pointers
        const int32_t m = static_cast<int32_t>(g.ld32(cinfo + 0x13Cu));
        const uint32_t lists = call(rdram, ctx, runtime, method(0), {cinfo, 1u, g.ld32(cinfo + 0x24u) << 3});
        g.st32(mainc + 0x38u, lists);
        g.st32(mainc + 0x3Cu, lists + (g.ld32(cinfo + 0x24u) << 2));
        uint32_t comp = g.ld32(cinfo + 0xD8u);
        for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x24u)); ++ci, comp += 0x54u)
        {
            const int32_t scaled = mult(static_cast<int32_t>(g.ld32(comp + 0xCu)), static_cast<int32_t>(g.ld32(comp + 0x24u)));
            const int32_t rgroup = divide(scaled, static_cast<int32_t>(g.ld32(cinfo + 0x13Cu)));
            const int32_t rows = mult(rgroup, m + 4);
            const uint32_t block = call(rdram, ctx, runtime, method(0), {cinfo, 1u, static_cast<uint32_t>(rows) << 3});
            const uint32_t xbuf = block + (static_cast<uint32_t>(rgroup) << 2);
            g.st32(g.ld32(mainc + 0x38u) + static_cast<uint32_t>(ci) * 4u, xbuf);
            g.st32(g.ld32(mainc + 0x3Cu) + static_cast<uint32_t>(ci) * 4u, xbuf + (static_cast<uint32_t>(rows) << 2));
        }
        ngroups = static_cast<int32_t>(g.ld32(cinfo + 0x13Cu)) + 2;
    }
    else
        ngroups = static_cast<int32_t>(g.ld32(cinfo + 0x13Cu));

    uint32_t last = g.ld32(cinfo + 0x24u);
    uint32_t comp = g.ld32(cinfo + 0xD8u);
    for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x24u)); ++ci, comp += 0x54u)
    {
        const int32_t dctSize = static_cast<int32_t>(g.ld32(comp + 0x24u));
        const int32_t scaled = mult(static_cast<int32_t>(g.ld32(comp + 0xCu)), dctSize);
        const int32_t rgroup = divide(scaled, static_cast<int32_t>(g.ld32(cinfo + 0x13Cu)));
        const int32_t width = mult(static_cast<int32_t>(g.ld32(comp + 0x1Cu)), dctSize);
        const int32_t rows = mult(rgroup, ngroups);
        setReg(ctx, 8, static_cast<uint32_t>(dctSize));
        const uint32_t buffer = call(rdram, ctx, runtime, method(8), {cinfo, 1u, static_cast<uint32_t>(width), static_cast<uint32_t>(rows)}); // alloc_sarray
        g.st32(mainc + 8u + static_cast<uint32_t>(ci) * 4u, buffer);
        last = 0;
    }
    ret(ctx, last);
}
