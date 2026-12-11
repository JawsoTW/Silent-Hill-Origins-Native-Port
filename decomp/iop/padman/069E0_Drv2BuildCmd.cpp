// padman 0x69E0 Drv2BuildCmd(): driver 2: writes the command bytes of a normal read into buf (9 bytes: 01 42 00 00 00 00 00 00 00).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x69E0, Drv2BuildCmd)
{
    const uint32_t buf = arg(c, 0);
    static const uint8_t cmd[9] = {0x01, 0x42, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    for (uint32_t i = 0; i < 9; ++i)
        st8(c, buf + i, cmd[i]);
    ret(c, 0x42); // what the original leaves in v0 (the last value it stored or its byte count)
}
