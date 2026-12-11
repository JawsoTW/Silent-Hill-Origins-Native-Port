// mc2_d 0x108C WritePageOnce(): (port, slot, page, data, size): one transfer: set write address, a write of each 128 bytes,
// end. 1 when the address, every piece and the end answered 0x55.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x108C, WritePageOnce)
{
    frame(c, 0x38);
    const uint32_t port = arg(c, 0), slot = arg(c, 1), page = arg(c, 2);
    const int32_t size = static_cast<int32_t>(arg(c, 4));
    uint32_t data = arg(c, 3);
    call(c, mod(c, fn::SetWriteAddr), port, slot, page, 0);
    uint32_t i = 1;
    for (int32_t left = size; left > 0; left -= 0x80, data += 0x80)
        call(c, mod(c, fn::WriteData), port, slot, data, left < 0x81 ? left : 0x80, i++);
    call(c, mod(c, fn::SetRwEnd), port, slot, i++);
    call(c, mod(c, fn::SetCmdCount), i);
    const uint32_t r = mod(c, g_reply);
    if (call(c, mod(c, fn::Transfer)) == 0 || ld8(c, r + 8) != 0x55)
        return ret(c, 0);
    int32_t left = size;
    for (uint32_t k = 1; static_cast<int32_t>(k) < static_cast<int32_t>(i - 1); ++k, left -= 0x80)
    {
        const uint32_t n = left < 0x81 ? left : 0x80;
        if (ld8(c, r + k * kCmdSize + 5 + n) != 0x55)
            return ret(c, 0);
    }
    ret(c, ld8(c, r + (i - 1) * kCmdSize + 3) == 0x55);
}
