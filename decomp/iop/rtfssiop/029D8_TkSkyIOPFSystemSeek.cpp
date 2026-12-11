// rtfssiop 0x29D8 TkSkyIOPFSystemSeek(handle, offset, whence, callback, cbData): moves a TkSky file's byte position.
// With a callback it queues an async seek (RtFsAsyncFseek) and returns 0. Without one: whence 0 from the start,
// 2 back from the end, 1 from the current position; a target before 0 or past the end returns -1 (an unknown whence
// seeks to 0). A relative seek that stays inside the buffered sector only moves the buffer offset and returns the
// new position; any other seek goes to the sector (RwFSSeekFile), reads it into file::buffer when the target is not
// on a sector boundary, and returns 0. Returns -1 for a bad handle.
// Quirks kept: the async call passes callback and cbData where RtFsAsyncFseek takes whence and callback (whence is
// dropped); a relative seek that leaves the buffered sector stores the new position first and then adds offset to
// it again, so it lands at old position + 2 * offset.
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t RwFSSeekFile = 0x1AB0;
static constexpr uint32_t RwFSReadFile = 0x1B5C;
static constexpr uint32_t RtFsAsyncFseek = 0x388C;

IOP_DECOMP(rtfssiop, 0x29D8, TkSkyIOPFSystemSeek)
{
    const int32_t index = static_cast<int32_t>(arg(c, 0)) - 1;
    const uint32_t offset = arg(c, 1);
    const uint32_t whence = arg(c, 2);
    const uint32_t callback = arg(c, 3);
    const uint32_t cmd = frame(c, 0x28) + 0x18; // ReadCommand: one sector into file::buffer
    if (index < 0)
    {
        ret(c, static_cast<uint32_t>(-1));
        return;
    }
    const uint32_t f = ld32(c, mod(c, g_files)) + index * 0x90;
    if (callback != 0)
    {
        call(c, mod(c, RtFsAsyncFseek), f, offset, callback, arg(c, 4));
        ret(c, 0);
        return;
    }

    uint32_t target = 0;
    if (whence == 0)
        target = offset;
    else if (whence == 2)
        target = ld32(c, f + file::bytes) - offset;
    else if (whence == 1)
    {
        const uint32_t bufferPos = ld32(c, f + tk::bufferPos);
        const uint32_t pos = ld32(c, f + tk::bytePos);
        const uint32_t newPos = pos + offset;
        st32(c, f + tk::bytePos, newPos);
        if (bufferPos < 0x800)
        {
            const uint32_t sectorStart = pos - bufferPos;
            if (newPos >= sectorStart && newPos < sectorStart + 0x800)
            {
                st32(c, f + tk::bufferPos, newPos - sectorStart);
                ret(c, newPos);
                return;
            }
        }
        target = ld32(c, f + tk::bytePos) + offset;
    }

    if (static_cast<int32_t>(target) < 0 || static_cast<int32_t>(ld32(c, f + file::bytes)) < static_cast<int32_t>(target))
    {
        ret(c, static_cast<uint32_t>(-1));
        return;
    }
    st32(c, f + tk::bytePos, target);
    st32(c, f + tk::bufferPos, 0x800);
    call(c, mod(c, RwFSSeekFile), f, static_cast<int32_t>(target) / 0x800);
    if ((ld32(c, f + tk::bytePos) & 0x7FF) != 0)
    {
        st32(c, cmd + readcmd::file, f);
        st32(c, cmd + readcmd::sectors, 1);
        st32(c, cmd + readcmd::dest, ld32(c, f + file::buffer));
        call(c, mod(c, RwFSReadFile), cmd);
        st32(c, f + tk::bufferPos, ld32(c, f + tk::bytePos) & 0x7FF);
    }
    ret(c, 0);
}
