// 0x1EA3B0 BakeColourFrames(obj): samples an effect track's colour / size channels into 0x20-byte records and
// merges repeats. obj+0x14 = (0x1E3B80(track, 4) != 0), +0x10 / +0x18 / +0x1C = 0x1E3B80 of channels 7, 0x14,
// 0x13 (the last two at least 1), +0x28 = +0x18 * +0x1C, +0x24 = 1 / +0x1C, +0x20 = 1 / +0x18. obj+0x2C grows to
// the largest key count (0x1E3B20) of channels 0x19, 0x1A, 0x1B, 0x17, 0xF, 0x1C, 0x1D, 0x18, 0x12, 0x16, 0x11,
// 0x10; the allocator [0x24CB50()]+0 gives obj+0x34 (count * 4: one record pointer per frame) and obj+0x30
// (count * 0x20, cleared). Record r: rgb bytes = channels 0x19..0x1B * 255, alpha byte = (1 - 0x17) * 255, +4 =
// 0x18, +8 / +0xC = 0xF / 2 * 0x1C / 0x1D, +0x10..+0x1C = 0x12, 0x16, 0x11, 0x10 (each channel's value r, or its
// last). Then records equal (0x312364, 32 bytes) to the last kept one are dropped: obj+0x34[r] points at the kept
// copy; when fewer remain, they move to a new block (0x1D7F70 copy, pointers rebased) and the old one is freed
// through allocator+4. 0x120-byte frame: ra at +0xC0, s3..s0 at +0xD0..+0x100, f20 at +0x110, pairs at +0..+0xBF.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1EA3B0, BakeColourFrames, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x120);
    const uint32_t sp = f.at(0);
    uint64_t s[8];
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 4; ++i)
    {
        g.st64(f.at(0x100u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x108u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0xC0u), reg64(ctx, 31));
    g.stf(f.at(0x110u), ctx->f[20]);
    const auto track = [&]() { return g.ld32(obj + 4u); };
    const auto result = [&]() { return static_cast<uint32_t>(reg64(ctx, 2)); };

    call(rdram, ctx, runtime, 0x1E3B80u, {track(), 4u});
    const uint32_t has4 = result() != 0 ? 1u : 0u;
    call(rdram, ctx, runtime, 0x1E3B80u, {track(), 7u});
    g.st32(obj + 0x14u, has4);
    const uint32_t c7 = result();
    call(rdram, ctx, runtime, 0x1E3B80u, {track(), 0x14u});
    g.st32(obj + 0x10u, c7);
    const uint32_t c14 = result();
    call(rdram, ctx, runtime, 0x1E3B80u, {track(), 0x13u});
    g.st32(obj + 0x18u, c14);
    g.st32(obj + 0x1Cu, result());
    if (!(static_cast<int32_t>(g.ld32(obj + 0x18u)) > 0))
        g.st32(obj + 0x18u, 1u);
    if (!(static_cast<int32_t>(g.ld32(obj + 0x1Cu)) > 0))
        g.st32(obj + 0x1Cu, 1u);
    const int32_t cols = static_cast<int32_t>(g.ld32(obj + 0x1Cu)), rows = static_cast<int32_t>(g.ld32(obj + 0x18u));
    const float one = fbits(0x3F800000u);
    g.st32(obj + 0x28u, static_cast<uint32_t>(rows) * static_cast<uint32_t>(cols));
    g.stf(obj + 0x24u, div_s(one, cvtsw(cols)));
    g.stf(obj + 0x20u, div_s(one, cvtsw(rows)));

    static constexpr uint32_t kChannels[12] = {0x19u, 0x1Au, 0x1Bu, 0x17u, 0xFu, 0x1Cu, 0x1Du, 0x18u, 0x12u, 0x16u, 0x11u, 0x10u};
    call(rdram, ctx, runtime, 0x1E3B20u, {track(), kChannels[0]});
    for (int k = 1; k < 12; ++k)
    {
        int32_t most = static_cast<int32_t>(g.ld32(obj + 0x2Cu));
        const int32_t n = static_cast<int32_t>(result());
        if (!(n < most))
            most = n;
        g.st32(obj + 0x2Cu, static_cast<uint32_t>(most));
        setReg(ctx, 6, static_cast<uint32_t>(most));
        call(rdram, ctx, runtime, 0x1E3B20u, {track(), kChannels[k]});
    }
    const uint32_t before = g.ld32(obj + 0x2Cu);
    int32_t count = static_cast<int32_t>(result());
    if (count < static_cast<int32_t>(before))
        count = static_cast<int32_t>(before);
    const uint32_t bytes = static_cast<uint32_t>(count) << 5;
    g.st32(obj + 0x2Cu, static_cast<uint32_t>(count));
    const auto allocator = [&](uint32_t slot) {
        const uint32_t fn = g.ld32(result() + slot);
        setReg(ctx, 2, fn);
        return fn;
    };
    call(rdram, ctx, runtime, 0x24CB50u, {before});
    uint32_t fn = allocator(0);
    call(rdram, ctx, runtime, fn, {g.ld32(obj + 0x2Cu) << 2, 0u});
    g.st32(obj + 0x34u, result());
    call(rdram, ctx, runtime, 0x24CB50u, {});
    fn = allocator(0);
    call(rdram, ctx, runtime, fn, {bytes, 0u});
    const uint32_t block = result();
    g.st32(obj + 0x30u, block);
    call(rdram, ctx, runtime, 0x3124F4u, {block, 0u, bytes});
    for (uint32_t k = 0; k < 12u; ++k)
        call(rdram, ctx, runtime, 0x1E3B98u, {track(), kChannels[k], sp + 0x10u * k});

    const float k255 = fbits(0x437F0000u), half = fbits(0x3F000000u);
    const auto value = [&](uint32_t k, int32_t r) {
        const uint32_t pair = sp + 0x10u * k;
        const int32_t n = static_cast<int32_t>(g.ld32(pair + 4u));
        const uint32_t data = g.ld32(pair);
        return (r >= 0 && r < n) ? g.ldf((static_cast<uint32_t>(r) << 2) + data) : g.ldf((static_cast<uint32_t>(n) << 2) + data - 4u);
    };
    if (static_cast<int32_t>(g.ld32(obj + 0x2Cu)) > 0)
    {
        int32_t r = 0;
        uint32_t rec = 0;
        do
        {
            const uint32_t off = static_cast<uint32_t>(r) << 5;
            const auto R = [&]() { return off + g.ld32(obj + 0x30u); };
            rec = R();
            g.st8(rec, static_cast<uint8_t>(cvtws(mul_s(value(0, r), k255))));
            rec = R();
            g.st8(rec + 1u, static_cast<uint8_t>(cvtws(mul_s(value(1, r), k255))));
            rec = R();
            g.st8(rec + 2u, static_cast<uint8_t>(cvtws(mul_s(value(2, r), k255))));
            rec = R();
            g.st8(rec + 3u, static_cast<uint8_t>(cvtws(mul_s(sub_s(one, value(3, r)), k255))));
            rec = R();
            g.stf(rec + 4u, value(7, r));
            rec = R();
            g.stf(rec + 8u, mul_s(mul_s(value(4, r), half), value(5, r)));
            rec = R();
            g.stf(rec + 0xCu, mul_s(mul_s(value(4, r), half), value(6, r)));
            rec = R();
            g.stf(rec + 0x10u, value(8, r));
            rec = R();
            g.stf(rec + 0x14u, value(9, r));
            rec = R();
            g.stf(rec + 0x18u, value(10, r));
            rec = R();
            g.stf(rec + 0x1Cu, value(11, r));
            ++r;
        } while (r < static_cast<int32_t>(g.ld32(obj + 0x2Cu)));
        setReg(ctx, 5, rec);
        setReg(ctx, 6, static_cast<uint32_t>(r) << 5);
    }

    // merge runs of equal records
    int32_t kept = 0, r = 1;
    g.st32(g.ld32(obj + 0x34u), g.ld32(obj + 0x30u));
    setReg(ctx, 4, g.ld32(obj + 0x34u));
    while (r < static_cast<int32_t>(g.ld32(obj + 0x2Cu)))
    {
        const uint32_t base = g.ld32(obj + 0x30u);
        call(rdram, ctx, runtime, 0x312364u, {base + (static_cast<uint32_t>(r) << 5), base + (static_cast<uint32_t>(kept) << 5), 0x20u});
        if (reg64(ctx, 2) != 0)
        {
            ++kept;
            const uint32_t from = (static_cast<uint32_t>(r) << 5) + g.ld32(obj + 0x30u);
            const uint32_t to = (static_cast<uint32_t>(kept) << 5) + g.ld32(obj + 0x30u);
            uint64_t w[4];
            for (uint32_t k = 0; k < 4u; ++k)
                w[k] = g.ldu64(from + 8u * k);
            for (uint32_t k = 0; k < 4u; ++k)
                g.st64(to + 8u * k, w[k]);
            setReg64(ctx, 6, w[2]);
            setReg64(ctx, 7, w[3]);
        }
        const uint32_t index = g.ld32(obj + 0x34u);
        setReg(ctx, 5, index);
        setReg(ctx, 4, (static_cast<uint32_t>(r) << 2) + index);
        g.st32((static_cast<uint32_t>(r) << 2) + index, g.ld32(obj + 0x30u) + (static_cast<uint32_t>(kept) << 5));
        ++r;
    }
    const int32_t total = static_cast<int32_t>(g.ld32(obj + 0x2Cu));
    if (total == kept + 1)
    {
        setReg(ctx, 2, static_cast<uint32_t>(total));
    }
    else
    {
        const uint32_t size = static_cast<uint32_t>(kept + 1) << 5;
        const uint32_t old = g.ld32(obj + 0x30u);
        call(rdram, ctx, runtime, 0x24CB50u, {});
        fn = allocator(0);
        call(rdram, ctx, runtime, fn, {size, 0u});
        const uint32_t fresh = result();
        g.st32(obj + 0x30u, fresh);
        call(rdram, ctx, runtime, 0x1D7F70u, {fresh, old, size});
        if (static_cast<int32_t>(g.ld32(obj + 0x2Cu)) > 0)
        {
            int32_t i = 0;
            do
            {
                const uint32_t slot = (static_cast<uint32_t>(i) << 2) + g.ld32(obj + 0x34u);
                const uint32_t moved = g.ld32(obj + 0x30u) + (g.ld32(slot) - old);
                g.st32(slot, moved);
                setReg(ctx, 4, moved);
                setReg(ctx, 5, g.ld32(obj + 0x34u));
                ++i;
            } while (i < static_cast<int32_t>(g.ld32(obj + 0x2Cu)));
        }
        call(rdram, ctx, runtime, 0x24CB50u, {});
        fn = allocator(4);
        call(rdram, ctx, runtime, fn, {old});
    }
    for (int i = 0; i < 4; ++i) // s0..s3 come back from their frame slots, as lq reloads them
    {
        s[2 * i] = g.ldu64(f.at(0x100u - 0x10u * i));
        s[2 * i + 1] = g.ldu64(f.at(0x108u - 0x10u * i));
    }
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, g.ldu64(f.at(0xC0u)));
    ctx->f[20] = g.ldf(f.at(0x110u));
    retVoid(ctx);
}
