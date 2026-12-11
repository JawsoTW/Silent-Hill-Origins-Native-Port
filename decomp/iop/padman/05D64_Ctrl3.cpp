// padman 0x5D64 Ctrl3(): the SIO2 command word for pad id `id`: send size << 8 | 0x40 | reply size << 18.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x5D64, Ctrl3)
{
    const uint32_t id = arg(c, 0) & 0xFF;
    frame(c, 0x20);
    const uint32_t lo = ((call(c, mod(c, fn::SendSize), id) & 0x1FF) << 8) | 0x40;
    ret(c, lo | ((call(c, mod(c, fn::RecvSize), id) & 0x1FF) << 18));
}
