// padman 0x6D40 Drv3EnterConfig(): driver 3: writes the "enter config mode" command into buf (5 bytes: 01 43 00 01 00).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x6D40, Drv3EnterConfig)
{
    const uint32_t buf = arg(c, 0);
    static const uint8_t cmd[5] = {0x01, 0x43, 0x00, 0x01, 0x00};
    for (uint32_t i = 0; i < 5; ++i)
        st8(c, buf + i, cmd[i]);
    ret(c, 0x5); // what the original leaves in v0 (the last value it stored or its byte count)
}
