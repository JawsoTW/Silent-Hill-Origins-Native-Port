// padman 0x68FC Drv7EnterConfig(): driver 7: writes the "enter config mode" command into buf (15 bytes: 01 43 00 01 00 00 00 00 00 00 00 00 00 00 00).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x68FC, Drv7EnterConfig)
{
    const uint32_t buf = arg(c, 0);
    static const uint8_t cmd[15] = {0x01, 0x43, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    for (uint32_t i = 0; i < 15; ++i)
        st8(c, buf + i, cmd[i]);
    ret(c, 0x15); // what the original leaves in v0 (the last value it stored or its byte count)
}
