// libsd 0x1B10 sceSdVoiceTransStatus(channel, flag): whether the channel's voice transfer has ended. flag 0 (signed
// 16 bits): look (an ended transfer marks the channel idle); 1: wait for it (WaitEventFlag; -202 from an interrupt).
// Returns 1 at once for an idle channel or one whose last transfer was a PIO write, else the channel's idle flag (1 done, 0 still running).
// The channel is a signed 16-bit index here (not masked to 0/1 as sceSdVoiceTrans does).
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x1B10, sceSdVoiceTransStatus)
{
    const uint32_t i = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(arg(c, 0)))) * 4;
    const int32_t flag = static_cast<int16_t>(arg(c, 1));
    const uint32_t result = frame(c, 0x28) + 0x10;
    saveRa(c, 0x24);
    if (ld32(c, mod(c, g_pioDone) + i) == 1 || ld32(c, mod(c, g_dmaIdle) + i) == 1)
    {
        ret(c, 1);
        return;
    }
    bool ended = false;
    if (flag == 0)
        ended = ld32(c, mod(c, g_transDone) + i) != 0;
    else if (flag == 1)
    {
        if (call(c, mod(c, stub::QueryIntrContext)) != 0)
        {
            ret(c, static_cast<uint32_t>(-202));
            return;
        }
        call(c, mod(c, stub::WaitEventFlag), ld32(c, mod(c, g_transEvent) + i), 1, 0, result);
        ended = true;
    }
    if (ended)
    {
        st32(c, mod(c, g_transDone) + i, 0);
        st32(c, mod(c, g_dmaIdle) + i, 1);
    }
    ret(c, ld32(c, mod(c, g_dmaIdle) + i));
}
