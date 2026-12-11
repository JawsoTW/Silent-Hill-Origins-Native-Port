// padman 0x7868 RpcSetUseSifCmd(): RPC: sets the "SIF command after the DMA" switch to buf[1]; the result goes to buf+0x8. Returns buf.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x7868, RpcSetUseSifCmd)
{
    frame(c, 0x18);
    const uint32_t buf = arg(c, 0);
    st32(c, buf + 0x8, call(c, mod(c, 0x04938), ld32(c, buf + 0x4))); // PadSetUseSifCmd
    ret(c, buf);
}
