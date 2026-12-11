// mc2_d 0x1E3C DepSend(): (id, offset, data, size): DbcSignalData2: sends data to the EE's buffer.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1E3C, DepSend)
{
    frame(c, 0x18);
    call(c, mod(c, stub::DbcSignalData2), arg(c, 0), arg(c, 1), arg(c, 2), arg(c, 3));
}
