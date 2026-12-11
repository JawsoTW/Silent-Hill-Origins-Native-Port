// 0x2FF508 DecodeMotionVector (dec, pmv, dmvector, hRSize, vRSize, dmv, mvscale, fullPel): MPEG-2's motion_vector through the IPU's VDEC:
// for the horizontal then the vertical part, the motion code (command 0x38000000: flush 0x300698, start, result from 0x300308; the
// bitstream top and bits left kept in +0x848 / +0x84C, +0x12C set when the result is 0), the residual (0x300488 with the r_size) when
// both are non-zero, then the predictor (halved for full-pel, the vertical one also scaled by mvscale) moved and wrapped into
// [-16 << r_size, 16 << r_size) and stored back; with dmv, the dual-prime differential (command 0x3C000000) after each part; returns
// the last (+0x12C) flag with dmv, else the vertical vector
#include "decomp_d.h"

PS2X_DECOMP(0x2FF508, DecodeMotionVector, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const uint32_t dec = arg(ctx, 0), pmv = arg(ctx, 1), dmvector = arg(ctx, 2), hRSize = arg(ctx, 3), vRSize = arg(ctx, 4);
    const uint32_t dmv = arg(ctx, 5), mvscale = arg(ctx, 6), fullPel = arg(ctx, 7);
    uint32_t last = 0;
    // one VDEC command: its 16-bit signed answer
    const auto vdec = [&](uint32_t command) {
        jal(rdram, ctx, runtime, 0x300698u, {dec});
        g.st32(0x10002000u, command);
        g.st32(dec + 0x828, 0);
        g.st32(dec + 0x82C, 0x30000000u);
        const uint32_t r = jal(rdram, ctx, runtime, 0x300308u, {dec});
        setReg(ctx, 6, r); // left in a2
        const uint32_t bp = g.ld32(0x10002020u);
        const uint64_t top = g.ldu64(0x10002030u);
        g.st32(dec + 0x848, static_cast<uint32_t>(top));
        g.st32(dec + 0x84C, static_cast<int64_t>(top) >= 0 ? 32u : (0 - (bp & 0x1F)) & 0x1F);
        last = r == 0 ? 1u : 0u;
        g.st32(dec + 0x12C, last);
        return static_cast<int32_t>(static_cast<int16_t>(r & 0xFFFF));
    };
    // decode_motion_vector: the predictor moved by code and residual, wrapped into range
    const auto move = [&](int32_t pred, int32_t code, uint32_t residual, uint32_t rSize) {
        const int32_t limit = static_cast<int32_t>(16u << (rSize & 31));
        setReg(ctx, 6, static_cast<uint32_t>(limit));
        if (fullPel)
            pred >>= 1;
        if (code > 0)
        {
            pred += static_cast<int32_t>((static_cast<uint32_t>(code - 1) << (rSize & 31)) + residual) + 1;
            if (!(pred < limit))
                pred -= limit * 2;
        }
        else if (code < 0)
        {
            pred = pred - 1 - static_cast<int32_t>((static_cast<uint32_t>(~code) << (rSize & 31)) + residual);
            if (pred < -limit)
                pred += limit * 2;
        }
        return fullPel ? static_cast<uint32_t>(pred) << 1 : static_cast<uint32_t>(pred);
    };

    int32_t code = vdec(0x38000000u);
    uint32_t residual = hRSize != 0 && code != 0 ? jal(rdram, ctx, runtime, 0x300488u, {dec, hRSize}) : 0;
    g.st32(pmv, move(static_cast<int32_t>(g.ld32(pmv)), code, residual, hRSize));
    if (dmv)
        g.st32(dmvector, static_cast<uint32_t>(vdec(0x3C000000u)));

    code = vdec(0x38000000u);
    residual = vRSize != 0 && code != 0 ? jal(rdram, ctx, runtime, 0x300488u, {dec, vRSize}) : 0;
    if (mvscale)
        g.st32(pmv + 4, static_cast<uint32_t>(static_cast<int32_t>(g.ld32(pmv + 4)) >> 1));
    const int32_t pred = static_cast<int32_t>(g.ld32(pmv + 4));
    setReg(ctx, 7, pmv + 4); // left in a3
    g.st32(pmv + 4, move(pred, code, residual, vRSize));
    if (mvscale)
        g.st32(pmv + 4, g.ld32(pmv + 4) << 1);
    if (dmv)
    {
        g.st32(dmvector + 4, static_cast<uint32_t>(vdec(0x3C000000u)));
        ret(ctx, last);
        return;
    }
    ret(ctx, g.ld32(pmv + 4));
}
