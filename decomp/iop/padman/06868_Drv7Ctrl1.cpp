// padman 0x6868 Drv7Ctrl1(): driver 7 (DualShock 2): port control word 1: 0xFF060505 on a multitap port (mode != 0); else built from
// the model byte (bit 1 set: 0x0A/0x60, else 0x05/0xC0): 0xFF000000 | b2 << 16 | b << 8 | b.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x6868, Drv7Ctrl1)
{
    const uint32_t mode = arg(c, 0), model = arg(c, 1) & 2;
    if (mode != 0)
        return ret(c, 0xFF060505u);
    const uint32_t b = model ? 0x0A : 0x05, b2 = model ? 0x60 : 0xC0;
    ret(c, 0xFF000000u | b2 << 16 | b << 8 | b);
}
