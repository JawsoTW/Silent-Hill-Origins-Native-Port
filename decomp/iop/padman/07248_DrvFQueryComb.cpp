// padman 0x7248 DrvFQueryComb(): driver F: writes the "query combination" command (0x47) into buf (9 bytes: 01 47 00 00 5A 5A 5A 5A 5A).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x7248, DrvFQueryComb)
{
    const uint32_t buf = arg(c, 0);
    static const uint8_t cmd[9] = {0x01, 0x47, 0x00, 0x00, 0x5A, 0x5A, 0x5A, 0x5A, 0x5A};
    for (uint32_t i = 0; i < 9; ++i)
        st8(c, buf + i, cmd[i]);
    ret(c, 0x9); // what the original leaves in v0 (the last value it stored or its byte count)
}
