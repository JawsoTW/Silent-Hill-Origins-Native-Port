// 0x2FF930 MpegDecodeMotionVectors (dec, vectors, a2, table, k, full, t2, t3, stack: s6, s3, fp) (MPEG motion vectors, 0xB0-byte
// stack frame): with full == 1 and t2 and the stack's second word both 0, one bit (0x300488(dec, 1)) goes to table[k] and
// table[k + 2], vector k is decoded by 0x2FF508(dec, &vectors[k * 2], a2, t3, s6, s3, fp, 0) and copied to vector k + 2 (its
// word is returned); with full == 1 otherwise only that decode and copy; else table[k] = a bit, vector k decoded,
// table[k + 2] = a bit and vector k + 2 decoded (that call's result is returned)
#include "decomp_d.h"

PS2X_DECOMP(0x2FF930, MpegDecodeMotionVectors, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t inArgs = reg(ctx, 29);
    const uint64_t dec = reg64(ctx, 4), a2 = reg64(ctx, 6), t3 = reg64(ctx, 11);
    const uint32_t vectors = arg(ctx, 1), table = arg(ctx, 3), k = arg(ctx, 4);
    const bool full = reg64(ctx, 9) == 1, t2Zero = reg64(ctx, 10) == 0;
    const uint32_t s6 = g.ld32(inArgs), s3 = g.ld32(inArgs + 8), fpArg = g.ld32(inArgs + 0x10);
    auto getBit = [&]() {
        setReg64(ctx, 4, dec);
        setReg(ctx, 5, 1);
        return jal(rdram, ctx, runtime, 0x300488u);
    };
    auto setDecodeArgs = [&](uint32_t at) {
        setReg64(ctx, 4, dec);
        setReg(ctx, 5, at);
        setReg64(ctx, 6, a2);
        setReg64(ctx, 7, t3);
        setReg(ctx, 8, s6);
        setReg(ctx, 9, s3);
        setReg(ctx, 10, fpArg);
        setReg(ctx, 11, 0);
    };
    auto decode = [&](uint32_t at) {
        setDecodeArgs(at);
        jal(rdram, ctx, runtime, 0x2FF508u);
    };
    const uint32_t entry = table + k * 4, vector = vectors + k * 8;
    {
        const Frame frame(ctx, 0xB0);
        g.st32(frame.at(0), table);
        if (full)
        {
            if (t2Zero && s3 == 0)
            {
                const uint32_t bit = getBit();
                g.st32(entry + 8, bit);
                g.st32(entry, bit);
            }
            decode(vector);
            g.st32(vector + 0x10, g.ld32(vector));
            g.st32(vector + 0x14, g.ld32(vector + 4));
            ret(ctx, g.ld32(vector));
            return;
        }
        g.st32(entry, getBit());
        decode(vector);
        g.st32(entry + 8, getBit());
    }
    setDecodeArgs(vector + 0x10);
    tailJump(ctx, 0x2FF508u); // the game's tail call (j), made from the caller's stack
}
