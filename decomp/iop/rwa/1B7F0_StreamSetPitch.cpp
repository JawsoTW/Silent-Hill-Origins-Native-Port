// rwa 0x1B7F0 StreamSetPitch(Stream *st, const StreamCommand *cmd): st[0x30] = cmd[0x14], which also goes to input
// 1 of the source (+0x14, its binding +0x70; a tail call to BindingSetInput).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t BindingSetInput = 0x9C90;

IOP_DECOMP(rwa, 0x1B7F0, StreamSetPitch)
{
    const uint32_t st = arg(c, 0), cmd = arg(c, 1);
    st32(c, st + 0x30, ld32(c, cmd + 0x14));
    const uint32_t src = ld32(c, st + 0x14);
    call(c, mod(c, BindingSetInput), src, ld32(c, src + 0x70), 1, ld32(c, cmd + 0x14));
}
