// 0x181AA8 BuildTileUploadPacket(fmt, packet, src, stride, height, width in t0 / t1): writes a DMA packet at
// packet (made uncached: | 0x20000000) of 0x10-byte tags: a header (PackBits64 0x181D48, PackWords16 0x181D98, the
// texture registers from fmt: InitHeader50 0x181DE8 with base (fmt & 0x1FF) << 5, width bits 16..21, format bits
// 24..29; InitHeader52 0x181E48 16 x 16), then for every 16 x 16 tile (height / 16 rows, width / 16 columns) its
// position (InitHeader51 0x181E18 / InitHeader83 0x181E80), an image tag (end flag on the last tile) and a reference
// to src (src += stride per tile); then the closing tag; returns what the last call returned
#include "ps2x_decomp.h"

PS2X_DECOMP(0x181AA8, BuildTileUploadPacket, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xB0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    uint32_t out = (static_cast<uint32_t>(reg64(ctx, 5)) & 0x0FFFFFFFu) | 0x20000000u;
    const uint64_t fmt = reg64(ctx, 4);
    uint32_t src = arg(ctx, 2);
    const uint32_t stride = arg(ctx, 3);
    const int32_t rows = static_cast<int32_t>(reg(ctx, 8)) >> 4;
    const int32_t cols = static_cast<int32_t>(reg(ctx, 9)) >> 4;
    // the packers take their fields in a0..t3; each call sets only the registers the game sets
    auto setRegs = [&](std::initializer_list<uint64_t> v) {
        static const int kReg[] = {4, 5, 6, 7, 8, 9, 10, 11};
        int i = 0;
        for (uint64_t x : v)
            setReg64(ctx, kReg[i++], x);
    };
    auto s64 = [](uint32_t x) { return static_cast<uint64_t>(sext(x)); };
    setRegs({s64(out), 0, 0, 0, 1, 0, 3});
    call(rdram, ctx, runtime, 0x181D48u);
    out += 0x10;
    setRegs({s64(out), 0xE, 1, 0, 0, 0, 0, 2});
    call(rdram, ctx, runtime, 0x181D98u);
    out += 0x10;
    setRegs({s64(out), static_cast<uint64_t>(sext(static_cast<uint32_t>(fmt & 0x1FF) << 5)), (fmt >> 16) & 0x3F, (fmt >> 24) & 0x3F});
    call(rdram, ctx, runtime, 0x181DE8u);
    out += 0x10;
    setRegs({s64(out), 0x10, 0x10});
    call(rdram, ctx, runtime, 0x181E48u);
    out += 0x10;
    for (int32_t row = 0; row < rows; ++row)
    {
        for (int32_t col = 0; col < cols; ++col)
        {
            const uint64_t last = (row == rows - 1 && col == cols - 1) ? 1u : 0u;
            setRegs({s64(out), 0, 0, 0, 1, 0, 4});
            call(rdram, ctx, runtime, 0x181D48u);
            out += 0x10;
            setRegs({s64(out), 0xE, 1, 0, 0, 0, 0, 2});
            call(rdram, ctx, runtime, 0x181D98u);
            out += 0x10;
            setRegs({s64(out), 0, s64(static_cast<uint32_t>(row) << 4), s64(static_cast<uint32_t>(col) << 4)});
            call(rdram, ctx, runtime, 0x181E18u);
            out += 0x10;
            setRegs({s64(out), 0});
            call(rdram, ctx, runtime, 0x181E80u);
            out += 0x10;
            setRegs({s64(out), 0, 0, 2, 0, 0, last, 0x40});
            call(rdram, ctx, runtime, 0x181D98u);
            out += 0x10;
            setRegs({s64(out), 0, src & 0x0FFFFFFFu, 0, 3, 0, 0x40});
            call(rdram, ctx, runtime, 0x181D48u);
            src += stride;
            out += 0x10;
        }
    }
    setRegs({s64(out), 0, 0, 1, 7, 0, 0});
    call(rdram, ctx, runtime, 0x181D48u);
    retVoid(ctx);
}
