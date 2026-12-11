// rtfssiop 0x3AE0 RtFsSemaphoreCreate(sema, initial, max): makes an IOP semaphore into sema->id. Returns sema,
// or 0 when CreateSema failed (id <= 0).
#include "rtfssiop.h"
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x3AE0, RtFsSemaphoreCreate)
{
    const uint32_t sema = arg(c, 0), initial = arg(c, 1), max = arg(c, 2);
    const uint32_t params = frame(c, 0x30) + 0x20; // iop_sema_t: attr, option (left unset), initial, max
    RWASSERT(c, sema != 0, s_sema);
    st32(c, params + 0x0, 1);
    st32(c, params + 0x8, initial);
    st32(c, params + 0xC, max);
    st32(c, sema, call(c, mod(c, stub::CreateSema), params));
    ret(c, static_cast<int32_t>(ld32(c, sema)) > 0 ? sema : 0);
}
