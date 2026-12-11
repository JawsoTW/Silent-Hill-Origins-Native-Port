// 0x3023F0 ReadPictureCodingExtension (dec): the picture coding extension by 0x300488: the four f_codes (+0x174..+0x180), intra DC
// precision (IPU_CTRL bits 16-17), picture structure (+0x184, and +0xE8 when that is 0), top field first (+0x188),
// frame DCT (+0x18C), concealment vectors (+0x190), q scale type / intra VLC format / alternate scan (IPU_CTRL bits 22,
// 21, 20), repeat first field (+0x194), chroma 4:2:0 type (dropped), progressive frame (+0x198); with the composite
// display flag its five fields are read and dropped
#include "decomp_d.h"

PS2X_DECOMP(0x3023F0, ReadPictureCodingExtension, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    auto bits = [&](uint32_t n) { return jal(rdram, ctx, runtime, 0x300488u, {dec, n}); };
    for (uint32_t i = 0; i < 4; ++i)
        g.st32(dec + 0x174 + i * 4, bits(4));
    const uint32_t dc = bits(2);
    setReg64(ctx, 6, 0xFFFFFFFFFFFCFFFFull);
    setReg(ctx, 7, 0x10002010u);
    g.st32(0x10002010u, (g.ld32(0x10002010u) & 0xFFFCFFFFu) | (dc << 16));
    const uint32_t structure = bits(2);
    g.st32(dec + 0x184, structure);
    if (g.ld32(dec + 0xE8) == 0)
        g.st32(dec + 0xE8, structure);
    g.st32(dec + 0x188, bits(1));
    g.st32(dec + 0x18C, bits(1));
    g.st32(dec + 0x190, bits(1));
    uint32_t v = bits(1);
    for (uint32_t bit = 22; bit >= 20; --bit) // q scale type, intra VLC format, alternate scan
    {
        const uint32_t ctrl = (g.ld32(0x10002010u) & ~(1u << bit)) | (v << bit);
        setReg(ctx, 6, ctrl);
        setReg(ctx, 1, 0x10000000u);
        g.st32(0x10002010u, ctrl);
        v = bits(1);
    }
    g.st32(dec + 0x194, v);
    bits(1);
    g.st32(dec + 0x198, bits(1));
    jal(rdram, ctx, runtime, 0x300488u, {dec, 1});
    if (reg64(ctx, 2) != 0)
    {
        bits(1);
        bits(3);
        bits(1);
        bits(7);
        bits(8);
    }
    retVoid(ctx);
}
