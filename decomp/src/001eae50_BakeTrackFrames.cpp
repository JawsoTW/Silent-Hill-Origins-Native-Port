// 0x1EAE50 BakeTrackFrames(obj): samples an effect track (obj+4) into per-frame 0x44-byte records.
// obj+0x1C = 0x1E3B20(track, 6) (channel 6's key count); obj+0x20 = the first key of channel 6 (the curve at
// track + track+0x20: +0 count, +8 floats, index clamped to the last) whose value is above 0.001. obj+0x10 grows to
// the largest key count of channels 5, 0xC, 0xD, 3, 4, 0xA, 0xB, 0xE, 0xF, 8, 9, 6, 7. Through the allocator
// [0x24CB50()]+0: obj+0x18 = alloc(count * 4, 0), obj+0x14 = alloc(count * 0x44, 0), cleared (0x3124F4). The 13
// channels' (data, count) pairs come from 0x1E3B98(track, channel, sp + 0x10 * k); record r gets each channel's
// value r (or its last) at +0, 4, 8, 0xC (channel 3, after a first write of 0xD), 0x14, 0x18, 0x1C, 0x20, 0x2C,
// 0x30, 0x24, 0x28 (channel 4 is read but unused). Type 3 with obj+0x2C set scales +0x24 / +0x28 by obj+0x30.
// +0x34 = the first channel-6 key from r on above 0.001, or -1 when there is none. obj+0x24 = count / 24.
// 0x190-byte frame: ra at +0xF0, fp +0x100, s7..s0 at +0x110..+0x180, the pairs at +0..+0xCF, pointers +0xD0..+0xE0.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1EAE50, BakeTrackFrames, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x190);
    const uint32_t sp = f.at(0);
    uint64_t s[16], fpSave[2];
    std::memcpy(s, &ctx->r[16], sizeof s);
    std::memcpy(fpSave, &ctx->r[30], sizeof fpSave);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x180u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x188u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x100u), fpSave[0]);
    g.st64(f.at(0x108u), fpSave[1]);
    g.st64(f.at(0xF0u), reg64(ctx, 31));
    const float threshold = fbits(0x3A83126Fu);
    // value of channel 6's curve at key j (clamped to the last key); also leaves a2 / a1 as the loop does
    const auto curve6 = [&](uint32_t track, int32_t j, uint32_t &data) {
        const uint32_t c = track + g.ld32(track + 0x20u);
        data = c + 8u;
        const int32_t n = static_cast<int32_t>(g.ld32(c));
        if (j < 0 || !(j < n))
            j = n - 1;
        return g.ldf(data + (static_cast<uint32_t>(j) << 2));
    };

    call(rdram, ctx, runtime, 0x1E3B20u, {g.ld32(obj + 4u), 6u});
    const uint64_t keys6wide = reg64(ctx, 2);
    const uint32_t keys6 = static_cast<uint32_t>(keys6wide);
    for (uint32_t o = 0; o < 5u; ++o)
        g.st32(f.at(0xD0u + 4u * o), f.at(0x80u + 0x10u * o));
    g.st32(obj + 0x1Cu, keys6);
    g.st32(obj + 0x20u, 0);
    if (keys6 != 0)
    {
        uint32_t track, data;
        while (true)
        {
            track = g.ld32(obj + 4u);
            const int32_t i = static_cast<int32_t>(g.ld32(obj + 0x20u));
            if (lt_s(threshold, curve6(track, i, data)))
                break;
            g.st32(obj + 0x20u, static_cast<uint32_t>(i + 1));
            if (!(static_cast<uint32_t>(i + 1) < keys6))
                break;
        }
        setReg(ctx, 6, data);
        setReg(ctx, 7, track);
        setReg64(ctx, 8, keys6wide);
    }
    static constexpr uint32_t kChannels[13] = {5u, 0xCu, 0xDu, 3u, 4u, 0xAu, 0xBu, 0xEu, 0xFu, 8u, 9u, 6u, 7u};
    call(rdram, ctx, runtime, 0x1E3B20u, {g.ld32(obj + 4u), kChannels[0]});
    for (int k = 1; k < 13; ++k)
    {
        int32_t most = static_cast<int32_t>(g.ld32(obj + 0x10u));
        const int32_t n = static_cast<int32_t>(static_cast<uint32_t>(reg64(ctx, 2)));
        if (!(n < most))
            most = n;
        g.st32(obj + 0x10u, static_cast<uint32_t>(most));
        setReg(ctx, 6, static_cast<uint32_t>(most));
        call(rdram, ctx, runtime, 0x1E3B20u, {g.ld32(obj + 4u), kChannels[k]});
    }
    const uint32_t before = g.ld32(obj + 0x10u);
    int32_t count = static_cast<int32_t>(static_cast<uint32_t>(reg64(ctx, 2)));
    if (count < static_cast<int32_t>(before))
        count = static_cast<int32_t>(before);
    const uint32_t bytes = static_cast<uint32_t>(count) * 0x44u;
    g.st32(obj + 0x10u, static_cast<uint32_t>(count));
    call(rdram, ctx, runtime, 0x24CB50u, {before});
    uint32_t fn = g.ld32(static_cast<uint32_t>(reg64(ctx, 2)));
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {g.ld32(obj + 0x10u) << 2, 0u});
    g.st32(obj + 0x18u, static_cast<uint32_t>(reg64(ctx, 2)));
    call(rdram, ctx, runtime, 0x24CB50u, {});
    fn = g.ld32(static_cast<uint32_t>(reg64(ctx, 2)));
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {bytes, 0u});
    const uint32_t records = static_cast<uint32_t>(reg64(ctx, 2));
    g.st32(obj + 0x14u, records);
    call(rdram, ctx, runtime, 0x3124F4u, {records, 0u, bytes});
    for (uint32_t k = 0; k < 13u; ++k)
        call(rdram, ctx, runtime, 0x1E3B98u, {g.ld32(obj + 4u), kChannels[k], k < 8u ? sp + 0x10u * k : g.ld32(f.at(0xD0u + 4u * (k - 8u)))});

    // record field written from each stack pair, in order (pair 2 twice, pair 4 never)
    static constexpr uint32_t kPair[13] = {0u, 1u, 2u, 2u, 3u, 5u, 6u, 7u, 8u, 9u, 10u, 11u, 12u};
    static constexpr uint32_t kField[13] = {0u, 4u, 8u, 0xCu, 0xCu, 0x14u, 0x18u, 0x1Cu, 0x20u, 0x2Cu, 0x30u, 0x24u, 0x28u};
    int32_t r = 0;
    uint32_t rec = 0;
    if (static_cast<int32_t>(g.ld32(obj + 0x10u)) > 0)
    {
        do
        {
            rec = g.ld32(obj + 0x14u) + static_cast<uint32_t>(r) * 0x44u;
            for (uint32_t k = 0; k < 13u; ++k)
            {
                const uint32_t pair = sp + 0x10u * kPair[k];
                const int32_t n = static_cast<int32_t>(g.ld32(pair + 4u));
                const uint32_t data = g.ld32(pair);
                const float v = (r >= 0 && r < n) ? g.ldf((static_cast<uint32_t>(r) << 2) + data)
                                                  : g.ldf((static_cast<uint32_t>(n) << 2) + data - 4u);
                g.stf(rec + kField[k], v);
            }
            ++r;
        } while (r < static_cast<int32_t>(g.ld32(obj + 0x10u)));
        setReg(ctx, 6, rec);
    }

    int32_t frames = static_cast<int32_t>(g.ld32(obj + 0x10u));
    if (frames > 0)
    {
        bool first = true;
        for (int32_t i = 0; i < frames; frames = static_cast<int32_t>(g.ld32(obj + 0x10u)))
        {
            if (g.ld32(obj) == 3u && g.ld32(obj + 0x2Cu) != 0)
            {
                const uint32_t e = static_cast<uint32_t>(i) * 0x44u;
                g.stf(g.ld32(obj + 0x14u) + e + 0x24u,
                      mul_s(g.ldf(g.ld32(obj + 0x14u) + e + 0x24u), cvtsw(static_cast<int32_t>(g.ld32(obj + 0x30u)))));
                g.stf(g.ld32(obj + 0x14u) + e + 0x28u,
                      mul_s(g.ldf(g.ld32(obj + 0x14u) + e + 0x28u), cvtsw(static_cast<int32_t>(g.ld32(obj + 0x30u)))));
            }
            if (!first)
                setReg(ctx, 8, static_cast<uint32_t>(i));
            first = false;
            call(rdram, ctx, runtime, 0x1E3B20u, {g.ld32(obj + 4u), 6u});
            const int32_t keys = static_cast<int32_t>(static_cast<uint32_t>(reg64(ctx, 2)));
            const uint64_t keys64 = reg64(ctx, 2);
            const uint32_t e = static_cast<uint32_t>(i) * 0x44u;
            g.st32(g.ld32(obj + 0x14u) + e + 0x34u, static_cast<uint32_t>(i));
            if (static_cast<int32_t>(g.ld32(g.ld32(obj + 0x14u) + e + 0x34u)) < keys)
            {
                setReg(ctx, 6, e);
                while (true)
                {
                    const uint32_t track = g.ld32(obj + 4u);
                    const uint32_t at = e + g.ld32(obj + 0x14u);
                    uint32_t data;
                    if (lt_s(threshold, curve6(track, static_cast<int32_t>(g.ld32(at + 0x34u)), data)))
                        break;
                    g.st32(e + g.ld32(obj + 0x14u) + 0x34u, g.ld32(e + g.ld32(obj + 0x14u) + 0x34u) + 1u);
                    if (!(static_cast<int32_t>(g.ld32(e + g.ld32(obj + 0x14u) + 0x34u)) < keys))
                        break;
                }
            }
            const uint32_t at = g.ld32(obj + 0x14u) + e;
            if (static_cast<int32_t>(g.ld32(at + 0x34u)) == keys)
                g.st32(at + 0x34u, 0xFFFFFFFFu);
            setReg64(ctx, 7, keys64);
            ++i;
            if (!(i < static_cast<int32_t>(g.ld32(obj + 0x10u))))
                break;
        }
        frames = static_cast<int32_t>(g.ld32(obj + 0x10u));
        setReg(ctx, 2, 0);
    }
    else
        setReg(ctx, 2, static_cast<uint32_t>(frames));
    ctx->f[0] = mul_s(cvtsw(frames), fbits(0x3D2AAAABu));
    g.stf(obj + 0x24u, ctx->f[0]);
    std::memcpy(&ctx->r[16], s, sizeof s);
    std::memcpy(&ctx->r[30], fpSave, sizeof fpSave);
    setReg64(ctx, 31, g.ldu64(f.at(0xF0u)));
    retVoid(ctx);
}
