// 0x2E8678 AdpcmEncodeStep(sample, pred, index): one IMA ADPCM encoder step: the 4-bit code for sample (16-bit) given
// the predicted value *pred and step index *index (step table at 0x685460, index changes at 0x685440); updates
// *pred (clamped to 16 bits) and *index (0..88). Returns the code.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2E8678, AdpcmEncodeStep, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int32_t sample = static_cast<int16_t>(arg(ctx, 0));
    const uint32_t predp = arg(ctx, 1), indexp = arg(ctx, 2);
    const int32_t s16 = static_cast<int32_t>(g.ld16(0x685460u + g.ld32(indexp) * 2) << 16); // step << 16
    int32_t diff = static_cast<int32_t>(static_cast<uint32_t>(sample) - g.ld32(predp));
    uint32_t code = 0;
    if (diff < 0)
    {
        code = 8;
        diff = static_cast<int32_t>(0u - static_cast<uint32_t>(diff));
    }
    for (int bit = 2; bit >= 0; --bit) // step, step / 2, step / 4
    {
        const int32_t part = s16 >> (18 - bit);
        if (!(diff < part))
        {
            diff -= part;
            code |= 1u << bit;
        }
    }
    const uint32_t eighth = static_cast<uint32_t>(s16 >> 19);
    const uint32_t p = (code & 8u) ? static_cast<uint32_t>(sample) + static_cast<uint32_t>(diff) - eighth
                                   : static_cast<uint32_t>(sample) - static_cast<uint32_t>(diff) + eighth;
    g.st32(predp, p);
    const int32_t q = static_cast<int32_t>(g.ld32(predp));
    if (q > 0x7FFF)
        g.st32(predp, 0x7FFF);
    else if (q < -0x8000)
        g.st32(predp, 0xFFFF8000u);
    const int32_t idx = static_cast<int32_t>(g.ld32(indexp) + static_cast<uint32_t>(static_cast<int16_t>(
                                                                  g.ld16(0x685440u + code * 2))));
    g.st32(indexp, static_cast<uint32_t>(idx));
    if (idx < 0)
        g.st32(indexp, 0);
    else if (!(idx < 0x59))
        g.st32(indexp, 0x58);
    ret(ctx, code);
}
