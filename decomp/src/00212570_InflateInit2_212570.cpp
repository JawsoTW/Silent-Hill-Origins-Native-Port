// 0x212570 InflateInit2(strm, windowBits, version, size): zlib inflateInit2_. A version not starting with '1' or a
// stream size other than 0x48 is -6 (Z_VERSION_ERROR), no stream -2. Missing zalloc / zfree get the defaults
// 0x2149B0 / 0x2149D0 (opaque 0 with the default zalloc). The 0x2540-byte state comes from zalloc(opaque, 1, ..)
// (none: -4). A negative windowBits means raw inflate (wrap 0), else wrap = bits / 16 + 1 with bits below 48 cut
// to the low 4; bits outside 8..15 free the state again and return -2. Then inflateReset (inlined): totals, msg,
// adler 1, the state's mode / flags cleared, dmax 0x8000, the code pointers at state + 0x53C. Returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x212570, InflateInit2, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t strm = arg(ctx, 0), version = arg(ctx, 2), size = arg(ctx, 3);
    int32_t bits = static_cast<int32_t>(arg(ctx, 1));
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t versionError = static_cast<uint32_t>(-6), streamError = static_cast<uint32_t>(-2);
    if (version == 0 || static_cast<int8_t>(g.ld8(version)) != '1' || size != 0x48u)
        return ret(ctx, versionError);
    if (strm == 0)
        return ret(ctx, streamError);

    g.st32(strm + 0x20u, 0u); // msg
    if (g.ld32(strm + 0x28u) == 0)
    {
        g.st32(strm + 0x30u, 0u);
        g.st32(strm + 0x28u, 0x2149B0u); // zcalloc
    }
    if (g.ld32(strm + 0x2Cu) == 0)
        g.st32(strm + 0x2Cu, 0x2149D0u); // zcfree
    const uint32_t zalloc = g.ld32(strm + 0x28u);
    setReg(ctx, 2, zalloc);
    const uint32_t state = call(rdram, ctx, runtime, zalloc, {g.ld32(strm + 0x30u), 1u, 0x2540u});
    if (state == 0)
        return ret(ctx, static_cast<uint32_t>(-4)); // Z_MEM_ERROR
    g.st32(strm + 0x24u, state);
    if (bits < 0)
    {
        g.st32(state + 8u, 0u);
        bits = -bits;
    }
    else
    {
        g.st32(state + 8u, static_cast<uint32_t>((bits >> 4) + 1));
        if (!(47 < bits))
            bits &= 15;
    }
    if (static_cast<uint32_t>(bits - 8) >= 8u)
    {
        const uint32_t zfree = g.ld32(strm + 0x2Cu);
        setReg(ctx, 2, zfree);
        call(rdram, ctx, runtime, zfree, {g.ld32(strm + 0x30u), state});
        g.st32(strm + 0x24u, 0u);
        return ret(ctx, streamError);
    }
    g.st32(state + 0x2Cu, static_cast<uint32_t>(bits));
    g.st32(state + 0x3Cu, 0u); // window

    // inflateReset
    const uint32_t s = g.ld32(strm + 0x24u);
    if (s == 0)
        return ret(ctx, streamError);
    g.st64(s + 0x20u, 0u);
    g.st64(strm + 0x38u, 1u); // adler
    g.st64(strm + 0x18u, 0u); // total_out
    g.st64(strm + 8u, 0u);    // total_in
    g.st32(strm + 0x20u, 0u);
    const uint32_t codes = s + 0x53Cu;
    g.st32(s + 0x58u, codes);
    g.st32(s + 0x14u, 0x8000u);
    g.st32(s, 0u);
    g.st32(s + 4u, 0u);
    g.st32(s + 0xCu, 0u);
    g.st32(s + 0x28u, 0u);
    g.st32(s + 0x30u, 0u);
    g.st32(s + 0x34u, 0u);
    g.st32(s + 0x38u, 0u);
    g.st64(s + 0x40u, 0u);
    g.st32(s + 0x48u, 0u);
    g.st32(s + 0x78u, codes);
    g.st32(s + 0x5Cu, codes);
    ret(ctx, 0u);
}
