// rtfssiop 0x1A40 RwFSCloseFile(file): marks the file free and counts the close; files opened through ioman
// (anything but device 2, the raw disc) are also closed there, under the ioman semaphore.
#include "rtfssiop.h"
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x1A40, RwFSCloseFile)
{
    const uint32_t f = arg(c, 0);
    frame(c, 0x18);
    st32(c, f + file::inUse, 0);
    st32(c, f + file::closes, ld32(c, f + file::closes) + 1);
    // returns nothing: v0 is SignalSema's result, or untouched for the raw disc
    if (ld32(c, f + file::device) == 2)
        return;
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_ioSema)));
    call(c, mod(c, stub::io_close), ld32(c, f + file::fd));
    ret(c, call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_ioSema))));
}
