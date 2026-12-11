// padman 0x4C4C TdResult(): after a transfer, takes the reply of port, slot out of the receive buffer (out_size is the running
// read offset). The result is 1 when the SIO2 status says the transfer failed (bit 13) or nothing answered (bit
// 16 + statBit); then 0 is returned. Else the result is 0, the reply is copied and 1 is returned.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x4C4C, TdResult)
{
    const uint32_t statBit = arg(c, 0), port = arg(c, 1), slot = arg(c, 2);
    frame(c, 0x28);
    const uint32_t s = mod(c, g_sio2);
    const uint32_t t = tdAt(c, port, slot);
    if (((ld32(c, s + sio2td::stat6c) >> 13) & 1) == 1)
    {
        st32(c, t + td::result, 1);
        return ret(c, 0);
    }
    const uint32_t r = call(c, mod(c, fn::PadPortMask), statBit, s + sio2td::stat6c);
    if (r == 1)
    {
        st32(c, t + td::result, r);
        return ret(c, 0);
    }
    st32(c, t + td::result, 0);
    for (int32_t i = 0; i < static_cast<int32_t>(ld32(c, t + td::recvSize)); ++i)
    {
        const uint32_t at = ld32(c, s + sio2td::out_size);
        st8(c, t + td::recv + i, ld8(c, ld32(c, s + sio2td::out) + at));
        st32(c, s + sio2td::out_size, at + 1);
    }
    ret(c, 1);
}
