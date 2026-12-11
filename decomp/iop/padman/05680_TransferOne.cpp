// padman 0x5680 TransferOne(): runs only the exchange of port, slot (the port must be usable): stores the port's status bit as
// its mode, sends, and reads the reply back. A port that is not usable afterwards gets result 10. Returns 1, or 0
// when the port is not usable.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x5680, TransferOne)
{
    const uint32_t port = arg(c, 0), slot = arg(c, 1);
    frame(c, 0x30);
    const uint32_t s = mod(c, g_sio2);
    st32(c, s + sio2td::in_size, 0);
    st32(c, s + sio2td::out_size, 0);
    st32(c, s + sio2td::out_dma, 0);
    st32(c, s + sio2td::in_dma, 0);
    const uint32_t usable = ld32(c, mod(c, g_portUsable) + port * 4);
    if (usable != 1)
        return ret(c, 0);
    const uint32_t stat = call(c, mod(c, stub::sio2_stat70_get));
    if (port == 0)
        call(c, mod(c, fn::TdSetMode), 0, slot, (stat >> 4) & 1);
    if (port == usable)
        call(c, mod(c, fn::TdSetMode), 1, slot, (stat >> 5) & 1);
    call(c, mod(c, fn::TdQueue), 0, port, slot);
    call(c, mod(c, stub::sio2_transfer2), s);
    st32(c, s + sio2td::out_size, 0);
    call(c, mod(c, fn::TdResult), 0, port, slot);
    const uint32_t t = tdAt(c, port, slot);
    st32(c, s + sio2td::out_size, ld32(c, t + td::recvSize));
    if (ld32(c, mod(c, g_portUsable) + port * 4) != usable)
        st32(c, t + td::result, 10);
    ret(c, 1);
}
