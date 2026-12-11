// rwa 0x1B530 StreamSeek(Stream *st, StreamDesc *d, StreamCommand *cmd): with a position (cmd[0xC][4]; position 0
// is skipped in mode 1) every child gets it as input 2: ChildFindDemux(st, ChildSetInput2, position) for the ones
// before the match, then the match and its chain (+0x50; the match is used without a 0 check). Then the mode is
// set again (StreamSetMode with +0x38), the position cleared and the request cmd[0xC] goes to input 0 of the
// source (+0x14, its binding +0x70; BindingCallInput), whose result v0 keeps.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ChildFindDemux = 0x1AC48, ChildSetInput2 = 0x1B51C, BindingSetInput = 0x9C90;
static constexpr uint32_t StreamSetMode = 0x1B75C, BindingCallInput = 0x9C0C;

IOP_DECOMP(rwa, 0x1B530, StreamSeek)
{
    const uint32_t st = arg(c, 0), d = arg(c, 1), cmd = arg(c, 2);
    frame(c, 0x28);
    const uint32_t position = ld32(c, ld32(c, cmd + 0xC) + 4);
    if (position != 0 || ld32(c, st + 0x38) != 1)
    {
        uint32_t x = call(c, mod(c, ChildFindDemux), st, mod(c, ChildSetInput2), position);
        const uint32_t value = ld32(c, ld32(c, cmd + 0xC) + 4);
        do
        {
            const uint32_t next = ld32(c, x + 0x50);
            call(c, mod(c, BindingSetInput), x, ld32(c, x + 0x40), 2, value);
            x = next;
        } while (x != 0);
    }
    call(c, mod(c, StreamSetMode), st, d, ld32(c, st + 0x38));
    st32(c, ld32(c, cmd + 0xC) + 4, 0);
    const uint32_t src = ld32(c, st + 0x14);
    call(c, mod(c, BindingCallInput), src, ld32(c, src + 0x70), 0, ld32(c, cmd + 0xC));
}
