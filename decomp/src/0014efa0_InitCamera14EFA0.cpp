// 0x14EFA0 InitCamera14EFA0(obj): resets about 40 fields of obj (state 3, rate 0.01, -1.0 / 1.0 / 2.0 / 10001.0
// floats, the rest 0); returns -1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14EFA0, InitCamera14EFA0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0xC0, 0);
    const float t1 = g.ldf(obj + 0xC0);
    g.stf(obj + 0x138, 0.01f);
    g.stf(obj + 0x14, -1.0f);
    g.stf(obj + 0x98, 1.0f);
    g.st32(obj + 0xBC, 0xFFFFFFFFu);
    g.stf(obj + 0xD0, 2.0f);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 0xC4, 0);
    g.st32(obj + 0xC8, 0);
    g.st32(obj + 0x18, 0);
    g.st32(obj + 0x1C, 0);
    g.stf(obj + 0x2C, t1);
    g.stf(obj + 0x28, t1);
    g.stf(obj + 0x24, t1);
    g.stf(obj + 0x70, t1);
    g.stf(obj + 0x74, t1);
    g.stf(obj + 0x78, t1);
    g.st32(obj + 0xE0, 0);
    g.st32(obj + 0xE4, 0);
    g.st32(obj + 0xE8, 0);
    g.st32(obj + 0xD4, 0);
    g.st32(obj + 0xD8, 0);
    g.st32(obj + 0xDC, 0);
    g.st32(obj + 0x9C, 0);
    g.st32(obj + 0xA4, 0);
    g.st32(obj + 0xA8, 0);
    g.stf(obj + 0xAC, t1);
    g.st32(obj + 0xB0, 0);
    g.st32(obj + 0xB4, 0);
    g.st32(obj + 0xA0, 0);
    g.st32(obj + 0xB8, 0);
    g.stf(obj + 0xEC, t1);
    g.stf(obj + 0xF0, t1);
    g.stf(obj + 0x130, t1);
    g.stf(obj + 0x20, 10001.0f);
    g.st32(obj, 3);
    g.stf(obj + 0xF4, t1);
    g.stf(obj + 0xF8, t1);
    g.stf(obj + 0xFC, t1);
    g.st32(obj + 0x100, 0);
    ctx->f[0] = t1;
    ret(ctx, 0xFFFFFFFFu);
}
