// padman 0x1140 PadEnterConfig(): the "enter config mode" command the driver of pad id `cmd` builds (driver word +0x1C). 1 when the exchange
// went through.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x1140, PadEnterConfig)
{
    frame(c, 0x28);
    const uint32_t cmd = arg(c, 0) & 0xFF, p = arg(c, 1);
    const uint32_t port = ld16(c, p + 0x1AC), slot = ld16(c, p + 0x1AE);
    setupCommand(c, p, static_cast<int32_t>(cmd));
    call(c, mod(c, 0x05DB4), cmd, p + 0x108); // driver word +0x1C
    uint32_t r = 0;
    if (exchange(c, p, port, slot))
        r = 1;
    exchangeDone(c, p);
    ret(c, r);
}
