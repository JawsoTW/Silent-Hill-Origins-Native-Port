// rwa 0x1D688 StreamInfo(Stream *st, a1, StreamInfoOut *out): out[0x10] = the rate st[0x34]; with a current entry
// (StreamGetOutput) and the header it belongs to (output 2 of the source +0x14, binding +0x70): the entry's 16
// bytes at +0x14, the header's first format word at +0xC, the entry's name (header +0x10, 32-byte records, +4)
// at +0x24 (strncpy of strlen bytes, cut to 0x7F only above 0x80, then a zero) and its 16-byte key (+0) at +0xA4.
// v0 is left as the last call's result.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t StreamGetOutput = 0x1AA54, BindingGetOutput = 0x9C54;

IOP_DECOMP(rwa, 0x1D688, StreamInfo)
{
    const uint32_t st = arg(c, 0), a1 = arg(c, 1), out = arg(c, 2);
    frame(c, 0x28);
    st32(c, out + 0x10, ld32(c, st + 0x34));
    const uint32_t entry = call(c, mod(c, StreamGetOutput), st, a1, out);
    if (entry == 0)
        return;
    const uint32_t src = ld32(c, st + 0x14);
    const uint32_t h = call(c, mod(c, BindingGetOutput), src, ld32(c, src + 0x70), 2);
    call(c, mod(c, stub::memcpy), out + 0x14, entry, 0x10);
    st32(c, out + 0xC, ld32(c, ld32(c, ld32(c, h + 0x18) + 0x14)));
    const uint32_t name = ld32(c, ld32(c, h + 0x10) + ld32(c, entry) * 32 + 4);
    uint32_t n = call(c, mod(c, stub::strlen), name);
    if (n >= 0x81)
        n = 0x7F;
    call(c, mod(c, stub::strncpy), out + 0x24, name, n);
    st8(c, n + out + 0x24, 0);
    call(c, mod(c, stub::memcpy), out + 0xA4, ld32(c, ld32(c, h + 0x10) + ld32(c, entry) * 32), 0x10);
}
