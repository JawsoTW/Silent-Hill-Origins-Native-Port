// 0x19F138 CheckTextureFormat(tex): from the format byte at +0x23 of the header tex->+0 (shifted up 8): the
// pixel kind (bits 0xF00: 0x100 .. 0xA00) picks its name (0x69AE38 ..) and bits per pixel, the bits 0x6000 pick a
// palette name (0x69AE80 / 88 / 90), 0x9000 a flag; when the bits per pixel are over 16 it reports (VarArgsStub107A18
// (0x107A18)(the text at 0x69AE98, width tex->hdr+0xC, height +0x10, the format, the names, the flag, the size in KB)
// with tex + 0x10 on the stack); returns tex
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19F138, CheckTextureFormat, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t texWhole = reg64(ctx, 4);
    const uint32_t tex = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const uint32_t hdr = g.ld32(tex);
    const uint32_t format = static_cast<uint32_t>(g.ld8(hdr + 0x23)) << 8;
    const uint32_t width = g.ld32(hdr + 0xC), height = g.ld32(hdr + 0x10);
    const uint32_t kind = format & 0xF00, palette = format & 0x6000;
    const uint32_t flag = (format & 0x9000) != 0 ? 1u : 0u;
    uint32_t bits = 99999, name = 0x69AE30u, name2 = 0x69AE30u;
    switch (kind)
    {
    case 0x100: bits = 0x10; name = 0x69AE38u; break;
    case 0x200: bits = 0x10; name = 0x69AE40u; break;
    case 0x300: bits = 0x10; name = 0x69AE48u; break;
    case 0x400: bits = 0x08; name = 0x69AE50u; break;
    case 0x500: bits = 0x20; name = 0x69AE58u; break;
    case 0x600: bits = 0x18; name = 0x69AE60u; break;
    case 0x700: bits = 0x10; name = 0x69AE68u; break;
    case 0x800: bits = 0x18; name = 0x69AE70u; break;
    case 0xA00: bits = 0x10; name = 0x69AE78u; break;
    default: break;
    }
    if (palette != 0)
    {
        name2 = name;
        if (palette == 0x2000)
        {
            bits = 8;
            name = 0x69AE80u;
        }
        else if (palette == 0x4000)
        {
            bits = 4;
            name = 0x69AE88u;
        }
        else
            name = 0x69AE90u;
    }
    const int32_t total = static_cast<int32_t>(width * height * bits);
    const int32_t bytes = (total < 0 ? total + 7 : total) >> 3;
    const int32_t kb = (bytes < 0 ? bytes + 0x3FF : bytes) >> 10;
    if (!(static_cast<int32_t>(bits) < 0x11))
    {
        g.st32(frame.at(0), tex + 0x10);
        setReg64(ctx, 7, format);
        setReg(ctx, 8, name);
        setReg(ctx, 9, name2);
        setReg64(ctx, 10, flag);
        setReg(ctx, 11, static_cast<uint32_t>(kb));
        call(rdram, ctx, runtime, 0x107A18u, {0x69AE98u, width, height});
    }
    setReg64(ctx, 2, texWhole);
    retVoid(ctx);
}
