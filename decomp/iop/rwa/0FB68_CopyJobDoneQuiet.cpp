// rwa 0xFB68 CopyJobDoneQuiet(a0, a1, int i): CopyJobDone without the callback: marks copy job i done and sets its
// bit in g_copyFlag (a tail call: SetEventFlag's result).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t g_copyJobs = 0x21E00, g_copyFlag = 0x21DFC;

IOP_DECOMP(rwa, 0xFB68, CopyJobDoneQuiet)
{
    const uint32_t i = arg(c, 2);
    st32(c, mod(c, g_copyJobs) + i * 0x58 + 8, 1);
    ret(c, call(c, mod(c, stub::SetEventFlag), ld32(c, mod(c, g_copyFlag)), 1u << i, i, arg(c, 3)));
}
