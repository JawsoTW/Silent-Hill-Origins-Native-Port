// cdvdstm 0x15B0 NullDev64(): the device's lseek64: a message; returns -5 (EIO) as a 64-bit value (v0 = -5,
// v1 = -1; the kit compares v0 only, and the Ctx has no v1, so the high word isn't written here).
#include "cdvdstm.h"
using namespace cdvdstm;

IOP_DECOMP(cdvdstm, 0x15B0, NullDev64)
{
    frame(c, 0x18);
    saveRa(c, 0x10);
    call(c, mod(c, stub::printf), mod(c, str_NullDev));
    ret(c, static_cast<uint32_t>(-5));
}
