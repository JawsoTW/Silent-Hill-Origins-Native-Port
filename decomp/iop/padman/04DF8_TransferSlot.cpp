// padman 0x4DF8 TransferSlot(): runs the exchanges of one multitap slot on both ports in one SIO2 transfer (port 1 first when its pad
// id is 0x63), and stores each port's status bits as its mode. A slot above 0 on a port that cannot use it gets result
// 10. Returns 1, or 0 when there was nothing to send.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x4DF8, TransferSlot)
{
    const uint32_t slot = arg(c, 0);
    const uint32_t f = frame(c, 0x48);
    const uint32_t s = mod(c, g_sio2);
    st32(c, s + sio2td::in_size, 0);
    st32(c, s + sio2td::out_size, 0);
    st32(c, s + sio2td::out_dma, 0);
    st32(c, s + sio2td::in_dma, 0);
    const uint32_t queued = f + 0x10, at = f + 0x18; // per port: queued?, its command number
    st32(c, queued + 4, 0);
    st32(c, queued + 0, 0);
    st32(c, at + 4, 0);
    st32(c, at + 0, 0);
    const uint32_t first = ld32(c, tdAt(c, 1, slot) + td::id) == 0x63 ? 1 : 0;
    uint32_t n = 0;
    uint32_t port = first;
    for (int i = 0; i < 2; ++i, port ^= 1)
    {
        if (ld32(c, tdAt(c, port, slot) + td::active) == 0)
            continue;
        const uint32_t usable = ld32(c, mod(c, g_portUsable) + port * 4);
        if (usable != 1)
            continue;
        st32(c, queued + port * 4, usable);
        st32(c, at + port * 4, n);
        n = call(c, mod(c, fn::TdQueue), n, port, slot);
    }
    if (slot != 0)
    {
        if (ld32(c, tdAt(c, 0, slot) + td::active) == 1 && ld32(c, mod(c, g_portUsable) + 0) != 1)
            st32(c, tdAt(c, 0, slot) + td::result, 10);
        if (ld32(c, tdAt(c, 1, slot) + td::active) == 1 && ld32(c, mod(c, g_portUsable) + 4) != 1)
            st32(c, tdAt(c, 1, slot) + td::result, 10);
    }
    if (n == 0)
        return ret(c, 0);
    call(c, mod(c, stub::sio2_transfer2), s);
    st32(c, s + sio2td::out_size, 0);
    port = first;
    for (int i = 0; i < 2; ++i, port ^= 1)
    {
        if (ld32(c, queued + port * 4) != 1)
            continue;
        call(c, mod(c, fn::TdResult), ld32(c, at + port * 4), port, slot);
        st32(c, s + sio2td::out_size, ld32(c, tdAt(c, port, slot) + td::recvSize));
    }
    const uint32_t stat = call(c, mod(c, stub::sio2_stat70_get));
    call(c, mod(c, fn::TdSetMode), 0, slot, (stat >> 4) & 1);
    call(c, mod(c, fn::TdSetMode), 1, slot, (stat >> 5) & 1);
    ret(c, 1);
}
