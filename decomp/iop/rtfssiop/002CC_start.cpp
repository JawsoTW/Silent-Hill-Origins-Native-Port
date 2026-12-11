// rtfssiop 0x2CC start(argc, argv): the module's entry point. Starts RwFSMainRPCThread (priority 11, 4 KB stack)
// and registers the export table. Returns 0 (stay resident) or 1 (unload): 1 when the thread or the registration
// fails or argc is more than 2. With exactly one argument (argc 2) that strtoul reads as non-zero it also sets up a
// SIF command buffer. Clears g_files either way.
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t RwFSMainRPCThread = 0x3C4;

IOP_DECOMP(rtfssiop, 0x2CC, start)
{
    const int32_t argc = static_cast<int32_t>(arg(c, 0));
    const uint32_t argv = arg(c, 1);
    const uint32_t thread = frame(c, 0x38) + 0x24; // iop_thread_t
    st32(c, thread + 0x00, 0x02000000);             //   attr: TH_C
    st32(c, thread + 0x04, 0x11111111);             //   option
    st32(c, thread + 0x08, mod(c, RwFSMainRPCThread));
    st32(c, thread + 0x0C, 0x1000);                 //   stack size
    st32(c, thread + 0x10, 0xB);                    //   priority
    const int32_t tid = static_cast<int32_t>(call(c, mod(c, stub::CreateThread), thread));
    st32(c, mod(c, g_startThread), tid);
    st32(c, mod(c, g_files), 0);
    if (tid <= 0)
    {
        ret(c, 1);
        return;
    }
    call(c, mod(c, stub::StartThread), tid, 0);
    if (call(c, mod(c, stub::RegisterLibraryEntries), mod(c, g_exports)) != 0 || argc > 2)
    {
        ret(c, 1);
        return;
    }
    if (argc == 2 && call(c, mod(c, stub::strtoul), ld32(c, argv + 4), mod(c, s_space), 0) != 0)
        call(c, mod(c, stub::sceSifSetCmdBuffer), mod(c, g_cmdBuffer), 2);
    ret(c, 0);
}
