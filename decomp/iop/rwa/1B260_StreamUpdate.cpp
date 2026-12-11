// rwa 0x1B260 int StreamUpdate(Stream *st, StreamDesc *d, StreamCommand *cmd): carries out a command's flags
// (cmd[0]): 4 (close) once nobody holds the stream (st[4], AtomicLoadMinus) drops every child (as StreamDropAll)
// and sets state 2. A stream not yet open (state below 5) is prepared (fn_1D07C); returns 0 while it stays below
// 5, else 1. State 6 returns there. Then 8 (StreamSeek), 0x20 (StreamSetFormats), 0x10 (StreamSetVolumes on
// cmd + 0x18), 0x40 (StreamSetPitch) and 0x80 (a new mode cmd[4] goes to StreamSetMode and +0x38) each run once
// and are cleared. Returns 1 when it was just opened, else 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t AtomicLoadMinus = 0x1A868, ChildFindDemux = 0x1AC48, StreamDropChild = 0x1AD28;
static constexpr uint32_t ObjectDestroy = 0x6318, StreamPrepare = 0x1D07C, StreamSeek = 0x1B530;
static constexpr uint32_t StreamSetFormats = 0x1B818, StreamSetVolumes = 0x1B610, StreamSetPitch = 0x1B7F0;
static constexpr uint32_t StreamSetMode = 0x1B75C;

IOP_DECOMP(rwa, 0x1B260, StreamUpdate)
{
    const uint32_t st = arg(c, 0), d = arg(c, 1), cmd = arg(c, 2);
    frame(c, 0x30);
    uint32_t opened = 0;
    auto clear = [&](uint32_t bit) { st32(c, cmd, ld32(c, cmd) & ~bit); };
    if ((ld32(c, cmd) & 4) && call(c, mod(c, AtomicLoadMinus), st + 4, 0) == 0)
    {
        auto drop = [&](uint32_t x) {
            st32(c, ld32(c, x + 0x48), ld32(c, x + 0x44));
            st32(c, ld32(c, x + 0x44) + 4, ld32(c, x + 0x48));
            call(c, mod(c, ObjectDestroy), x, ld32(c, st + 0x54), ld32(c, st + 0x58));
        };
        for (uint32_t x = call(c, mod(c, ChildFindDemux), st, mod(c, StreamDropChild), st); x != 0;)
        {
            const uint32_t next = ld32(c, x + 0x50);
            drop(x);
            x = next;
        }
        for (uint32_t link = ld32(c, st + 0x18); link != st + 0x18;)
        {
            const uint32_t x = link - 0x44;
            link = ld32(c, link);
            drop(x);
        }
        st32(c, st + 8, 2);
        clear(4);
    }
    if (ld32(c, st + 8) < 5)
    {
        call(c, mod(c, StreamPrepare), st, d, cmd);
        if (ld32(c, st + 8) < 5)
        {
            ret(c, 0);
            return;
        }
        opened = 1;
    }
    if (ld32(c, st + 8) == 6)
    {
        ret(c, opened);
        return;
    }
    if (ld32(c, cmd) & 8)
    {
        call(c, mod(c, StreamSeek), st, d, cmd);
        clear(8);
    }
    if (ld32(c, cmd) & 0x20)
    {
        call(c, mod(c, StreamSetFormats), st, d, cmd);
        clear(0x20);
    }
    if (ld32(c, cmd) & 0x10)
    {
        call(c, mod(c, StreamSetVolumes), st, d, cmd + 0x18);
        clear(0x10);
    }
    if (ld32(c, cmd) & 0x40)
    {
        call(c, mod(c, StreamSetPitch), st, cmd);
        clear(0x40);
    }
    if (ld32(c, cmd) & 0x80)
    {
        if (ld32(c, st + 0x38) != ld32(c, cmd + 4))
        {
            call(c, mod(c, StreamSetMode), st, d, ld32(c, cmd + 4));
            st32(c, st + 0x38, ld32(c, cmd + 4));
        }
        clear(0x80);
    }
    ret(c, opened);
}
