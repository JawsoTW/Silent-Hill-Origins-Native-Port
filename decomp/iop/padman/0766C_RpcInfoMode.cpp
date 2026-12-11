// padman 0x766C RpcInfoMode(): RPC: padInfoMode(port, slot, buf[3], buf[4]); the result goes to buf+0x14. Returns buf.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x766C, RpcInfoMode)
{
    frame(c, 0x18);
    const uint32_t buf = arg(c, 0);
    st32(c, buf + 0x14, call(c, mod(c, 0x04344), ld32(c, buf + 0x4), ld32(c, buf + 0x8), ld32(c, buf + 0xC), ld32(c, buf + 0x10))); // PadInfoMode
    ret(c, buf);
}
