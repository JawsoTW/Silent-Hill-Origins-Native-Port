// rwa 0x10D50 int RpcCopyDone(): copy job 1's callback for RpcCommand kind 7: when the saved command (g_rpcPending)
// still has a piece left (kind 0xF), it is sent back to the EE as SIF command 1 so the EE asks for the next one.
// Returns 1.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t g_rpcPending = 0x26EE0;

IOP_DECOMP(rwa, 0x10D50, RpcCopyDone)
{
    frame(c, 0x20);
    if (ld32(c, mod(c, g_rpcPending) + 0x10) == 0xF)
        call(c, mod(c, stub::isceSifSendCmd), 1, mod(c, g_rpcPending), 0x30, 0, 0, 0);
    ret(c, 1);
}
