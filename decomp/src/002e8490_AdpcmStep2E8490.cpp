// 0x2E8490 AdpcmStep2E8490 (nib, &pred, &idx): one IMA ADPCM decode step: step = the 16-bit table at 0x685460[idx], pred +=
// or -= ((nib & 7) * 2 + 1) * step >> 3 (bit 8 = minus), clamped to -32768..32767; idx += the table at
// 0x685440[nib], kept in 0..0x58. Returns 0x58, or the negative idx when it went below 0
#include "decomp_d.h"

PS2X_DECOMP(0x2E8490, AdpcmStep2E8490, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t nib = arg(ctx, 0), pred = arg(ctx, 1), idxp = arg(ctx, 2);
    const int32_t step = static_cast<int16_t>(g.ld16((g.ld32(idxp) << 1) + 0x685460u));
    const uint32_t delta = ((((nib & 7u) << 1) + 1) * static_cast<uint32_t>(step)) >> 3;
    if ((nib & 8u) != 0)
        g.st32(pred, g.ld32(pred) - delta);
    else
        g.st32(pred, g.ld32(pred) + delta);
    const int32_t p = static_cast<int32_t>(g.ld32(pred));
    if (p < -0x8000)
        g.st32(pred, 0xFFFF8000u);
    else if (p > 0x7FFF)
        g.st32(pred, 0x7FFF);
    const uint32_t idx = g.ld32(idxp) + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16((nib << 1) + 0x685440u))));
    g.st32(idxp, idx);
    if (static_cast<int32_t>(idx) < 0)
    {
        g.st32(idxp, 0);
        ret(ctx, idx);
        return;
    }
    if (static_cast<int32_t>(idx) >= 0x59)
        g.st32(idxp, 0x58);
    ret(ctx, 0x58);
}
