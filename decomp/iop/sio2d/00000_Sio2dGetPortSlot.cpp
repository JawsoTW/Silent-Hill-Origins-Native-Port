// sio2d 0x0000 Sio2dGetPortSlot(device, out) (export 8): out[0] = the device's port, out[1] = its slot (bytes).
// Returns 1.
#include "sio2d.h"
using namespace sio2d;

IOP_DECOMP(sio2d, 0x0000, Sio2dGetPortSlot)
{
    homeArgs(c, 2);
    const uint32_t d = arg(c, 0), out = arg(c, 1);
    st8(c, out, ld8(c, d + dev::port));
    st8(c, out + 1, ld8(c, d + dev::slot));
    ret(c, 1);
}
