// mc2_d 0x0D3C ReadPageOnce(): (port, slot, page, size, buffer): probe, then one transfer: set read address, a read of
// each 128 bytes, end. Checks every piece's xor byte and 0x55 and copies it to the buffer. 1 when all is well and
// the end answered 0x55.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x0D3C, ReadPageOnce)
{
    const uint32_t f = frame(c, 0x40);
    const uint32_t port = arg(c, 0), slot = arg(c, 1), page = arg(c, 2);
    const int32_t size = static_cast<int32_t>(arg(c, 3));
    uint32_t buffer = arg(c, 4);
    if (call(c, mod(c, fn::CardProbe), port, slot) != 1)
        return ret(c, 0);
    call(c, mod(c, fn::SetReadAddr), port, slot, page, 0);
    uint32_t i = 1;
    for (int32_t left = size; left > 0; left -= 0x80)
        call(c, mod(c, fn::ReadData), port, slot, left < 0x81 ? left : 0x80, i++);
    call(c, mod(c, fn::SetRwEnd), port, slot, i++);
    call(c, mod(c, fn::SetCmdCount), i);
    const uint32_t r = mod(c, g_reply);
    if (call(c, mod(c, fn::Transfer)) == 0 || ld8(c, r + 8) != 0x55)
        return ret(c, 0);
    if (1 < static_cast<int32_t>(i - 1))
    {
        st32(c, f + 0x10, i - 1); // the read commands are 1 .. i - 2
        int32_t left = size;
        for (uint32_t k = 1; static_cast<int32_t>(k) < static_cast<int32_t>(ld32(c, f + 0x10)); ++k)
        {
            const uint32_t n = left < 0x81 ? left : 0x80;
            const uint32_t data = r + k * kCmdSize + 4;
            const uint8_t sum = ld8(c, data + n);
            if (call(c, mod(c, fn::Checksum), data, n) != sum)
                return ret(c, 0);
            if (ld8(c, data + n + 1) != 0x55)
                return ret(c, 0);
            call(c, mod(c, stub::memcpy), buffer, data, n);
            buffer += 0x80;
            left -= 0x80;
        }
    }
    ret(c, ld8(c, r + (i - 1) * kCmdSize + 3) == 0x55);
}
