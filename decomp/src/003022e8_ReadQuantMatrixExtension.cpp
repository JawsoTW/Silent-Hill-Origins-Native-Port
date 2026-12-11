// 0x3022E8 ReadQuantMatrixExtension (dec): the quant matrix extension's four load flags (0x300488, 1 bit each): intra (+0x850) and non-intra
// (+0x854) load the IPU's tables (SETIQ 0x50000000 / 0x58000000 between two 0x3027C8 waits; +0x82C = 0x50000000 both
// times, +0x828 = 1); the chroma ones are errors (0x2FDD70, the second a tail jump)
#include "decomp_d.h"

PS2X_DECOMP(0x3022E8, ReadQuantMatrixExtension, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0);
    bool chromaNonIntra;
    {
        const Frame frame(ctx, 0x20);
        auto flag = [&]() {
            jal(rdram, ctx, runtime, 0x300488u, {dec, 1});
            return reg64(ctx, 2);
        };
        auto setIq = [&](uint32_t cmd) {
            jal(rdram, ctx, runtime, 0x3027C8u, {dec});
            g.st32(0x10002000u, cmd);
            g.st32(dec + 0x82C, 0x50000000u);
            g.st32(dec + 0x828, 1);
            jal(rdram, ctx, runtime, 0x3027C8u, {dec, 1});
        };
        uint64_t v = flag();
        g.st32(dec + 0x850, static_cast<uint32_t>(v));
        if (v != 0)
            setIq(0x50000000u);
        v = flag();
        g.st32(dec + 0x854, static_cast<uint32_t>(v));
        if (v != 0)
            setIq(0x58000000u);
        if (flag() != 0)
            jal(rdram, ctx, runtime, 0x2FDD70u, {dec, 0x6B09C8u});
        chromaNonIntra = flag() != 0;
    }
    if (chromaNonIntra)
    {
        setReg(ctx, 4, dec);
        setReg(ctx, 5, 0x6B09F0u);
        tailJump(ctx, 0x2FDD70u);
        return;
    }
    retVoid(ctx);
}
