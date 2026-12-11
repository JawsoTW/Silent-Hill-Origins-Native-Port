// 0x20FAF8 CreateOditherTables(cinfo): libjpeg jquant1 create_odither_tables. Each output component gets a 16x16
// ordered-dither table for its colour count (Ncolors, quantizer +0x20), shared with an earlier component of the same
// count; a new one (make_odither_array, 0x400 bytes from alloc_small) holds (255 - 2 * base_dither_matrix
// 0x6A55A8) * 255 / ((count - 1) * 512), rounded towards zero (__divdi3 0x328AE0 on the magnitude). The tables go in
// the quantizer's odither (+0x34). Returns what the game leaves in v0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20FAF8, CreateOditherTables, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0xB0);
    const int saves[9][2] = {{23, 0x30}, {16, 0xA0}, {17, 0x90}, {18, 0x80}, {19, 0x70},
                             {20, 0x60}, {21, 0x50}, {22, 0x40}, {30, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));

    const int32_t nc = static_cast<int32_t>(g.ld32(cinfo + 0x78u));
    const uint32_t cq = g.ld32(cinfo + 0x1CCu);
    if (nc <= 0)
        return ret(ctx, static_cast<uint32_t>(nc));
    const uint32_t ncolors = cq + 0x20u, odither = cq + 0x34u;
    g.st32(frame.at(0), ncolors);
    g.st32(frame.at(8), odither);
    const auto divdi3 = [&](int64_t a, int64_t b) {
        setReg64(ctx, 4, static_cast<uint64_t>(a));
        setReg64(ctx, 5, static_cast<uint64_t>(b));
        call(rdram, ctx, runtime, 0x328AE0u, {});
        return static_cast<int32_t>(reg(ctx, 2));
    };
    int32_t i = 0;
    for (; i < static_cast<int32_t>(g.ld32(cinfo + 0x78u)); ++i)
    {
        g.st32(frame.at(0xC), static_cast<uint32_t>(i) * 4u);
        g.st32(frame.at(4), static_cast<uint32_t>(i + 1));
        const uint32_t nci = g.ld32(ncolors + static_cast<uint32_t>(i) * 4u);
        // an earlier component with the same count shares its table
        uint32_t table = 0;
        int32_t j = 0;
        if (i > 0)
        {
            if (nci == g.ld32(ncolors))
                table = g.ld32(odither);
            else
                for (j = 1; j < i; ++j)
                    if (g.ld32(ncolors + static_cast<uint32_t>(j) * 4u) == nci)
                    {
                        table = g.ld32(odither + static_cast<uint32_t>(j) * 4u);
                        break;
                    }
        }
        if (table == 0)
        {
            setReg(ctx, 7, static_cast<uint32_t>(j));
            table = call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 4u)), {cinfo, 1u, 0x400u}); // alloc_small
            const int64_t den = static_cast<int64_t>(static_cast<int32_t>(nci - 1u)) << 9;
            for (uint32_t r = 0; r < 16; ++r)
                for (uint32_t k = 0; k < 16; ++k)
                {
                    const int32_t m = static_cast<int32_t>(255u - 2u * g.ld8(0x6A55A8u + r * 16u + k));
                    const int64_t num = static_cast<int64_t>(m) * 255; // mult: lo / hi kept
                    ctx->lo = sext(static_cast<uint32_t>(num));
                    ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(num) >> 32));
                    const int32_t q = num < 0 ? static_cast<int32_t>(0u - static_cast<uint32_t>(divdi3(-num, den)))
                                              : divdi3(num, den);
                    g.st32(table + r * 64u + k * 4u, static_cast<uint32_t>(q));
                }
        }
        g.st32(odither + static_cast<uint32_t>(i) * 4u, table);
    }
    ret(ctx, static_cast<uint32_t>(i) * 4u); // the loop's last delay slot
}
