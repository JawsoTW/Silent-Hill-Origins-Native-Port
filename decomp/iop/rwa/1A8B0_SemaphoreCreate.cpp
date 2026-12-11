// rwa 0x1A8B0 SemaphoreCreate(RwaSemaphore *sema, initial, max): makes an IOP semaphore (attr 1) into sema->id.
// Returns sema, or 0 when CreateSema failed. The parameter block's option word is left as whatever was on the stack.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x1A8B0, SemaphoreCreate)
{
    const uint32_t sema = arg(c, 0);
    const uint32_t params = frame(c, 0x28) + 0x18; // iop_sema_t: attr, option, initial, max
    st32(c, params + 0x8, arg(c, 1));
    st32(c, params + 0xC, arg(c, 2));
    st32(c, params + 0x0, 1);
    st32(c, sema, call(c, mod(c, stub::CreateSema), params));
    ret(c, static_cast<int32_t>(ld32(c, sema)) > 0 ? sema : 0);
}
