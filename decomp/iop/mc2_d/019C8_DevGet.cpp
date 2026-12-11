// mc2_d 0x19C8 DevGet(): (type, port, slot, attached): *attached = whether *port's device entry has a card; when it
// does (1), *type, *port and *slot become the device's.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x19C8, DevGet)
{
    const uint32_t typeOut = arg(c, 0), portIo = arg(c, 1), slotOut = arg(c, 2);
    const uint32_t d = mod(c, g_devs) + (ld32(c, portIo) - 2) * dev::size;
    const uint32_t attached = ld8(c, d + dev::attached);
    st32(c, arg(c, 3), attached);
    if (attached != 1)
        return ret(c, 1);
    st8(c, typeOut, ld8(c, d + dev::type));
    st32(c, portIo, ld32(c, d + dev::port));
    const uint32_t slot = ld32(c, d + dev::slot);
    st32(c, slotOut, slot);
    ret(c, slot);
}
