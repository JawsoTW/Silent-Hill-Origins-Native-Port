// 0x21DCE8 StartPassIdct(cinfo): libjpeg jddctmgr start_pass. For each component it picks the inverse DCT routine
// for its scaled size (1x1 0x221F10, 2x2 0x221BD8, 4x4 0x221638; 8x8 by dct_method: islow 0x220DE8, ifast
// 0x220820, float 0x220310), else JERR_BAD_DCTSIZE / JERR_NOT_COMPILED. When the component is needed, has a
// quantisation table and its multiplier table was built for another method, the table is rebuilt: islow copies
// the quantisation values, ifast scales them by the AAN scales (0x6A65B0, __muldi3 then DESCALE by 12), float
// multiplies by the AAN scale factors of row and column (0x6A6630) in soft double math and stores floats.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21DCE8, StartPassIdct, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64);
    const Frame frame(ctx, 0xC0);
    const int saves[9][2] = {{17, 0xA0}, {22, 0x50}, {16, 0xB0}, {18, 0x90}, {19, 0x80},
                             {20, 0x70}, {21, 0x60}, {23, 0x40}, {30, 0x30}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t aanScales = 0x6A65B0u, aanScaleFactor = 0x6A6630u;
    enum { kIslow = 0, kIfast = 1, kFloat = 2 };

    const uint32_t idct = g.ld32(cinfo + 0x1C0u);
    const int32_t numComponents = static_cast<int32_t>(g.ld32(cinfo + 0x24u));
    if (numComponents <= 0)
        return ret(ctx, static_cast<uint32_t>(numComponents));
    const auto errorExit = [&]() {
        setReg64(ctx, 4, cinfo64);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {}); // err->error_exit(cinfo)
    };

    int32_t method = 0;
    uint32_t methodPtr = 0;
    uint32_t comp = g.ld32(cinfo + 0xD8u);
    for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x24u)); ++ci, comp += 0x54u)
    {
        const int32_t size = static_cast<int32_t>(g.ld32(comp + 0x24u)); // DCT_scaled_size
        if (size == 1 || size == 2 || size == 4)
        {
            method = kIslow;
            methodPtr = size == 1 ? 0x221F10u : size == 2 ? 0x221BD8u : 0x221638u;
        }
        else if (size == 8)
        {
            const int32_t dctMethod = static_cast<int32_t>(g.ld32(cinfo + 0x48u));
            if (dctMethod == 1)
                method = kIfast, methodPtr = 0x220820u;
            else if (dctMethod == 0)
                method = kIslow, methodPtr = 0x220DE8u;
            else if (dctMethod == 2)
                method = kFloat, methodPtr = 0x220310u;
            else
            {
                g.st32(g.ld32(cinfo) + 0x14u, 0x30u); // JERR_NOT_COMPILED
                errorExit();
            }
        }
        else
        {
            const uint32_t err = g.ld32(cinfo);
            g.st32(err + 0x14u, 7u); // JERR_BAD_DCTSIZE
            g.st32(err + 0x18u, static_cast<uint32_t>(size));
            setReg(ctx, 5, g.ld32(cinfo));
            errorExit();
        }
        g.st32(idct + 4u + static_cast<uint32_t>(ci) * 4u, methodPtr); // inverse_DCT[ci]

        if (g.ld32(comp + 0x30u) == 0) // component_needed
            continue;
        const uint32_t curMethod = idct + 0x2Cu + static_cast<uint32_t>(ci) * 4u;
        if (static_cast<int32_t>(g.ld32(curMethod)) == method)
            continue;
        const uint32_t qtbl = g.ld32(comp + 0x4Cu);
        if (qtbl == 0)
            continue;
        g.st32(curMethod, static_cast<uint32_t>(method));
        const uint32_t table = g.ld32(comp + 0x50u); // dct_table

        if (method == kIfast)
        {
            for (uint32_t i = 0; i < 64; ++i)
            {
                setReg(ctx, 4, g.ld16(qtbl + i * 2u));
                setReg(ctx, 5, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(aanScales + i * 2u)))));
                call(rdram, ctx, runtime, 0x1F9390u, {}); // __muldi3
                const uint64_t scaled = (reg64(ctx, 2) + 0x800u) << 20;
                g.st32(table + i * 4u, static_cast<uint32_t>(static_cast<int64_t>(scaled) >> 32)); // DESCALE(, 12)
            }
        }
        else if (method == kIslow)
        {
            for (uint32_t i = 0; i < 64; ++i)
                g.st32(table + i * 4u, g.ld16(qtbl + i * 2u));
        }
        else if (method == kFloat)
        {
            uint32_t i = 0;
            for (uint32_t row = 0; row < 8; ++row)
            {
                setReg(ctx, 5, row + 1u);
                const uint64_t rowScale = g.ld64(aanScaleFactor + row * 8u);
                for (uint32_t col = 0; col < 8; ++col, ++i)
                {
                    const int32_t q = static_cast<int16_t>(g.ld16(qtbl + i * 2u));
                    setReg(ctx, 4, static_cast<uint32_t>(q));
                    call(rdram, ctx, runtime, 0x1F7C40u, {}); // __floatsidf
                    uint64_t d = reg64(ctx, 2);
                    if (q < 0)
                    {
                        // the unsigned fix-up: + 65536.0
                        setReg64(ctx, 4, d);
                        setReg64(ctx, 5, 0x40F0000000000000ull);
                        call(rdram, ctx, runtime, 0x1F7608u, {}); // __adddf3
                        d = reg64(ctx, 2);
                    }
                    setReg64(ctx, 4, d);
                    setReg64(ctx, 5, rowScale);
                    call(rdram, ctx, runtime, 0x1F76C8u, {}); // __muldf3
                    setReg64(ctx, 4, reg64(ctx, 2));
                    setReg64(ctx, 5, g.ld64(aanScaleFactor + col * 8u));
                    call(rdram, ctx, runtime, 0x1F76C8u, {}); // __muldf3
                    setReg64(ctx, 4, reg64(ctx, 2));
                    call(rdram, ctx, runtime, 0x1F7E60u, {}); // __truncdfsf2
                    g.stf(table + i * 4u, ctx->f[0]);
                }
            }
        }
        else
        {
            g.st32(g.ld32(cinfo) + 0x14u, 0x30u); // JERR_NOT_COMPILED
            errorExit();
        }
    }
    ret(ctx, 0u);
}
