// libsd 0x15E8 InitHardwareFull(): InitHardware, then the SPU2 registers at 0xBF9007C6/C8/CA = 0x900, 0x200, 8.
// v0 is left as 8.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x15E8, InitHardwareFull)
{
    frame(c, 0x18);
    call(c, mod(c, fn_InitHardware));
    st16(c, 0xBF9007C6u, 0x900);
    st16(c, 0xBF9007C8u, 0x200);
    st16(c, 0xBF9007CAu, 8);
    c.v0 = 8;
}
