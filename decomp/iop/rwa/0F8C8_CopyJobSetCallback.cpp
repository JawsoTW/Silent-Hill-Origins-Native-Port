// rwa 0xF8C8 CopyJobSetCallback(int i, fn, arg): sets copy job i's done callback and its argument. Returns the old
// callback.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t g_copyJobs = 0x21E00;

IOP_DECOMP(rwa, 0xF8C8, CopyJobSetCallback)
{
    const uint32_t i = arg(c, 0), fn = arg(c, 1), a = arg(c, 2);
    const uint32_t job = mod(c, g_copyJobs) + i * 0x58;
    const uint32_t old = ld32(c, job);
    st32(c, job, fn);
    st32(c, job + 4, a);
    ret(c, old);
}
