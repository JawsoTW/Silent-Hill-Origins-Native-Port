// rwa 0xF71C CopyJobDone(a0, a1, int i): the done event of copy job i (g_copyJobs + i * 0x58): marks it done (+8),
// sets bit i of g_copyFlag and calls the job's callback (+0) as fn(i, arg +4) when there is one. v0 is the
// callback's, or SetEventFlag's.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t g_copyJobs = 0x21E00, g_copyFlag = 0x21DFC;

IOP_DECOMP(rwa, 0xF71C, CopyJobDone)
{
    const uint32_t i = arg(c, 2);
    frame(c, 0x20);
    const uint32_t job = mod(c, g_copyJobs) + i * 0x58;
    st32(c, job + 8, 1);
    call(c, mod(c, stub::SetEventFlag), ld32(c, mod(c, g_copyFlag)), 1u << i);
    const uint32_t fn = ld32(c, job);
    if (fn != 0)
    {
        c.v0 = job + 4; // v0 still holds the address the argument was loaded from
        call(c, fn, i, ld32(c, job + 4), i, arg(c, 3)); // jalr v1
    }
}
