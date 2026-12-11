// padman 0x53E0 TdSetSend(): copies n bytes (0 = the exchange's send size) from buf into the exchange of port, slot. Returns n (0 for a port above
// 1).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x53E0, TdSetSend)
{
    const uint32_t port = arg(c, 0), slot = arg(c, 1), buf = arg(c, 3);
    if (port >= 2)
        return ret(c, 0);
    const uint32_t t = tdAt(c, port, slot);
    int32_t n = static_cast<int32_t>(arg(c, 2));
    if (n == 0)
        n = static_cast<int32_t>(ld32(c, t + td::sendSize));
    for (int32_t i = 0; i < n; ++i)
        st8(c, t + td::send + i, ld8(c, buf + i));
    ret(c, static_cast<uint32_t>(n));
}
