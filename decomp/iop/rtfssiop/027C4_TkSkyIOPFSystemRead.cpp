// rtfssiop 0x27C4 TkSkyIOPFSystemRead(dest, size, count, handle, callback, cbData): reads size * count bytes.
// With a callback it queues an async read (RtFsAsyncFread) and returns 0. Without one it reads now and returns the
// byte count (cut to what is left of the file): first what is left in the buffered sector, then whole sectors
// straight into dest, then one sector into file::buffer for the tail, until done. Returns 0 for a bad handle.
// Quirk kept: the loop always runs once, so a read of 0 bytes (or past the end) still copies with a size of 0 or
// less.
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t RwFSReadFile = 0x1B5C;
static constexpr uint32_t RtFsAsyncFread = 0x3768;

IOP_DECOMP(rtfssiop, 0x27C4, TkSkyIOPFSystemRead)
{
    uint32_t dest = arg(c, 0);
    const uint32_t size = arg(c, 1);
    const uint32_t count = arg(c, 2);
    const int32_t index = static_cast<int32_t>(arg(c, 3)) - 1;
    const uint32_t callback = arg(c, 4);
    const uint32_t cbData = arg(c, 5);
    const uint32_t fp = frame(c, 0x60);
    const uint32_t bulkCmd = fp + 0x50; // ReadCommand: whole sectors into dest
    const uint32_t tailCmd = fp + 0x40; // ReadCommand: one sector into file::buffer
    if (index < 0)
    {
        ret(c, 0);
        return;
    }
    const uint32_t f = ld32(c, mod(c, g_files)) + index * 0x90;
    if (callback != 0)
    {
        call(c, mod(c, RtFsAsyncFread), f, dest, size * count, callback, cbData);
        ret(c, 0);
        return;
    }

    uint32_t total = size * count;
    const uint32_t pos = ld32(c, f + tk::bytePos);
    const uint32_t bytes = ld32(c, f + file::bytes);
    if (bytes < pos + total)
        total = bytes - pos;
    int32_t left = static_cast<int32_t>(total);

    do
    {
        uint32_t offset = ld32(c, f + tk::bufferPos);
        if (offset < 0x800)
        {
            if (offset == 0)
                st32(c, f + tk::bufferPos, ld32(c, f + tk::bytePos) & 0x7FF);
            offset = ld32(c, f + tk::bufferPos);
            int32_t n = static_cast<int32_t>(0x800 - offset);
            if (left < n)
                n = left;
            call(c, mod(c, stub::memcpy), dest, ld32(c, f + file::buffer) + offset, n);
            dest += n;
            left -= n;
            st32(c, f + tk::bytePos, ld32(c, f + tk::bytePos) + n);
            st32(c, f + tk::bufferPos, ld32(c, f + tk::bufferPos) + n);
        }
        if (left >= 0x800)
        {
            const int32_t sectors = left / 0x800;
            st32(c, bulkCmd + readcmd::file, f);
            st32(c, bulkCmd + readcmd::sectors, sectors);
            st32(c, bulkCmd + readcmd::dest, dest);
            call(c, mod(c, RwFSReadFile), bulkCmd);
            const uint32_t n = static_cast<uint32_t>(sectors) << 11;
            dest += n;
            left -= static_cast<int32_t>(n);
            st32(c, f + file::position, ld32(c, f + file::position) + sectors);
            st32(c, f + tk::bytePos, ld32(c, f + tk::bytePos) + n);
        }
        if (left > 0)
        {
            st32(c, tailCmd + readcmd::file, f);
            st32(c, tailCmd + readcmd::sectors, 1);
            st32(c, tailCmd + readcmd::dest, ld32(c, f + file::buffer));
            call(c, mod(c, RwFSReadFile), tailCmd);
            st32(c, f + file::position, ld32(c, f + file::position) + 1);
            st32(c, f + tk::bufferPos, 0);
        }
    } while (left > 0);
    ret(c, total);
}
