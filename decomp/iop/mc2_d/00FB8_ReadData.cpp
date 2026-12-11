// mc2_d 0x0FB8 ReadData(): (port, slot, n, i): puts {0x81, 0x43, n} (read n bytes) in the transfer as command i.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x0FB8, ReadData)
{
    const uint32_t f = frame(c, 0x28);
    saveRa(c, 0x20);
    const uint32_t n = arg(c, 2);
    st8(c, f + 0x18, 0x81);
    st8(c, f + 0x1A, n);
    st8(c, f + 0x19, 0x43);
    call(c, mod(c, fn::BuildCmd), arg(c, 0), arg(c, 1), f + 0x18, 3, arg(c, 3), n + 6);
}
