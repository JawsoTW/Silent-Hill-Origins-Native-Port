// padman 0x54E8 TdGetRecv(): copies n bytes (0 = the exchange's reply size) of the reply of port, slot into buf, from the exchange of port, slot. Returns n (0 for a port above
// 1).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x54E8, TdGetRecv)
{
    const uint32_t port = arg(c, 0), slot = arg(c, 1), buf = arg(c, 3);
    if (port >= 2)
        return ret(c, 0);
    const uint32_t t = tdAt(c, port, slot);
    int32_t n = static_cast<int32_t>(arg(c, 2));
    if (n == 0)
        n = static_cast<int32_t>(ld32(c, t + td::recvSize));
    for (int32_t i = 0; i < n; ++i)
        st8(c, buf + i, ld8(c, t + td::recv + i));
    ret(c, static_cast<uint32_t>(n));
}
