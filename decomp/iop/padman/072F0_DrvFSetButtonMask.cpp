// padman 0x72F0 DrvFSetButtonMask(): driver F: writes the "set button mask" command (0x4F) into buf (9 bytes: 01 4F 00 00 00 00 00 00 00).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x72F0, DrvFSetButtonMask)
{
    const uint32_t buf = arg(c, 0);
    static const uint8_t cmd[9] = {0x01, 0x4F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    for (uint32_t i = 0; i < 9; ++i)
        st8(c, buf + i, cmd[i]);
    ret(c, 0x9); // what the original leaves in v0 (the last value it stored or its byte count)
}
