// rtfssiop 0x6B8 RwFSHandleRPC(command, data, size): the "RTF" RPC server's handler for the EE side. Always returns
// &g_rpcResult (the reply buffer). Commands:
//    1  initialise (RwFSIOPInitialise; the TkSky table pointer goes into the reply)
//    3  open (RwFSOpenEE, only once a device type is set)    4  close    5  read    6  seek (result into the reply)
//    7  set device type: reads the TOC when switching to the disc; for the HDD mounts it (InitialiseHDD) unless
//       already mounted, asserting the three HDD strings are set
//    8  set a file's flags {handle, async, stopReadAhead}: stopReadAhead clears its read-ahead; async makes its
//       done semaphore (reply 0 on failure); then signals that semaphore
//    9/10/11  set the HDD mount point / partition / password (a copy of the string)
//    12 mount the HDD (asserting the strings are set)          13 free g_files and every file's buffer
//    0, 2 and anything else: nothing.
// Quirks kept: the string copies are allocated strlen bytes, one short of the terminating zero; command 13 leaves
// g_files pointing at the freed table.
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t RwFSIOPInitialise = 0x2228;
static constexpr uint32_t RwFSOpenEE = 0xB10;
static constexpr uint32_t RwFSCloseEE = 0xE94;
static constexpr uint32_t RwFSReadEE = 0xC60;
static constexpr uint32_t RwFSSeekEE = 0xD20;
static constexpr uint32_t ReadTOC = 0x20E4;
static constexpr uint32_t InitialiseHDD = 0x5A4;
static constexpr uint32_t RtFsSemaphoreCreate = 0x3AE0;
static constexpr uint32_t rwaSemaphoreSignal = 0x3C34;
static constexpr uint32_t malloc_ = 0x3EA4, free_ = 0x3EEC;

// asserts the three HDD strings are set (printing what), then mounts the HDD with them
static void mountHdd(Ctx &c, uint32_t what)
{
    const bool set = ld32(c, mod(c, g_hddPrefix)) != 0 && ld32(c, mod(c, g_hddPartition)) != 0 &&
                     ld32(c, mod(c, g_hddPassword)) != 0;
    RWASSERT(c, set, what, s_rpcAssertFormat);
    call(c, mod(c, InitialiseHDD), ld32(c, mod(c, g_hddPrefix)), ld32(c, mod(c, g_hddPartition)),
         ld32(c, mod(c, g_hddPassword)));
}

// replaces one of the HDD strings with a copy of text
static void setString(Ctx &c, uint32_t global, uint32_t text)
{
    const uint32_t old = ld32(c, mod(c, global));
    if (old != 0)
        call(c, mod(c, free_), old);
    const uint32_t copy = call(c, mod(c, malloc_), call(c, mod(c, stub::strlen), text));
    st32(c, mod(c, global), copy);
    call(c, mod(c, stub::strcpy), copy, text);
}

IOP_DECOMP(rtfssiop, 0x6B8, RwFSHandleRPC)
{
    const uint32_t command = arg(c, 0);
    const uint32_t data = arg(c, 1);
    frame(c, 0x18);
    const uint32_t result = mod(c, g_rpcResult);

    switch (command)
    {
    case 1:
        call(c, mod(c, RwFSIOPInitialise), data, result);
        break;
    case 3:
    {
        const uint32_t device = ld32(c, mod(c, g_deviceType));
        if (device != 0)
            call(c, mod(c, RwFSOpenEE), data, device, result);
        break;
    }
    case 4:
        call(c, mod(c, RwFSCloseEE), ld32(c, data));
        break;
    case 5:
        st32(c, result, call(c, mod(c, RwFSReadEE), ld32(c, data), ld32(c, data + 4), ld32(c, data + 8)));
        break;
    case 6:
        st32(c, result, call(c, mod(c, RwFSSeekEE), ld32(c, data), ld32(c, data + 4), ld32(c, data + 8)));
        break;
    case 7:
    {
        const uint32_t old = ld32(c, mod(c, g_deviceType));
        const uint32_t device = ld32(c, data);
        if (old != 2 && device == 2 && ld32(c, mod(c, g_tocRead)) == 0)
            call(c, mod(c, ReadTOC));
        st32(c, mod(c, g_deviceType), device);
        if (device == 3 && ld32(c, mod(c, g_hddMounted)) == 0)
            mountHdd(c, s_hddNames);
        break;
    }
    case 8:
    {
        const uint32_t f = fileFromHandle(c, ld32(c, data));
        const uint32_t async = ld32(c, data + 4);
        const uint32_t stopReadAhead = ld32(c, data + 8);
        if (stopReadAhead != 0)
        {
            st32(c, f + file::keepWanting, 0);
            st32(c, f + file::wantData, 0);
        }
        if (async != 0)
        {
            st32(c, f + file::async, 1);
            if (call(c, mod(c, RtFsSemaphoreCreate), f + fileop::done, 0, 1) == 0)
            {
                st32(c, result, 0);
                break;
            }
            st32(c, f + file::self, f);
            st32(c, f + fileop::node + 4, 0);
            st32(c, f + fileop::node + 0, 0);
        }
        call(c, mod(c, rwaSemaphoreSignal), f + fileop::done);
        break;
    }
    case 9:
        setString(c, g_hddPrefix, data);
        break;
    case 10:
        setString(c, g_hddPartition, data);
        break;
    case 11:
        setString(c, g_hddPassword, data);
        break;
    case 12:
        mountHdd(c, s_setupHdd);
        break;
    case 13:
        if (ld32(c, mod(c, g_files)) != 0)
        {
            for (int32_t i = 0; i < static_cast<int32_t>(ld32(c, mod(c, g_maxFiles)) + ld32(c, mod(c, g_tkFiles))); ++i)
                call(c, mod(c, free_), ld32(c, ld32(c, mod(c, g_files)) + i * 0x90 + file::buffer));
            call(c, mod(c, free_), ld32(c, mod(c, g_files)));
        }
        break;
    default:
        break;
    }
    ret(c, result);
}
