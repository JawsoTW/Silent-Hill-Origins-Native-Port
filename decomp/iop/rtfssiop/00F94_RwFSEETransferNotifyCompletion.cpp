// rtfssiop 0x0F94 RwFSEETransferNotifyCompletion(index, sectorsLeft): tells the EE (SIF command 4) that a read
// of file index has finished, or stopped with sectorsLeft unsent. Waits for the previous message's DMA first and
// retries until SIF takes the packet. Returns the new DMA id.
#include "rtfssiop.h"
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x0F94, RwFSEETransferNotifyCompletion)
{
    const uint32_t index = arg(c, 0), sectorsLeft = arg(c, 1);
    frame(c, 0x28);
    if (ld32(c, mod(c, g_doneDmaId)) != 0)
    {
        while (static_cast<int32_t>(call(c, mod(c, stub::sceSifDmaStat), ld32(c, mod(c, g_doneDmaId)))) >= 0)
        {
        }
        st32(c, mod(c, g_doneDmaId), 0);
    }
    st32(c, mod(c, g_doneWord), (index & 0xFF) | (sectorsLeft << 8));
    uint32_t id;
    do
    {
        id = call(c, mod(c, stub::sceSifSendCmd), 4, mod(c, g_donePacket), 0x10, 0, 0, 0);
        st32(c, mod(c, g_doneDmaId), id);
    } while (id == 0);
    ret(c, id);
}
