// rtfssiop 0x2BB0 TkSkyIOPFSystemTell(handle): the file's position (the async one for async files); 0 for a bad
// handle.
#include "rtfssiop.h"
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x2BB0, TkSkyIOPFSystemTell)
{
    const int32_t index = static_cast<int32_t>(arg(c, 0)) - 1;
    if (index < 0)
    {
        ret(c, 0);
        return;
    }
    const uint32_t f = ld32(c, mod(c, g_files)) + index * 0x90;
    ret(c, ld32(c, f + (ld32(c, f + file::async) != 0 ? file::asyncPos : file::position)));
}
