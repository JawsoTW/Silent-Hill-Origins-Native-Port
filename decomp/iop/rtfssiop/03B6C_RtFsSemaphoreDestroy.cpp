// rtfssiop 0x3B6C RtFsSemaphoreDestroy(sema): deletes the semaphore. On success sets sema->id to -1 and
// returns 1; returns 0 if DeleteSema failed.
#include "rtfssiop.h"
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x3B6C, RtFsSemaphoreDestroy)
{
    const uint32_t sema = arg(c, 0);
    frame(c, 0x18);
    RWASSERT(c, sema != 0, s_sema);
    if (call(c, mod(c, stub::DeleteSema), ld32(c, sema)) != 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, sema, static_cast<uint32_t>(-1));
    ret(c, 1);
}
