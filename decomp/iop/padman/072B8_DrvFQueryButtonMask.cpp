// padman 0x72B8 DrvFQueryButtonMask(): driver F: writes the "query button mask" command (0x41) into buf (9 bytes: 01 41 00 5A 5A 5A 5A 5A 5A).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x72B8, DrvFQueryButtonMask)
{
    const uint32_t buf = arg(c, 0);
    static const uint8_t cmd[9] = {0x01, 0x41, 0x00, 0x5A, 0x5A, 0x5A, 0x5A, 0x5A, 0x5A};
    for (uint32_t i = 0; i < 9; ++i)
        st8(c, buf + i, cmd[i]);
    ret(c, 0x9); // what the original leaves in v0 (the last value it stored or its byte count)
}
