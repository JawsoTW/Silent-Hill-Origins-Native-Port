// mc2_d 0x1288 WriteData(): (port, slot, data, n, i): puts {0x81, 0x42, n, the n bytes, their xor} (write n bytes) in
// the transfer as command i.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1288, WriteData)
{
    const uint32_t f = frame(c, 0xB8);
    saveRa(c, 0xB4);
    const uint32_t data = arg(c, 2), n = arg(c, 3);
    st8(c, f + 0x18, 0x81);
    st8(c, f + 0x19, 0x42);
    st8(c, f + 0x1A, n);
    call(c, mod(c, stub::memcpy), f + 0x1B, data, n);
    const uint32_t sum = call(c, mod(c, fn::Checksum), data, n);
    st8(c, f + 0x18 + n + 3, sum);
    call(c, mod(c, fn::BuildCmd), arg(c, 0), arg(c, 1), f + 0x18, n + 4, arg(c, 4), n + 6);
}
