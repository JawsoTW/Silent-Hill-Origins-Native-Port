// rtfssiop 0x24C0 TkSkyIOPFSystemGetFileHandle(device, int *handleOut): takes the first free TkSky entry of g_files
// (entries g_maxFiles .. g_maxFiles + g_tkFiles - 1), marks it in use with nothing buffered and returns it; 0 when
// all are taken. *handleOut is always written: the entry's handle, or one past the last entry when none was free.
#include "rtfssiop.h"
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x24C0, TkSkyIOPFSystemGetFileHandle)
{
    const uint32_t device = arg(c, 0);
    const uint32_t handleOut = arg(c, 1);
    int32_t index = static_cast<int32_t>(ld32(c, mod(c, g_maxFiles)));
    const uint32_t files = ld32(c, mod(c, g_files));
    const int32_t end = static_cast<int32_t>(ld32(c, mod(c, g_tkFiles))) + index;
    uint32_t found = 0;
    for (; index < end; ++index)
    {
        const uint32_t f = files + index * 0x90;
        if (ld32(c, f + file::inUse) == 0)
        {
            st32(c, f + tk::bufferPos, 0x800);
            st32(c, f + tk::bytePos, 0);
            st32(c, f + file::device, device);
            st32(c, f + file::inUse, 1);
            st32(c, f + file::handle, index + 1);
            found = f;
            break;
        }
    }
    st32(c, handleOut, index + 1);
    ret(c, found);
}
