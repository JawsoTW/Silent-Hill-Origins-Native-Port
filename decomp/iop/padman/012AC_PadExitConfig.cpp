// padman 0x12AC PadExitConfig(): the "exit config mode" command (driver word +0x20, sent as id 0xF3). 1 when the exchange went
// through.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x12AC, PadExitConfig)
{
    frame(c, 0x28);
    const uint32_t p = arg(c, 0);
    const uint32_t port = ld16(c, p + 0x1AC), slot = ld16(c, p + 0x1AE);
    setupCommand(c, p, 0xF3);
    call(c, mod(c, 0x05E48), 0xF3, p + 0x108); // driver word +0x20
    uint32_t r = 0;
    if (exchange(c, p, port, slot))
        r = 1;
    exchangeDone(c, p);
    ret(c, r);
}
