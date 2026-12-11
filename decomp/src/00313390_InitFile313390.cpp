// 0x313390 InitFile313390 (fp, flags, file, reent): newlib's std(): fp's fields cleared, flags / file number at +0xC / +0xE, the
// reent at +0x54, cookie (+0x1C) = fp and the read / write / seek / close functions 0x314030 0x314098 0x314118
// 0x314180. Returns 0x314030 (left in v0)
#include "decomp_d.h"

PS2X_DECOMP(0x313390, InitFile313390, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 0);
    g.st32(fp + 0x54, arg(ctx, 3));
    g.st16(fp + 0xC, static_cast<uint16_t>(arg(ctx, 1)));
    g.st16(fp + 0xE, static_cast<uint16_t>(arg(ctx, 2)));
    g.st32(fp + 0x20, 0x314030u);
    g.st32(fp + 0x24, 0x314098u);
    g.st32(fp + 0x28, 0x314118u);
    g.st32(fp + 0x2C, 0x314180u);
    g.st32(fp, 0);
    g.st32(fp + 4, 0);
    g.st32(fp + 8, 0);
    g.st32(fp + 0x10, 0);
    g.st32(fp + 0x18, 0);
    g.st32(fp + 0x1C, fp);
    ret(ctx, 0x314030u);
}
