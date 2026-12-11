// padman 0x0164 VblankDelete(): deletes the vblank block's two threads and its event flag.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x0164, VblankDelete)
{
    frame(c, 0x18);
    const uint32_t v = arg(c, 0);
    call(c, mod(c, stub::DeleteThread), ld32(c, v + 0x10));
    call(c, mod(c, stub::DeleteThread), ld32(c, v + 0x14));
    call(c, mod(c, stub::DeleteEventFlag), ld32(c, v + 0x4));
}
