// sio2d 0x1518 Sio2dPadResult(port, slot, reply): copies the pad transfer's received bytes to reply. Returns their
// count, or 0 when the transfer reports an error (stat6c bit 13) or no answer on its first port (bit 16).
#include "sio2d.h"
using namespace sio2d;

IOP_DECOMP(sio2d, 0x1518, Sio2dPadResult)
{
    homeArgs(c, 3);
    const uint32_t reply = arg(c, 2);
    const uint32_t t = mod(c, g_padTd);
    const uint32_t which = 0; // a local that is always 0: the transfer's first port
    for (int32_t i = 0; i < static_cast<int32_t>(ld32(c, t + td::out_size)); ++i)
        st8(c, reply + i, ld8(c, ld32(c, t + td::out) + i));
    if (((ld32(c, t + td::stat6c) >> 13) & 1) == 1)
        return ret(c, 0);
    if (((0x10000u << which) & ld32(c, t + td::stat6c)) != 0)
        return ret(c, 0);
    ret(c, ld32(c, t + td::out_size));
}
