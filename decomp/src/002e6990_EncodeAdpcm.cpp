// 0x2E6990 EncodeAdpcm(samples, size, out, channels, channel): encodes one channel of interleaved 16-bit samples
// (size bytes; channels and channel as signed bytes) into 8-byte ADPCM frames of 14 samples, the counterpart of
// DecodeAdpcm 0x2E6F28 (filter pairs at 0x685400). The first two samples are the history and are not encoded.
// Pass 1 picks each frame's filter: the one with the smallest peak |x - c1 * prev1 - c2 * prev2| over the frame's
// 14 samples (zero padded; ties go to the later filter; 0xFF when none is under the float maximum at 0x6B3CC0), in a
// buffer from CallAllocHook 0x2DC1D8(frames, 0x10806). Pass 2 encodes: residues scaled by gp-0x7D44, the peak made
// a whole number, clamped and then (as the game's clamp works out) always 0x8000 unless it was over 0x7FFF, the
// shift found from it (0 for 0x8000), header = filter << 4 | shift; each sample with the error feedback, scaled by
// 2^(12 - shift) (0x1F6B40) and rounded to the top four bits, and stored as 0x7FFF or 0x8000 only (the same
// clamp), high nibble first. The filter buffer is freed (0x2DC200). Samples are taken as x / 32768. Returns the
// frames' size (frames * 8); a channel count of 0 stops the game (break 7). f0 as the free call leaves it.
// 0x1A0-byte frame: samples +0, residues +0x40, the frame +0x80, locals +0x90..+0xB4, t2 / t3 kept +0xC0 / +0xD0,
// ra +0xE0, fp +0xF0, s7..s0 +0x100..+0x170, f20-f23 +0x180..+0x198.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x2E6990, EncodeAdpcm, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t samples = reg(ctx, 4), out = reg(ctx, 6);
    const int32_t channels = static_cast<int8_t>(reg(ctx, 7) & 0xFFu), channel = static_cast<int8_t>(reg(ctx, 8) & 0xFFu);
    setReg(ctx, 7, reg(ctx, 7) << 24); // (a3 / t0 as the game leaves them: a3 still shifted up)
    setReg(ctx, 8, static_cast<uint32_t>(channel));
    const uint32_t total = (reg(ctx, 5) >> 1) / static_cast<uint32_t>(channels); // s7
    Frame f(ctx, 0x1A0);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    g.st32(sp + 0x90u, samples);
    const int slotOf[9] = {0x170, 0x160, 0x150, 0x140, 0x130, 0x120, 0x110, 0x100, 0xF0}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0xE0u, ra);
    for (int i = 0; i < 4; ++i)
        g.stf(sp + 0x180u + static_cast<uint32_t>(i) * 8u, ctx->f[20 + i]);
    g.st32(sp + 0x94u, static_cast<uint32_t>(channel));
    g.st32(sp + 0x9Cu, out);
    constexpr uint32_t kFilters = 0x685400u;
    const float kSample = fbits(0x38000000u); // 1 / 32768
    const auto keep = [&](int r, uint32_t at) { // sq
        uint64_t v[2];
        std::memcpy(v, &ctx->r[r], sizeof v);
        g.st64(at, v[0]);
        g.st64(at + 8u, v[1]);
    };
    const auto restore = [&](int r, uint32_t at) { // lq
        const uint64_t v[2] = {g.ld64(at), g.ld64(at + 8u)};
        std::memcpy(&ctx->r[r], v, sizeof v);
    };
    const auto memset0 = [&]() {
        setReg(ctx, 4, sp);
        setReg(ctx, 5, 0);
        setReg(ctx, 6, 0x38);
        call(rdram, ctx, runtime, 0x3124F4u);
    };

    const uint32_t frames = (total + 13u) / 14u;
    g.st32(sp + 0xA0u, frames);
    setReg(ctx, 4, frames);
    setReg(ctx, 5, 0x10806u);
    call(rdram, ctx, runtime, 0x2DC1D8u);
    const uint32_t choices = reg(ctx, 2);
    g.st32(sp + 0x98u, choices);
    const uint32_t stride = static_cast<uint32_t>(channels) * 2u;
    const auto sampleAt = [&](uint32_t at) { return mul_s(cvtsw(static_cast<int16_t>(g.ld16(at))), kSample); };

    // pass 1: a filter for each frame
    uint32_t at = samples + static_cast<uint32_t>(channel) * 2u; // s3
    float older = sampleAt(at);                                  // f23
    at += stride;
    float last = sampleAt(at); // f22
    at += stride;
    uint32_t left = total - 2u; // s5
    if (frames != 0)
    {
        g.st32(sp + 0xB4u, stride);
        for (uint32_t frame = 0; frame < frames; ++frame)
        {
            const uint32_t count = 13u < left ? 14u : left; // s4
            memset0();
            left -= count;
            const uint32_t choice = g.ld32(sp + 0x98u) + frame; // s6
            for (uint32_t i = 0; i < count; ++i)
            {
                setReg(ctx, 5, g.ld32(sp + 0xB4u));
                const float x = sampleAt(at);
                at += reg(ctx, 5);
                g.stf(sp + i * 4u, x);
                setReg(ctx, 4, sp + (i + 1u) * 4u);
            }
            float best = g.ldf(0x6B3CC0u); // f6
            uint32_t pick = 0xFFFFFFFFu;    // a2
            float p2 = older, p1 = last;    // f21, f20
            for (uint32_t k = 0; k < 8; ++k)
            {
                const float c1 = g.ldf(kFilters + k * 8u), c2 = g.ldf(kFilters + k * 8u + 4u);
                float peak = 0.0f; // f3
                p2 = older;
                p1 = last;
                for (uint32_t i = 0; i < 14; ++i)
                {
                    const float x = g.ldf(sp + i * 4u);
                    const float r = abs_s(sub_s(x, add_s(mul_s(c1, p1), mul_s(c2, p2))));
                    p2 = p1;
                    p1 = x;
                    if (le_s(peak, r))
                        peak = r;
                }
                if (le_s(peak, best))
                {
                    best = peak;
                    pick = k;
                }
            }
            setReg(ctx, 3, sp + 14u * 4u);
            setReg(ctx, 4, 8);
            setReg(ctx, 5, 8);
            setReg(ctx, 6, pick);
            setReg(ctx, 7, kFilters);
            setReg(ctx, 8, kFilters + 4u);
            g.st8(choice, pick & 0xFFu);
            older = p2;
            last = p1;
        }
    }

    // pass 2: encode
    const uint32_t channelAt = g.ld32(sp + 0x94u);
    setReg(ctx, 5, channelAt);
    setReg(ctx, 6, g.ld32(sp + 0x90u));
    at = g.ld32(sp + 0x90u) + channelAt * 2u;
    left = total - 2u;
    float error1 = 0.0f, error2 = 0.0f; // f22, f23
    setReg(ctx, 4, static_cast<uint32_t>(static_cast<int16_t>(g.ld16(at))));
    float p2 = sampleAt(at); // f21
    at += stride;
    g.st32(sp + 0xB4u, stride);
    float p1 = sampleAt(at); // f20
    at += stride;
    g.st32(sp + 0xA8u, g.ld32(sp + 0xA0u) * 8u);
    if (g.ld32(sp + 0xA0u) != 0)
    {
        g.st32(sp + 0xACu, sp + 0x40u);
        setReg(ctx, 11, 0x7FFF); // t3
        g.st32(sp + 0xB0u, sp + 0x81u);
        for (uint32_t frame = 0; frame < g.ld32(sp + 0xA0u);)
        {
            const uint32_t count = 13u < left ? 14u : left; // s4
            keep(11, sp + 0xD0u);
            memset0();
            const uint32_t next = frame + 1u; // fp
            left -= count;
            const uint32_t choice = g.ld32(sp + 0x98u) + frame; // s6
            g.st32(sp + 0xA4u, g.ld32(sp + 0x9Cu) + 8u);
            restore(11, sp + 0xD0u);
            for (uint32_t i = 0; i < count; ++i)
            {
                setReg(ctx, 5, g.ld32(sp + 0xB4u));
                const float x = sampleAt(at);
                at += reg(ctx, 5);
                g.stf(sp + i * 4u, x);
                setReg(ctx, 4, sp + (i + 1u) * 4u);
            }
            // the residues and their peak
            const float scale = g.ldf(reg(ctx, 28) - 0x7D44u);
            float peak = 0.0f; // f6
            const uint32_t residues = g.ld32(sp + 0xACu);
            for (uint32_t i = 0; i < 14; ++i)
            {
                const uint32_t k = g.ld8(choice);
                const float x = g.ldf(sp + i * 4u);
                const float c2 = g.ldf(kFilters + 4u + k * 8u), c1 = g.ldf(kFilters + k * 8u);
                const float r = mul_s(sub_s(x, add_s(mul_s(c1, p1), mul_s(c2, p2))), scale);
                p2 = p1;
                p1 = x;
                g.stf(residues + i * 4u, r);
                if (lt_s(peak, abs_s(r)))
                    peak = abs_s(r);
            }
            setReg(ctx, 6, choice);
            setReg(ctx, 7, kFilters);
            setReg(ctx, 8, kFilters + 4u);
            int32_t top = cvtws(peak);
            const int32_t limit = static_cast<int32_t>(reg64(ctx, 11));
            if (limit < top)
                top = limit;
            if (!(limit < top))
                top = 0x8000; // (always, as the game's clamp works out)
            setReg(ctx, 5, static_cast<uint32_t>(top));
            // the shift
            int32_t shift = 12; // s2
            uint32_t bit = 0x4000;
            if (((top + 0x800) & 0x4000) == 0)
            {
                --shift;
                for (;;)
                {
                    bit >>= 1;
                    if (shift < 0)
                        break;
                    if (((static_cast<uint32_t>(top) + (bit >> 3)) & bit) != 0)
                        break;
                    --shift;
                }
            }
            shift = shift < 0 ? 0 : shift < 13 ? shift : 12;
            g.st64(sp + 0x80u, 0);
            setReg(ctx, 4, 12);
            uint32_t packed = g.ld32(sp + 0xB0u); // s1
            g.st8(sp + 0x80u, ((g.ld8(choice) << 4) | static_cast<uint32_t>(shift)) & 0xFFu);
            const uint32_t down = 12u - static_cast<uint32_t>(shift); // s2
            if (count != 0)
            {
                setReg(ctx, 5, 0x680000u);
                setReg(ctx, 10, kFilters + 4u); // t2
                keep(11, sp + 0xD0u);
                setReg64(ctx, 4, 1ull << (down & 63u));
                keep(10, sp + 0xC0u);
                call(rdram, ctx, runtime, 0x1F6B40u);
                const float step = ctx->f[0]; // f3
                uint32_t residue = g.ld32(sp + 0xACu); // a3
                restore(11, sp + 0xD0u);
                setReg(ctx, 9, 0xFFFFF000u); // t1
                restore(10, sp + 0xC0u);
                setReg(ctx, 8, 0xFFFFFFF0u); // t0
                for (uint32_t i = 0; i < count; ++i)
                {
                    const uint32_t k = g.ld8(choice);
                    const float fed = sub_s(g.ldf(residue), add_s(mul_s(g.ldf(kFilters + k * 8u), error1),
                                                                  mul_s(g.ldf(kFilters + 4u + k * 8u), error2)));
                    const int32_t q = static_cast<int32_t>(static_cast<uint32_t>(cvtws(mul_s(fed, step)) + 0x800) &
                                                           0xFFFFF000u);
                    const uint32_t stored = static_cast<int32_t>(reg64(ctx, 11)) < q ? 0x7FFFu : 0x8000u; // a2
                    setReg(ctx, 5, 0x7FFF);
                    setReg(ctx, 4, i & 1u);
                    setReg(ctx, 6, stored);
                    if ((i & 1u) != 0)
                    {
                        g.st8(packed, (g.ld8(packed) | (stored >> 12)) & 0xFFu);
                        ++packed;
                    }
                    else
                        g.st8(packed, (static_cast<uint32_t>(static_cast<int32_t>(stored) >> 8) & 0xFFFFFFF0u) & 0xFFu);
                    error2 = error1;
                    error1 = sub_s(cvtsw(static_cast<int32_t>(stored) >> (down & 31u)), fed);
                    residue += 4u;
                    setReg(ctx, 7, residue);
                }
            }
            // the frame out
            uint8_t bytes[8];
            for (uint32_t b = 0; b < 8; ++b)
                bytes[b] = static_cast<uint8_t>(g.ld8(sp + 0x80u + b));
            const uint32_t to = g.ld32(sp + 0x9Cu);
            for (uint32_t b = 0; b < 8; ++b)
                g.st8(to + b, bytes[b]);
            g.st32(sp + 0x9Cu, g.ld32(sp + 0xA4u));
            frame = next;
        }
    }
    setReg(ctx, 4, g.ld32(sp + 0x98u));
    call(rdram, ctx, runtime, 0x2DC200u);
    for (int i = 0; i < 4; ++i)
        ctx->f[20 + i] = g.ldf(sp + 0x180u + static_cast<uint32_t>(i) * 8u);
    std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
    std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
    setReg64(ctx, 31, ra);
    setReg(ctx, 2, g.ld32(sp + 0xA8u));
    retVoid(ctx);
}
