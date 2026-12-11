// 0x301858 MpegReadSliceHeader (dec, a1, mbAddressOut, flagOut, predictors) (_sceMpegSlice): dec +0x12C = 0, 0x302968(dec); skips bytes
// (0x302800(dec, 8)) until the next 24 bits (0x300570) are a start code prefix (1) or the data ended (+0x878); a slice code
// (32 bits) outside 0x101..0x1AF is reported (0x2FDDC8, "slice_start_code(0x%08x) out of range") and gives 2; else
// 0x302960(dec), +0x1C4 = the 5-bit quantiser scale, extra slice information bytes are skipped, the address increment
// 0x300028(dec) goes to *flagOut; when +0x12C was set meanwhile an error is reported (0x2FDD70) and 1 returned; else
// *mbAddressOut = (row - 1) * width (+0x13C) + increment - 1, *flagOut = 1, +0x1C0 = 1, the 8 predictor words are cleared
// and 0 is returned
#include "decomp_d.h"

PS2X_DECOMP(0x301858, MpegReadSliceHeader, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t dec = arg(ctx, 0), mbAddressOut = arg(ctx, 2), flagOut = arg(ctx, 3), predictors = arg(ctx, 4);
    g.st32(dec + 0x12C, 0);
    jal(rdram, ctx, runtime, 0x302968u, {dec});
    for (;;)
    {
        jal(rdram, ctx, runtime, 0x300570u, {dec, 0x18});
        if (reg64(ctx, 2) == 1 || g.ld32(dec + 0x878) != 0)
            break;
        jal(rdram, ctx, runtime, 0x302800u, {dec, 8});
    }
    jal(rdram, ctx, runtime, 0x300570u, {dec, 0x20});
    const uint64_t code = reg64(ctx, 2);
    if (static_cast<uint32_t>(code) - 0x101u >= 0xAFu)
    {
        setReg64(ctx, 6, code);
        jal(rdram, ctx, runtime, 0x2FDDC8u, {dec, 0x6B0918u});
        ret(ctx, 2);
        return;
    }
    jal(rdram, ctx, runtime, 0x302960u, {dec});
    g.st32(dec + 0x1C4, jal(rdram, ctx, runtime, 0x300488u, {dec, 5}));
    jal(rdram, ctx, runtime, 0x300488u, {dec, 1});
    if (reg64(ctx, 2) != 0)
    {
        jal(rdram, ctx, runtime, 0x300488u, {dec, 1});
        jal(rdram, ctx, runtime, 0x302800u, {dec, 7});
        for (;;)
        {
            jal(rdram, ctx, runtime, 0x300488u, {dec, 1});
            if (reg64(ctx, 2) == 0)
                break;
            jal(rdram, ctx, runtime, 0x302800u, {dec, 8});
        }
    }
    jal(rdram, ctx, runtime, 0x300028u, {dec});
    const uint64_t increment = reg64(ctx, 2);
    g.st32(flagOut, static_cast<uint32_t>(increment));
    if (g.ld32(dec + 0x12C) != 0)
    {
        setReg64(ctx, 6, increment);
        jal(rdram, ctx, runtime, 0x2FDD70u, {dec, 0x6B0940u});
        ret(ctx, 1);
        return;
    }
    const uint32_t row = (static_cast<uint32_t>(code) & 0xFF) - 1;
    g.st32(mbAddressOut, row * g.ld32(dec + 0x13C) + static_cast<uint32_t>(increment) - 1);
    g.st32(flagOut, 1);
    g.st32(dec + 0x1C0, 1);
    for (uint32_t i = 0; i < 8; ++i)
        g.st32(predictors + i * 4, 0);
    ret(ctx, 0);
}
