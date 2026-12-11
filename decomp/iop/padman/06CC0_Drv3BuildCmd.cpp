// padman 0x6CC0 Drv3BuildCmd(): driver 3: writes the command bytes of a normal read into buf (5 bytes: 01 42 00 10 00).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x6CC0, Drv3BuildCmd)
{
    const uint32_t buf = arg(c, 0);
    static const uint8_t cmd[5] = {0x01, 0x42, 0x00, 0x10, 0x00};
    for (uint32_t i = 0; i < 5; ++i)
        st8(c, buf + i, cmd[i]);
    ret(c, 0x10); // what the original leaves in v0 (the last value it stored or its byte count)
}
