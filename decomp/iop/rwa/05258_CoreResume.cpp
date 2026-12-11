// rwa 0x5258 CoreResume(): resumes the main scheduler (0x64E8 on 0x67FC's object), clears the suspended mark and
// counts the resume. Returns nothing.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t MainScheduler = 0x67FC, SchedulerResume = 0x64E8;

IOP_DECOMP(rwa, 0x5258, CoreResume)
{
    frame(c, 0x18);
    call(c, mod(c, SchedulerResume), call(c, mod(c, MainScheduler)), 0);
    st32(c, mod(c, g_coreSuspended), 0);
    st32(c, mod(c, g_coreSuspends), ld32(c, mod(c, g_coreSuspends)) + 1);
}
