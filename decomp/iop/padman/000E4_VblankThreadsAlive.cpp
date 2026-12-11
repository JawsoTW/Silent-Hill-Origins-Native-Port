// padman 0x00E4 VblankThreadsAlive(): how many of the vblank block's two threads (+0x10, +0x14) exist and are not dormant (interrupt
// context).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x00E4, VblankThreadsAlive)
{
    const uint32_t f = frame(c, 0x68);
    const uint32_t v = arg(c, 0);
    const uint32_t status = f + 0x10; // iop_thread_info_t; +8 = status
    uint32_t n = 0;
    if (call(c, mod(c, stub::iReferThreadStatus), ld32(c, v + 0x10), status) == 0)
        n = (ld32(c, status + 0x8) & 0x10) == 0 ? 1 : 0;
    if (call(c, mod(c, stub::iReferThreadStatus), ld32(c, v + 0x14), status) != 0)
        return ret(c, n);
    if (ld32(c, status + 0x8) & 0x10)
        return ret(c, n);
    ret(c, n + 1);
}
