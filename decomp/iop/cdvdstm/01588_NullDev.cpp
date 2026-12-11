// cdvdstm 0x1588 NullDev(): every device operation the module doesn't have: a message; returns -5 (EIO).
#include "cdvdstm.h"
using namespace cdvdstm;

IOP_DECOMP(cdvdstm, 0x1588, NullDev)
{
    frame(c, 0x18);
    saveRa(c, 0x10);
    call(c, mod(c, stub::printf), mod(c, str_NullDev));
    ret(c, static_cast<uint32_t>(-5));
}
