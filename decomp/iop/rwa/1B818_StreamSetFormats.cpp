// rwa 0x1B818 StreamSetFormats(Stream *st, d, const StreamCommand *cmd): st[0x34] = cmd[0x10]; then child i (list
// at +0x20) gets as input 0 (its binding at +0x70, BindingSetInput2) what fn_1D790(st, *entry.format) gives for
// the i-th 40-byte entry of the stream header's table (st[0xC][0x18], format pointer at +0x14). v0 is left as the
// last call's result.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t Fn1D790 = 0x1D790, BindingSetInput2 = 0x9CCC;

IOP_DECOMP(rwa, 0x1B818, StreamSetFormats)
{
    const uint32_t st = arg(c, 0), cmd = arg(c, 2);
    frame(c, 0x28);
    st32(c, st + 0x34, ld32(c, cmd + 0x10));
    const uint32_t table = ld32(c, ld32(c, st + 0xC) + 0x18);
    uint32_t i = 0;
    for (uint32_t link = ld32(c, st + 0x20); link != st + 0x20; link = ld32(c, link))
    {
        const uint32_t v = call(c, mod(c, Fn1D790), st, ld32(c, ld32(c, table + i * 40 + 0x14)));
        ++i;
        call(c, mod(c, BindingSetInput2), link - 0x44, ld32(c, link + 0x2C), 0, v);
    }
}
