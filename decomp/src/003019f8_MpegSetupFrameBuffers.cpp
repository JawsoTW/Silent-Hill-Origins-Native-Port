// 0x3019F8 MpegSetupFrameBuffers (mp) (libmpeg): the decoder (mp +0x40) gets default sequence values when it has none (+0x858 = 0); its size in
// macroblocks (+0x13C, +0x140; field pictures round the height to 32) gives width / height in pixels; nothing more when mp
// +0 / +4 already hold them; else they are stored, the buffer is reset (0x2F9C58(dec + 0x118)) and three frames of
// width * height * 1.5 bytes allocated (0x2F9C68(dec, buffer, size, 0x40): +0x10C, +0x110, +0x114); in output mode 0
// (+0x87C) their uncached addresses, in mode 1 the plain ones, go to the luma / chroma block pointers (+0x1F8 ...); every
// block gets its width, height, width / 16 and height / 16 (chroma: half height and height / 32); returns dec + 0x538
#include "decomp_d.h"

PS2X_DECOMP(0x3019F8, MpegSetupFrameBuffers, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t mp = arg(ctx, 0);
    const uint32_t dec = g.ld32(mp + 0x40);
    const uint32_t haveSeq = g.ld32(dec + 0x858);
    if (haveSeq == 0)
    {
        g.st32(dec + 0x184, 3);
        g.st32(dec + 0x18C, 1);
        g.st32(dec + 0x154, 5);
        g.st32(dec + 0x14C, 1);
        g.st32(dec + 0x150, 1);
        g.st32(dec + 0x198, 1);
    }
    g.st32(dec + 0x13C, static_cast<uint32_t>(static_cast<int32_t>(g.ld32(dec + 0x134) + 0xF) >> 4));
    uint32_t mbHeight;
    if (haveSeq != 0 && g.ld32(dec + 0x14C) == 0)
        mbHeight = static_cast<uint32_t>(static_cast<int32_t>(g.ld32(dec + 0x138) + 0x1F) >> 5) << 1;
    else
        mbHeight = static_cast<uint32_t>(static_cast<int32_t>(g.ld32(dec + 0x138) + 0xF) >> 4);
    g.st32(dec + 0x140, mbHeight);
    const uint32_t height = mbHeight << 4;
    const uint32_t width = g.ld32(dec + 0x13C) << 4;
    if (width == g.ld32(mp) && height == g.ld32(mp + 4))
    {
        ret(ctx, height);
        return;
    }
    const uint32_t buffer = dec + 0x118;
    g.st32(mp, width);
    g.st32(mp + 4, height);
    const uint32_t size = (width * (height * 0x180)) >> 8;
    jal(rdram, ctx, runtime, 0x2F9C58u, {buffer});
    const uint32_t frame0 = jal(rdram, ctx, runtime, 0x2F9C68u, {dec, buffer, size, 0x40});
    g.st32(dec + 0x10C, frame0);
    const uint32_t frame1 = jal(rdram, ctx, runtime, 0x2F9C68u, {dec, buffer, size, 0x40});
    g.st32(dec + 0x110, frame1);
    const uint32_t frame2 = jal(rdram, ctx, runtime, 0x2F9C68u, {dec, buffer, size, 0x40});
    g.st32(dec + 0x114, frame2);
    const uint32_t mode = g.ld32(dec + 0x87C);
    auto chromaOffset = [&](int32_t pixels) {
        return static_cast<uint32_t>((pixels > -1 ? pixels : pixels + 0x1FF) >> 9) * 0x180u;
    };
    if (mode == 0 || mode == 1)
    {
        uint32_t a = g.ld32(dec + 0x10C), b = g.ld32(dec + 0x110), c = frame2;
        if (mode == 0)
        {
            a = (a & 0x0FFFFFFFu) | 0x20000000u; // uncached
            b = (b & 0x0FFFFFFFu) | 0x20000000u;
            c = (c & 0x0FFFFFFFu) | 0x20000000u;
        }
        const uint32_t q = chromaOffset(static_cast<int32_t>(g.ld32(mp) * g.ld32(mp + 4)));
        g.st32(dec + 0x1F8, a);
        g.st32(dec + 0x260, b);
        g.st32(dec + 0x330, a);
        g.st32(dec + 0x398, b);
        g.st32(dec + 0x2C8, c);
        g.st32(dec + 0x400, c);
        g.st32(dec + 0x468, a + q);
        g.st32(dec + 0x4D0, b + q);
        g.st32(dec + 0x538, c + q);
    }
    const uint32_t mbW = static_cast<uint32_t>(static_cast<int32_t>(width) >> 4);
    const uint32_t mbH = static_cast<uint32_t>(static_cast<int32_t>(height) >> 4);
    const int32_t rounded = static_cast<int32_t>(height + (height >> 31));
    const uint32_t halfH = static_cast<uint32_t>(rounded >> 1), chromaMbH = static_cast<uint32_t>(rounded >> 5);
    for (uint32_t block : {0x1F8u, 0x260u, 0x2C8u})
    {
        g.st32(dec + block + 4, width);
        g.st32(dec + block + 8, height);
        g.st32(dec + block + 0xC, mbW);
        g.st32(dec + block + 0x10, mbH);
    }
    for (uint32_t block : {0x330u, 0x398u, 0x400u, 0x468u, 0x4D0u, 0x538u})
    {
        g.st32(dec + block + 4, width);
        g.st32(dec + block + 8, halfH);
        g.st32(dec + block + 0xC, mbW);
        g.st32(dec + block + 0x10, chromaMbH);
    }
    ret(ctx, dec + 0x538);
}
