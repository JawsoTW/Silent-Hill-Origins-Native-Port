// rtfssiop 0x1370 RwFSEENotifyError(code): tells the EE about an error with SIF command 5. Waits for the last
// message's DMA to finish, then sends the 16-byte packet (code at +0xC), retrying until SIF accepts it.
#include "rtfssiop.h"
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x1370, RwFSEENotifyError)
{
    const uint32_t code = arg(c, 0);
    frame(c, 0x20);
    if (ld32(c, mod(c, g_notifyDmaId)) != 0)
    {
        while (static_cast<int32_t>(call(c, mod(c, stub::sceSifDmaStat), ld32(c, mod(c, g_notifyDmaId)))) >= 0)
        {
        }
        st32(c, mod(c, g_notifyDmaId), 0);
    }
    st32(c, mod(c, g_notifyCode), code);
    uint32_t id;
    do
    {
        id = call(c, mod(c, stub::sceSifSendCmd), 5, mod(c, g_notifyPacket), 0x10, 0, 0, 0);
        st32(c, mod(c, g_notifyDmaId), id);
    } while (id == 0);
    ret(c, id);
}
