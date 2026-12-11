// rwa 0x9968 PlayerStop(Player *p): by the mode at +0x60: 1 takes p off the list it is on (link at +0x14) and
// sets the state (+0x68) to 3; 2 sets it to 6; 3 to 5; other modes do nothing.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x9968, PlayerStop)
{
    const uint32_t p = arg(c, 0);
    switch (ld32(c, p + 0x60))
    {
    case 3: st32(c, p + 0x68, 5); break;
    case 2: st32(c, p + 0x68, 6); break;
    case 1:
        if (const uint32_t next = ld32(c, p + 0x14); next != 0)
        {
            st32(c, ld32(c, p + 0x18), next);
            st32(c, ld32(c, p + 0x14) + 4, ld32(c, p + 0x18));
            st32(c, p + 0x18, 0);
            st32(c, p + 0x14, 0);
        }
        st32(c, p + 0x68, 3);
        break;
    default: break;
    }
}
