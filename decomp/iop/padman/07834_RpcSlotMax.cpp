// padman 0x7834 RpcSlotMax(): RPC: the number of slots of port buf[1]; the result goes to buf+0xC. Returns buf.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x7834, RpcSlotMax)
{
    frame(c, 0x18);
    const uint32_t buf = arg(c, 0);
    st32(c, buf + 0xC, call(c, mod(c, 0x048F8), ld32(c, buf + 0x4))); // PadSlotMax
    ret(c, buf);
}
