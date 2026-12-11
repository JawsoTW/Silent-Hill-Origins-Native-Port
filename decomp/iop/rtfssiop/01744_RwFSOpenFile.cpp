// rtfssiop 0x1744 RwFSOpenFile(path, file): opens path into file. Returns 1 on success, 0 on failure.
//   device 2 (disc): "\" is put in front unless path starts with one, ";1" added unless it ends with it, the
//     whole name made upper case and looked up in the TOC.
//   device 1 (host) and 3 (HDD): path gets "host:" or the HDD prefix in front unless it already names a device
//     (has a ':'), then io_open read-only; the size comes from seeking to the end.
//   other devices: fails.
// On success the file is marked in use, at sector 0, its close count goes up and its sector count is the byte size
// rounded up. Paths of 512 characters or more fail at once.
// Quirks kept: device 2 never takes g_ioSema but still signals it at the end; a successful io_open also writes
// the file descriptor over file::handle; an HDD path with no prefix set opens whatever was left in the buffer.
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t RwFSSearchTOC = 0x214C;

IOP_DECOMP(rtfssiop, 0x1744, RwFSOpenFile)
{
    const uint32_t path = arg(c, 0), f = arg(c, 1);
    const uint32_t name = frame(c, 0x220) + 0x20; // char name[512]
    uint32_t ok = 0;
    if (call(c, mod(c, stub::strlen), path) >= 0x200)
    {
        ret(c, 0);
        return;
    }
    if (ld32(c, f + file::device) != 2)
        call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_ioSema)));

    const uint32_t device = ld32(c, f + file::device);
    if (device == 2)
    {
        if (lds8(c, path) != '\\')
            call(c, mod(c, stub::strcpy), name, mod(c, s_backslash));
        else
            st8(c, name, 0);
        call(c, mod(c, stub::strcat), name, path);
        if (lds8(c, path + call(c, mod(c, stub::strlen), path) - 1) != '1' ||
            lds8(c, path + call(c, mod(c, stub::strlen), path) - 2) != ';')
            call(c, mod(c, stub::strcat), name, mod(c, s_version));
        for (uint32_t i = 0; lds8(c, name + i) != 0; i++)
            st8(c, name + i, call(c, mod(c, stub::_toupper), static_cast<int32_t>(lds8(c, name + i))));
        ok = call(c, mod(c, RwFSSearchTOC), name, f);
    }
    else if (device == 3 || device == 1)
    {
        if (call(c, mod(c, stub::strchr), path, ':') == 0)
        {
            if (ld32(c, f + file::device) == 1)
            {
                call(c, mod(c, stub::strcpy), name, mod(c, s_host));
                call(c, mod(c, stub::strcat), name, path);
            }
            else if (ld32(c, f + file::device) == 3 && ld32(c, mod(c, g_hddPrefix)) != 0)
            {
                call(c, mod(c, stub::strcpy), name, ld32(c, mod(c, g_hddPrefix)));
                call(c, mod(c, stub::strcat), name, path);
            }
        }
        else
        {
            call(c, mod(c, stub::strcpy), name, path);
        }
        const int32_t fd = static_cast<int32_t>(call(c, mod(c, stub::io_open), name, 1)); // O_RDONLY
        if (fd > 0)
        {
            st32(c, f + file::fd, fd);
            ok = 1;
            st32(c, f + file::bytes, call(c, mod(c, stub::io_lseek), fd, 0, 2)); // SEEK_END
            st32(c, f + file::handle, fd);
            call(c, mod(c, stub::io_lseek), fd, 0, 0);
        }
    }
    // (the original's "Invalid Device Type" asserts after this can't be reached: device is neither 1 nor 3 there)

    if (ok != 0)
    {
        st32(c, f + file::inUse, 1);
        st32(c, f + file::readPos, 0);
        st32(c, f + file::position, 0);
        st32(c, f + file::closes, ld32(c, f + file::closes) + 1);
        st32(c, f + file::sectors, ld32(c, f + file::bytes) >> 11);
        if ((ld32(c, f + file::bytes) & 0x7FF) != 0)
            st32(c, f + file::sectors, ld32(c, f + file::sectors) + 1);
    }
    call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_ioSema)));
    ret(c, ok);
}
