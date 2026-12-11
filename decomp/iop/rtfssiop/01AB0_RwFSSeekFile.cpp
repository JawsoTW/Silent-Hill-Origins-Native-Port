// rtfssiop 0x1AB0 RwFSSeekFile(file, sector): moves the file to a sector, clamped to 0..size. Files opened
// through ioman are also seeked there (in bytes), under the ioman semaphore.
#include "rtfssiop.h"
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x1AB0, RwFSSeekFile)
{
    const uint32_t f = arg(c, 0);
    int32_t sector = static_cast<int32_t>(arg(c, 1));
    frame(c, 0x20);
    const int32_t size = static_cast<int32_t>(ld32(c, f + file::sectors));
    if (size < sector)
        sector = size;
    else if (sector < 0)
        sector = 0;
    st32(c, f + file::position, sector);
    st32(c, f + file::readPos, sector);
    if (ld32(c, f + file::device) == 2)
        return; // returns nothing; v0 untouched
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_ioSema)));
    call(c, mod(c, stub::io_lseek), ld32(c, f + file::fd), static_cast<uint32_t>(sector) << 11, 0);
    ret(c, call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_ioSema))));
}
