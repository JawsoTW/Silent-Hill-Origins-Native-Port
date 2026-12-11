// rwa 0x138AC StreamPlayerDestroy(Object *o, a1, a2): the stream player class's destroy. Stops the stream
// (StreamPlayerStop with 1), lets go of the port binding (PortRelease o[0x70]), destroys the stream (fn_4B8),
// then PlayerReleaseBinding with o, a1, a2. v0 is its result.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t StreamPlayerStop = 0x13FC4, PortRelease = 0x6C60, RwsStreamDestroy = 0x4B8,
                          PlayerReleaseBinding = 0x9A20;

IOP_DECOMP(rwa, 0x138AC, StreamPlayerDestroy)
{
    const uint32_t o = arg(c, 0), a1 = arg(c, 1), a2 = arg(c, 2);
    frame(c, 0x20);
    call(c, mod(c, StreamPlayerStop), o, 1, a2, arg(c, 3));
    call(c, mod(c, PortRelease), ld32(c, o + 0x70));
    call(c, mod(c, RwsStreamDestroy), o + 0x74);
    ret(c, call(c, mod(c, PlayerReleaseBinding), o, a1, a2));
}
