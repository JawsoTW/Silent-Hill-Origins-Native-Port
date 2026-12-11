// rwa 0x197E8 SpuOutDestroy(Object *o, a1, a2): flushes (SpuOutFlush(o, 1)), sets mode 1 (PlayerSetMode),
// clears the pause flag, then keeps updating (SpuOutUpdate, then DelayThread(0x413C)) until the output has
// stopped (flag 0x200 at +0x240) and the play state is 3. Gives the allocation (p + 0x38) back to the allocator and
// releases the binding (PlayerReleaseBinding(o, a1, a2), whose result it returns).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t SpuOutFlush = 0x1A5D8, PlayerSetMode = 0x9A74, SpuOutPauseSetter = 0x1A4D8;
static constexpr uint32_t SpuOutUpdate = 0x19C38, PlayerGetState = 0x9A38, PlayerReleaseBinding = 0x9A20;

IOP_DECOMP(rwa, 0x197E8, SpuOutDestroy)
{
    const uint32_t o = arg(c, 0), a1 = arg(c, 1), a2 = arg(c, 2);
    const uint32_t fr = frame(c, 0x38);
    const uint32_t p = o + 0x40;
    call(c, mod(c, SpuOutFlush), o, 1);
    st32(c, fr + 0x34, 1);
    call(c, mod(c, PlayerSetMode), o, 0, fr + 0x34);
    st32(c, fr + 0x30, 0);
    st32(c, fr + 0x2C, 0);
    st32(c, fr + 0x28, 0);
    call(c, mod(c, SpuOutPauseSetter), o, fr + 0x28);
    for (;;)
    {
        if ((ld16(c, o + 0x240) & 0x200) && call(c, mod(c, PlayerGetState), o) == 3)
            break;
        call(c, mod(c, SpuOutUpdate), o);
        call(c, mod(c, stub::DelayThread), 0x413C);
    }
    const uint32_t alloc = ld32(c, p + 0x34);
    c.v0 = ld32(c, alloc + 4);
    call(c, c.v0, ld32(c, p + 0x38), ld32(c, alloc + 8));
    call(c, mod(c, PlayerReleaseBinding), o, a1, a2);
}
