// padman 0x4B30 TdQueue(): appends the exchange of port, slot to the SIO2 transfer as command n: its send bytes go after the
// others, the in/out sizes grow, the port's control words are set and regdata[n] = its ctrl3 with the port in the low
// bits (regdata[n + 1] = 0 ends the list). Returns n + 1.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x4B30, TdQueue)
{
    const uint32_t n = arg(c, 0), port = arg(c, 1), slot = arg(c, 2);
    frame(c, 0x20);
    const uint32_t t = tdAt(c, port, slot);
    const uint32_t s = mod(c, g_sio2);
    call(c, mod(c, stub::memcpy), ld32(c, s + sio2td::in) + ld32(c, s + sio2td::in_size), t + td::send, ld32(c, t + td::sendSize));
    st32(c, s + sio2td::in_size, ld32(c, s + sio2td::in_size) + ld32(c, t + td::sendSize));
    st32(c, s + sio2td::out_size, ld32(c, s + sio2td::out_size) + ld32(c, t + td::recvSize));
    st32(c, s + sio2td::port_ctrl1 + port * 4, ld32(c, t + td::ctrl1));
    st32(c, s + sio2td::port_ctrl2 + port * 4, ld32(c, t + td::ctrl2));
    st32(c, s + sio2td::regdata + n * 4, (ld32(c, t + td::ctrl3) & ~3u) | (port & 3));
    st32(c, s + sio2td::regdata + (n + 1) * 4, 0);
    ret(c, n + 1);
}
