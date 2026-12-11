// padman 0x08B4 ShiftReply(): moves a 32-byte reply one byte up (the last byte drops off) and puts 0xFF in front: used when the
// pad's SIO2 mode delivers it one byte early.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x08B4, ShiftReply)
{
    const uint32_t f = frame(c, 0x20);
    const uint32_t buf = arg(c, 0);
    for (uint32_t i = 0; i < 0x20; ++i)
        st8(c, f + i, ld8(c, buf + i));
    st8(c, buf, 0xFF);
    for (uint32_t i = 1; i < 0x20; ++i)
        st8(c, buf + i, ld8(c, f + i - 1));
    ret(c, 0);
}
