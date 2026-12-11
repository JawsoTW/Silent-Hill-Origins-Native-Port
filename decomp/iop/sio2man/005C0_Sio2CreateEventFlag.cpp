// sio2man 0x05C0 Sio2CreateEventFlag(): CreateEventFlag with attr 2 (several waiters allowed), no bits set.
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x05C0, Sio2CreateEventFlag)
{
    const uint32_t params = frame(c, 0x28) + 0x10; // iop_event_t: attr, option (left unset), bits
    saveRa(c, 0x20);
    st32(c, params + 0x0, 2);
    st32(c, params + 0x8, 0);
    call(c, mod(c, stub::CreateEventFlag), params);
}
