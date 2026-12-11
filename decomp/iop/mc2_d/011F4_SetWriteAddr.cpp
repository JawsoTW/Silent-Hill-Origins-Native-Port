// mc2_d 0x11F4 SetWriteAddr(): (port, slot, page, i): puts {0x81, 0x22, page bytes 0-3, their xor} in the transfer as
// command i: the page the next write works on.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x11F4, SetWriteAddr)
{
    const uint32_t f = frame(c, 0x30);
    saveRa(c, 0x2C);
    const uint32_t page = arg(c, 2);
    st8(c, f + 0x18, 0x81);
    st8(c, f + 0x19, 0x22);
    st8(c, f + 0x1B, page >> 8);
    st8(c, f + 0x1A, page);
    st8(c, f + 0x1C, page >> 16);
    st8(c, f + 0x1D, page >> 24);
    st8(c, f + 0x1E, call(c, mod(c, fn::Checksum), f + 0x1A, 4));
    call(c, mod(c, fn::BuildCmd), arg(c, 0), arg(c, 1), f + 0x18, 7, arg(c, 3), 9);
}
