// IOP module rtfssiop, part 1 of 1 (69 functions), in offset order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   002CC_start
//   003C4_RwFSMainRPCThread
//   005A4_InitialiseHDD
//   006B8_RwFSHandleRPC
//   00AD0_RwFSCmdHandler
//   00B10_RwFSOpenEE
//   00C60_RwFSReadEE
//   00D20_RwFSSeekEE
//   00E94_RwFSCloseEE
//   00EF0_RwFSEETransferThread
//   00F94_RwFSEETransferNotifyCompletion
//   0102C_RwFSEETransferRequestCompleted
//   0111C_RwFSGetNextEETransferCommand
//   0124C_RwFSTransferToEE
//   01370_RwFSEENotifyError
//   013F4_RwFSReadThread
//   01498_RwFSReadRequestCompleted
//   01594_RwFSGetNextReadCommand
//   01744_RwFSOpenFile
//   01A40_RwFSCloseFile
//   01AB0_RwFSSeekFile
//   01B44_RwFSFileIsEOF
//   01B5C_RwFSReadFile
//   01D00_makeInt
//   01D5C_TOCRead
//   01DBC_catString
//   01E0C_GetDirDetails
//   020E4_ReadTOC
//   0214C_RwFSSearchTOC
//   02200_RwFSIOPAsyncInterfaceOpen
//   02220_RwFSIOPAsyncInterfaceClose
//   02228_RwFSIOPInitialise
//   02460_RwFSFlushRingBuffer
//   02478_RwFSAdvanceRingBuffer
//   024C0_TkSkyIOPFSystemGetFileHandle
//   02548_TkSkyIOPFSystemOpen
//   02710_TkSkyIOPFSystemClose
//   027C4_TkSkyIOPFSystemRead
//   029D8_TkSkyIOPFSystemSeek
//   02B5C_TkSkyIOPFSystemCancel
//   02BB0_TkSkyIOPFSystemTell
//   02C10_TkSkyIOPFSystemWait
//   02CA0_ExportNop
//   02CA8_RtFsAsyncFThread
//   02F40_RtFsAsyncFsystemOpen
//   03020_RtFsAsyncFsystemClose
//   0309C_RtFsAsyncFileOpQueueCreate
//   031C4_RtFsAsyncFileOpQueueDestroy
//   03220_RtFsAsyncFileOpQueueAdd
//   032C8_RtFsAsyncFileOpQueueRemove
//   033A8_RtFsAsyncFileOpQueueGet
//   034F4_RtFsAsyncFileOpQueueWaitEmpty
//   03528_RtFsAsyncFileOpQueueWait
//   03598_RtFsAsyncFileOpQueueFileOpWait
//   035FC_RtFsAsyncFopen
//   03768_RtFsAsyncFread
//   0388C_RtFsAsyncFseek
//   03948_rtFsAsyncFcancel
//   03A54_RtFsAsyncFwait
//   03AE0_RtFsSemaphoreCreate
//   03B6C_RtFsSemaphoreDestroy
//   03BD4_rtFsSemaphoreWait
//   03C34_rwaSemaphoreSignal
//   03C94_RtFsThreadFunc
//   03CEC_RtFsThreadCreate
//   03DB8_RtFsThreadStart
//   03E4C_RtFsThreadTerminate
//   03EA4_malloc
//   03EEC_free

// ===== 002CC_start (was 002CC_start.cpp) =====
// rtfssiop 0x2CC start(argc, argv): the module's entry point. Starts RwFSMainRPCThread (priority 11, 4 KB stack)
// and registers the export table. Returns 0 (stay resident) or 1 (unload): 1 when the thread or the registration
// fails or argc is more than 2. With exactly one argument (argc 2) that strtoul reads as non-zero it also sets up a
// SIF command buffer. Clears g_files either way.
#include "rtfssiop.h"
namespace fn_rtfssiop_002CC_start {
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
} // namespace fn_rtfssiop_002CC_start

// ===== 003C4_RwFSMainRPCThread (was 003C4_RwFSMainRPCThread.cpp) =====
// rtfssiop 0x3C4 RwFSMainRPCThread(): makes the three semaphores (g_ioSema, g_eeSema, g_tkSema; g_eeSema is taken at
// once and given back by RwFSIOPInitialise) and the work event flag, starts the read thread (priority 0x7B) and the
// EE transfer thread (0x7A), then serves the "RTF" RPC (id 0x525446, RwFSHandleRPC) until the loop ends. Returns 1
// when either thread could not be made, else 0.
#include "rtfssiop.h"
namespace fn_rtfssiop_003C4_RwFSMainRPCThread {
using namespace rtfssiop;

static constexpr uint32_t RwFSHandleRPC = 0x6B8;
static constexpr uint32_t RwFSReadThread = 0x13F4;
static constexpr uint32_t RwFSEETransferThread = 0xEF0;

IOP_DECOMP(rtfssiop, 0x3C4, RwFSMainRPCThread)
{
    const uint32_t fp = frame(c, 0xC0);
    const uint32_t server = fp + 0x34; // SifRpcServerData_t
    const uint32_t queue = fp + 0x78;  // SifRpcDataQueue_t
    const uint32_t thread = fp + 0x90; // iop_thread_t
    const uint32_t event = fp + 0xA4;  // iop_event_t
    const uint32_t sema = fp + 0xB0;   // iop_sema_t
    call(c, mod(c, stub::sceSifInitRpc), 0);

    st32(c, sema + 0x0, 1);  // attr
    st32(c, sema + 0x8, 1);  // initial count
    st32(c, sema + 0xC, 1);  // max count
    const uint32_t semas[3] = {g_ioSema, g_eeSema, g_tkSema};
    const uint32_t options[3] = {0x22222222, 0x33333333, 0x44444444};
    for (int i = 0; i < 3; ++i)
    {
        st32(c, sema + 0x4, options[i]);
        st32(c, mod(c, semas[i]), call(c, mod(c, stub::CreateSema), sema));
    }
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_eeSema)));

    st32(c, event + 0x0, 2); // attr: multiple waiters
    st32(c, event + 0x4, 0x55555555);
    st32(c, event + 0x8, 0); // initial bits
    st32(c, mod(c, g_workEvent), call(c, mod(c, stub::CreateEventFlag), event));

    st32(c, thread + 0x00, 0x02000000);
    st32(c, thread + 0x0C, 0x1000);
    st32(c, thread + 0x04, 0x66666666);
    st32(c, thread + 0x08, mod(c, RwFSReadThread));
    st32(c, thread + 0x10, 0x7B);
    st32(c, mod(c, g_readThread), call(c, mod(c, stub::CreateThread), thread));
    st32(c, thread + 0x04, 0x77777777);
    st32(c, thread + 0x08, mod(c, RwFSEETransferThread));
    st32(c, thread + 0x10, 0x7A);
    const int32_t eeThread = static_cast<int32_t>(call(c, mod(c, stub::CreateThread), thread));
    st32(c, mod(c, g_eeThread), eeThread);
    if (static_cast<int32_t>(ld32(c, mod(c, g_readThread))) <= 0 || eeThread <= 0)
    {
        ret(c, 1);
        return;
    }
    call(c, mod(c, stub::StartThread), eeThread, 0);
    call(c, mod(c, stub::StartThread), ld32(c, mod(c, g_readThread)), 0);

    call(c, mod(c, stub::sceSifSetRpcQueue), queue, call(c, mod(c, stub::GetThreadId)));
    call(c, mod(c, stub::sceSifRegisterRpc), server, 0x525446, mod(c, RwFSHandleRPC), mod(c, g_rpcBuffer), 0, 0, queue);
    call(c, mod(c, stub::sceSifRpcLoop), queue);
    ret(c, 0);
}
} // namespace fn_rtfssiop_003C4_RwFSMainRPCThread

// ===== 005A4_InitialiseHDD (was 005A4_InitialiseHDD.cpp) =====
// rtfssiop 0x05A4 InitialiseHDD(mountPoint, partition, password): when the file system reads from the HDD
// (device type 3) and it isn't mounted yet, mounts "hdd0:<partition>,<password>" read-only at mountPoint.
// Returns 1, or 0 if the mount failed. Other device types just count as mounted.
// Quirk kept: the name string is not freed when the mount fails.
#include "rtfssiop.h"
namespace fn_rtfssiop_005A4_InitialiseHDD {
using namespace rtfssiop;

static constexpr uint32_t malloc_ = 0x3EA4, free_ = 0x3EEC;

IOP_DECOMP(rtfssiop, 0x05A4, InitialiseHDD)
{
    const uint32_t mountPoint = arg(c, 0), partition = arg(c, 1), password = arg(c, 2);
    frame(c, 0x30);
    if (ld32(c, mod(c, g_hddMounted)) != 0)
    {
        ret(c, 1);
        return;
    }
    if (ld32(c, mod(c, g_deviceType)) == 3)
    {
        uint32_t length = call(c, mod(c, stub::strlen), mod(c, s_hdd0));
        length += call(c, mod(c, stub::strlen), partition);
        length += call(c, mod(c, stub::strlen), password);
        const uint32_t name = call(c, mod(c, malloc_), length + 1);
        call(c, mod(c, stub::strcpy), name, mod(c, s_hdd0));
        call(c, mod(c, stub::strcat), name, partition);
        call(c, mod(c, stub::strcat), name, mod(c, s_comma));
        call(c, mod(c, stub::strcat), name, password);
        if (static_cast<int32_t>(call(c, mod(c, stub::ioman_28), mountPoint, name, 2, 0, 0)) < 0)
        {
            st32(c, mod(c, g_hddMounted), 0);
            ret(c, 0);
            return;
        }
        call(c, mod(c, free_), name);
    }
    st32(c, mod(c, g_hddMounted), 1);
    ret(c, 1);
}
} // namespace fn_rtfssiop_005A4_InitialiseHDD

// ===== 006B8_RwFSHandleRPC (was 006B8_RwFSHandleRPC.cpp) =====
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
namespace fn_rtfssiop_006B8_RwFSHandleRPC {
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
} // namespace fn_rtfssiop_006B8_RwFSHandleRPC

// ===== 00AD0_RwFSCmdHandler (was 00AD0_RwFSCmdHandler.cpp) =====
// rtfssiop 0x0AD0 RwFSCmdHandler(packet, data): SIF command 4 from the EE. The packet's word at +0xC holds a file
// index (low byte) and a type (the rest); type 1 marks that file's transfer as answered.
#include "rtfssiop.h"
namespace fn_rtfssiop_00AD0_RwFSCmdHandler {
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x0AD0, RwFSCmdHandler)
{
    const uint32_t word = ld32(c, arg(c, 0) + 0xC);
    const uint32_t f = ld32(c, mod(c, g_files)) + (word & 0xFF) * 0x90;
    if ((word >> 8) == 1)
        st32(c, f + file::eeAck, 1);
}
} // namespace fn_rtfssiop_00AD0_RwFSCmdHandler

// ===== 00B10_RwFSOpenEE (was 00B10_RwFSOpenEE.cpp) =====
// rtfssiop 0x0B10 RwFSOpenEE(path, device, result): the EE's open request. Takes the first free file slot, resets
// it, and opens path. On success fills result with { handle, size in bytes, size in sectors } and wakes the read
// thread; on failure (no free slot, or the open failed) result->handle is -1. Returns SignalSema's result.
#include "rtfssiop.h"
namespace fn_rtfssiop_00B10_RwFSOpenEE {
using namespace rtfssiop;

static constexpr uint32_t RwFSFlushRingBuffer = 0x2460, RwFSOpenFile = 0x1744;

IOP_DECOMP(rtfssiop, 0x0B10, RwFSOpenEE)
{
    const uint32_t path = arg(c, 0), device = arg(c, 1), result = arg(c, 2);
    frame(c, 0x28);
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_eeSema)));

    const uint32_t files = ld32(c, mod(c, g_files));
    const uint32_t count = ld32(c, mod(c, g_maxFiles));
    uint32_t f = 0, index = 0;
    for (; index < count; index++)
    {
        if (ld32(c, files + index * 0x90 + file::inUse) == 0)
        {
            f = files + index * 0x90;
            break;
        }
    }

    if (f != 0)
    {
        st32(c, f + file::readPending, 0);
        st32(c, f + file::seekPending, 0);
        st32(c, f + file::eeAck, 0);
        st32(c, f + file::async, 0);
        st32(c, f + file::device, device);
        st32(c, f + 0x0C, 1);
        st32(c, f + 0x10, 1);
        call(c, mod(c, RwFSFlushRingBuffer), f + file::ring);
        if (call(c, mod(c, RwFSOpenFile), path, f) != 0)
        {
            st32(c, f + file::self, f);
            st32(c, f + file::handle, index + 1);
            call(c, mod(c, stub::SetEventFlag), ld32(c, mod(c, g_workEvent)), 1);
            ret(c, call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_eeSema))));
            st32(c, result + 0, index + 1);
            st32(c, result + 4, ld32(c, f + file::bytes));
            st32(c, result + 8, ld32(c, f + file::sectors));
            return;
        }
    }
    ret(c, call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_eeSema))));
    st32(c, result, static_cast<uint32_t>(-1));
}
} // namespace fn_rtfssiop_00B10_RwFSOpenEE

// ===== 00C60_RwFSReadEE (was 00C60_RwFSReadEE.cpp) =====
// rtfssiop 0x0C60 RwFSReadEE(handle, sectors, eeAddress): the EE's read request. If the file has no read or seek
// waiting, queues this read and wakes the EE transfer thread (event bit 2) and returns 1; otherwise returns 0.
#include "rtfssiop.h"
namespace fn_rtfssiop_00C60_RwFSReadEE {
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x0C60, RwFSReadEE)
{
    const uint32_t f = fileFromHandle(c, arg(c, 0));
    const uint32_t sectors = arg(c, 1), eeAddress = arg(c, 2);
    frame(c, 0x28);
    uint32_t queued = 0;
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_eeSema)));
    if (ld32(c, f + file::readPending) == 0 && ld32(c, f + file::seekPending) == 0)
    {
        st32(c, f + file::readSectors, sectors);
        st32(c, f + file::readDest, eeAddress);
        st32(c, f + file::readPending, 1);
        call(c, mod(c, stub::SetEventFlag), ld32(c, mod(c, g_workEvent)), 2);
        queued = 1;
    }
    call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_eeSema)));
    ret(c, queued);
}
} // namespace fn_rtfssiop_00C60_RwFSReadEE

// ===== 00D20_RwFSSeekEE (was 00D20_RwFSSeekEE.cpp) =====
// rtfssiop 0x0D20 RwFSSeekEE(handle, offset, whence): the EE's seek request, in sectors (whence 0 = from the
// start, 1 = from the current sector, 2 = back from the end; anything else seeks to 0). A target already in the
// read-ahead ring (after the current sector, before the read position) is reached at once by using up the ring
// and telling the EE; any other target is left for the read thread. Returns 1, or 0 when a read or seek is
// already waiting.
#include "rtfssiop.h"
namespace fn_rtfssiop_00D20_RwFSSeekEE {
using namespace rtfssiop;

static constexpr uint32_t RwFSAdvanceRingBuffer = 0x2478, RwFSEETransferNotifyCompletion = 0x0F94;

IOP_DECOMP(rtfssiop, 0x0D20, RwFSSeekEE)
{
    const uint32_t handle = arg(c, 0);
    const uint32_t f = fileFromHandle(c, handle);
    const int32_t offset = static_cast<int32_t>(arg(c, 1));
    const uint32_t whence = arg(c, 2);
    frame(c, 0x28);
    uint32_t done = 0;
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_eeSema)));
    if (ld32(c, f + file::readPending) == 0 && ld32(c, f + file::seekPending) == 0)
    {
        int32_t target = 0;
        if (whence == 2)
            target = static_cast<int32_t>(ld32(c, f + file::sectors) - offset);
        else if (whence == 0)
            target = offset;
        else if (whence == 1)
            target = static_cast<int32_t>(ld32(c, f + file::readPos) - 1 + offset);

        const int32_t current = static_cast<int32_t>(ld32(c, f + file::readPos));
        if (current < target && target < static_cast<int32_t>(ld32(c, f + file::position)))
        {
            call(c, mod(c, RwFSAdvanceRingBuffer), f + file::ring, target - current);
            const uint32_t now = ld32(c, f + file::readPos);
            st32(c, f + file::readPos, now + (target - now));
            call(c, mod(c, RwFSEETransferNotifyCompletion), handle - 1, ld32(c, f + file::readPos));
        }
        else
        {
            st32(c, f + file::seekPending, 1);
            st32(c, f + file::seekTarget, target);
        }
        call(c, mod(c, stub::SetEventFlag), ld32(c, mod(c, g_workEvent)), 1);
        done = 1;
    }
    call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_eeSema)));
    ret(c, done);
}
} // namespace fn_rtfssiop_00D20_RwFSSeekEE

// ===== 00E94_RwFSCloseEE (was 00E94_RwFSCloseEE.cpp) =====
// rtfssiop 0x0E94 RwFSCloseEE(handle): the EE's close request: closes the file under g_eeSema. Returns
// SignalSema's result.
#include "rtfssiop.h"
namespace fn_rtfssiop_00E94_RwFSCloseEE {
using namespace rtfssiop;

static constexpr uint32_t RwFSCloseFile = 0x1A40;

IOP_DECOMP(rtfssiop, 0x0E94, RwFSCloseEE)
{
    const uint32_t f = fileFromHandle(c, arg(c, 0));
    frame(c, 0x18);
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_eeSema)));
    call(c, mod(c, RwFSCloseFile), f);
    ret(c, call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_eeSema))));
}
} // namespace fn_rtfssiop_00E94_RwFSCloseEE

// ===== 00EF0_RwFSEETransferThread (was 00EF0_RwFSEETransferThread.cpp) =====
// rtfssiop 0x0EF0 RwFSEETransferThread(): the thread that sends file data to the EE. Forever: under g_eeSema,
// finishes the last job and picks the next one; with nothing to do it clears event bit 2 and sleeps until an EE
// read sets it again, otherwise it DMAs the job.
#include "rtfssiop.h"
namespace fn_rtfssiop_00EF0_RwFSEETransferThread {
using namespace rtfssiop;

static constexpr uint32_t RwFSEETransferRequestCompleted = 0x102C, RwFSGetNextEETransferCommand = 0x111C,
                          RwFSTransferToEE = 0x124C;

IOP_DECOMP(rtfssiop, 0x0EF0, RwFSEETransferThread)
{
    const uint32_t fr = frame(c, 0x30);
    const uint32_t bits = fr + 0x18, transfer = fr + 0x1C; // u32 bits; EETransfer transfer
    uint32_t haveJob = 0;
    for (;;)
    {
        call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_eeSema)));
        if (haveJob != 0)
            call(c, mod(c, RwFSEETransferRequestCompleted), transfer);
        haveJob = call(c, mod(c, RwFSGetNextEETransferCommand), transfer);
        if (haveJob == 0)
            call(c, mod(c, stub::ClearEventFlag), ld32(c, mod(c, g_workEvent)), ~2u);
        call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_eeSema)));
        if (haveJob == 0)
            call(c, mod(c, stub::WaitEventFlag), ld32(c, mod(c, g_workEvent)), 2, 0, bits);
        else
            call(c, mod(c, RwFSTransferToEE), transfer);
    }
}
} // namespace fn_rtfssiop_00EF0_RwFSEETransferThread

// ===== 00F94_RwFSEETransferNotifyCompletion (was 00F94_RwFSEETransferNotifyCompletion.cpp) =====
// rtfssiop 0x0F94 RwFSEETransferNotifyCompletion(index, sectorsLeft): tells the EE (SIF command 4) that a read
// of file index has finished, or stopped with sectorsLeft unsent. Waits for the previous message's DMA first and
// retries until SIF takes the packet. Returns the new DMA id.
#include "rtfssiop.h"
namespace fn_rtfssiop_00F94_RwFSEETransferNotifyCompletion {
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x0F94, RwFSEETransferNotifyCompletion)
{
    const uint32_t index = arg(c, 0), sectorsLeft = arg(c, 1);
    frame(c, 0x28);
    if (ld32(c, mod(c, g_doneDmaId)) != 0)
    {
        while (static_cast<int32_t>(call(c, mod(c, stub::sceSifDmaStat), ld32(c, mod(c, g_doneDmaId)))) >= 0)
        {
        }
        st32(c, mod(c, g_doneDmaId), 0);
    }
    st32(c, mod(c, g_doneWord), (index & 0xFF) | (sectorsLeft << 8));
    uint32_t id;
    do
    {
        id = call(c, mod(c, stub::sceSifSendCmd), 4, mod(c, g_donePacket), 0x10, 0, 0, 0);
        st32(c, mod(c, g_doneDmaId), id);
    } while (id == 0);
    ret(c, id);
}
} // namespace fn_rtfssiop_00F94_RwFSEETransferNotifyCompletion

// ===== 0102C_RwFSEETransferRequestCompleted (was 0102C_RwFSEETransferRequestCompleted.cpp) =====
// rtfssiop 0x102C RwFSEETransferRequestCompleted(transfer): book-keeping after a DMA job went to the EE: moves the
// file on, frees the ring slots, and advances the EE read. When the read is finished, or the ring is empty at the
// end of the file, the read is closed and the EE told. Always wakes the read thread (event bit 1); returns
// SetEventFlag's result.
#include "rtfssiop.h"
namespace fn_rtfssiop_0102C_RwFSEETransferRequestCompleted {
using namespace rtfssiop;

static constexpr uint32_t RwFSAdvanceRingBuffer = 0x2478, RwFSEETransferNotifyCompletion = 0x0F94,
                          RwFSFileIsEOF = 0x1B44;

IOP_DECOMP(rtfssiop, 0x102C, RwFSEETransferRequestCompleted)
{
    const uint32_t t = arg(c, 0);
    const uint32_t f = ld32(c, t + xfer::file);
    frame(c, 0x20);
    st32(c, f + file::readPos, ld32(c, f + file::readPos) + ld32(c, t + xfer::sectors));
    call(c, mod(c, RwFSAdvanceRingBuffer), f + file::ring, ld32(c, t + xfer::sectors));
    st32(c, f + file::readSectors, ld32(c, f + file::readSectors) - ld32(c, t + xfer::sectors));
    st32(c, f + file::readDest, ld32(c, f + file::readDest) + (ld32(c, t + xfer::sectors) << 11));

    if (ld32(c, f + file::readSectors) == 0)
    {
        st32(c, f + file::readPending, 0);
        st32(c, f + file::eeAck, 0);
        call(c, mod(c, RwFSEETransferNotifyCompletion), ld32(c, t + xfer::index), 0);
    }
    else if (ld32(c, f + file::ring + ring::free) == ld32(c, mod(c, g_ringSectors)) &&
             call(c, mod(c, RwFSFileIsEOF), f) != 0)
    {
        st32(c, f + file::readPending, 0);
        st32(c, f + file::eeAck, 0);
        call(c, mod(c, RwFSEETransferNotifyCompletion), ld32(c, t + xfer::index), ld32(c, f + file::readSectors));
    }
    ret(c, call(c, mod(c, stub::SetEventFlag), ld32(c, mod(c, g_workEvent)), 1));
}
} // namespace fn_rtfssiop_0102C_RwFSEETransferRequestCompleted

// ===== 0111C_RwFSGetNextEETransferCommand (was 0111C_RwFSGetNextEETransferCommand.cpp) =====
// rtfssiop 0x111C RwFSGetNextEETransferCommand(transfer): finds the first open file with an EE read waiting and
// sectors ready in its ring, and fills transfer with a DMA job for as many of them as the read still needs
// (returns 1). On the way, reads the EE has already answered are closed, and files with an empty ring ask the
// read thread for data. Returns 0 when there is nothing to send.
#include "rtfssiop.h"
namespace fn_rtfssiop_0111C_RwFSGetNextEETransferCommand {
using namespace rtfssiop;

static constexpr uint32_t RwFSEETransferNotifyCompletion = 0x0F94;

IOP_DECOMP(rtfssiop, 0x111C, RwFSGetNextEETransferCommand)
{
    const uint32_t t = arg(c, 0);
    frame(c, 0x20);
    for (int32_t i = 0; i < static_cast<int32_t>(ld32(c, mod(c, g_maxFiles))); i++)
    {
        const uint32_t f = ld32(c, mod(c, g_files)) + i * 0x90;
        if (ld32(c, f + file::inUse) == 0 || ld32(c, f + file::readPending) == 0)
            continue;
        if (ld32(c, f + file::eeAck) != 0)
        {
            st32(c, f + file::eeAck, 0);
            st32(c, f + file::readPending, 0);
            call(c, mod(c, RwFSEETransferNotifyCompletion), i, ld32(c, f + file::readSectors));
            continue;
        }
        const uint32_t ready = ld32(c, mod(c, g_ringSectors)) - ld32(c, f + file::ring + ring::free);
        if (ready == 0)
        {
            st32(c, f + file::wantData, 1);
            call(c, mod(c, stub::SetEventFlag), ld32(c, mod(c, g_workEvent)), 1);
            continue;
        }
        uint32_t sectors = ld32(c, f + file::readSectors);
        if (sectors >= ready)
            sectors = ready;
        st32(c, t + xfer::index, i);
        st32(c, t + xfer::file, f);
        st32(c, t + xfer::start, ld32(c, f + file::ring + ring::read));
        st32(c, t + xfer::sectors, sectors);
        st32(c, t + xfer::dest, ld32(c, f + file::readDest));
        ret(c, 1);
        return;
    }
    ret(c, 0);
}
} // namespace fn_rtfssiop_0111C_RwFSGetNextEETransferCommand

// ===== 0124C_RwFSTransferToEE (was 0124C_RwFSTransferToEE.cpp) =====
// rtfssiop 0x124C RwFSTransferToEE(transfer): DMAs the job's sectors from the file's ring buffer to the EE. A job
// that runs past the end of the ring goes as two DMAs (the end of the ring, then from slot 0); only the last one
// is waited for. Returns the final sceSifDmaStat result (negative: done).
#include "rtfssiop.h"
namespace fn_rtfssiop_0124C_RwFSTransferToEE {
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x124C, RwFSTransferToEE)
{
    const uint32_t t = arg(c, 0);
    const uint32_t fr = frame(c, 0x38);
    const uint32_t oldState1 = fr + 0x20, dma = fr + 0x24, oldState2 = fr + 0x34; // sceSifDmaData dma
    st32(c, dma + 0xC, 0); // dma.attr

    const uint32_t ringSize = ld32(c, mod(c, g_ringSectors));
    const uint32_t start = ld32(c, t + xfer::start);
    if (ringSize < start + ld32(c, t + xfer::sectors))
    {
        const uint32_t bytes = (ringSize - start) << 11;
        st32(c, dma + 0x0, ld32(c, ld32(c, t + xfer::file) + file::buffer) + (start << 11)); // src
        st32(c, dma + 0x4, ld32(c, t + xfer::dest));                                       // dest
        st32(c, dma + 0x8, bytes);                                                         // size
        call(c, mod(c, stub::CpuSuspendIntr), oldState1);
        call(c, mod(c, stub::sceSifSetDma), dma, 1);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, oldState1));
        st32(c, t + xfer::dest, ld32(c, t + xfer::dest) + bytes);
        st32(c, t + xfer::sectors,
             ld32(c, t + xfer::sectors) - (ld32(c, mod(c, g_ringSectors)) - ld32(c, t + xfer::start)));
        st32(c, t + xfer::start, 0);
    }
    st32(c, dma + 0x0, ld32(c, ld32(c, t + xfer::file) + file::buffer) + (ld32(c, t + xfer::start) << 11));
    st32(c, dma + 0x4, ld32(c, t + xfer::dest));
    st32(c, dma + 0x8, ld32(c, t + xfer::sectors) << 11);
    call(c, mod(c, stub::CpuSuspendIntr), oldState2);
    const uint32_t id = call(c, mod(c, stub::sceSifSetDma), dma, 1);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, oldState2));
    uint32_t status;
    do
        status = call(c, mod(c, stub::sceSifDmaStat), id);
    while (static_cast<int32_t>(status) >= 0);
    ret(c, status);
}
} // namespace fn_rtfssiop_0124C_RwFSTransferToEE

// ===== 01370_RwFSEENotifyError (was 01370_RwFSEENotifyError.cpp) =====
// rtfssiop 0x1370 RwFSEENotifyError(code): tells the EE about an error with SIF command 5. Waits for the last
// message's DMA to finish, then sends the 16-byte packet (code at +0xC), retrying until SIF accepts it.
#include "rtfssiop.h"
namespace fn_rtfssiop_01370_RwFSEENotifyError {
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x1370, RwFSEENotifyError)
{
    const uint32_t code = arg(c, 0);
    frame(c, 0x20);
    if (ld32(c, mod(c, g_notifyDmaId)) != 0)
    {
        while (static_cast<int32_t>(call(c, mod(c, stub::sceSifDmaStat), ld32(c, mod(c, g_notifyDmaId)))) >= 0)
        {
        }
        st32(c, mod(c, g_notifyDmaId), 0);
    }
    st32(c, mod(c, g_notifyCode), code);
    uint32_t id;
    do
    {
        id = call(c, mod(c, stub::sceSifSendCmd), 5, mod(c, g_notifyPacket), 0x10, 0, 0, 0);
        st32(c, mod(c, g_notifyDmaId), id);
    } while (id == 0);
    ret(c, id);
}
} // namespace fn_rtfssiop_01370_RwFSEENotifyError

// ===== 013F4_RwFSReadThread (was 013F4_RwFSReadThread.cpp) =====
// rtfssiop 0x13F4 RwFSReadThread(): the thread that reads the disc into the files' rings. Forever: under g_eeSema,
// finishes the last read and picks the next one; with nothing to do it clears event bit 1 and sleeps until it is
// set again, otherwise it reads.
#include "rtfssiop.h"
namespace fn_rtfssiop_013F4_RwFSReadThread {
using namespace rtfssiop;

static constexpr uint32_t RwFSReadRequestCompleted = 0x1498, RwFSGetNextReadCommand = 0x1594, RwFSReadFile = 0x1B5C;

IOP_DECOMP(rtfssiop, 0x13F4, RwFSReadThread)
{
    const uint32_t fr = frame(c, 0x30);
    const uint32_t bits = fr + 0x1C, command = fr + 0x20; // u32 bits; ReadCommand command
    uint32_t haveRead = 0;
    for (;;)
    {
        call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_eeSema)));
        if (haveRead != 0)
            call(c, mod(c, RwFSReadRequestCompleted), command);
        haveRead = call(c, mod(c, RwFSGetNextReadCommand), command);
        if (haveRead == 0)
            call(c, mod(c, stub::ClearEventFlag), ld32(c, mod(c, g_workEvent)), ~1u);
        call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_eeSema)));
        if (haveRead == 0)
            call(c, mod(c, stub::WaitEventFlag), ld32(c, mod(c, g_workEvent)), 1, 0, bits);
        else
            call(c, mod(c, RwFSReadFile), command);
    }
}
} // namespace fn_rtfssiop_013F4_RwFSReadThread

// ===== 01498_RwFSReadRequestCompleted (was 01498_RwFSReadRequestCompleted.cpp) =====
// rtfssiop 0x1498 RwFSReadRequestCompleted(command): book-keeping after the read thread read sectors into a file's
// ring. Ignored when the file was closed since (its close count changed). Otherwise moves the file position on,
// fills the ring slots (the write position goes back to 0 at the end of the ring, it does not wrap the
// remainder), and when the ring still has room or the file has ended, wakes the async file thread if there is one.
// Then wakes the EE transfer thread (event bit 2); returns SetEventFlag's result.
#include "rtfssiop.h"
namespace fn_rtfssiop_01498_RwFSReadRequestCompleted {
using namespace rtfssiop;

static constexpr uint32_t RwFSFileIsEOF = 0x1B44;

IOP_DECOMP(rtfssiop, 0x1498, RwFSReadRequestCompleted)
{
    const uint32_t cmd = arg(c, 0);
    const uint32_t f = ld32(c, cmd + readcmd::file);
    frame(c, 0x18);
    if (ld32(c, cmd + readcmd::closes) != ld32(c, f + file::closes))
        return; // returns nothing

    const uint32_t sectors = ld32(c, cmd + readcmd::sectors);
    st32(c, f + file::position, ld32(c, f + file::position) + sectors);
    st32(c, f + file::ring + ring::free, ld32(c, f + file::ring + ring::free) - sectors);
    st32(c, f + file::ring + ring::write, ld32(c, f + file::ring + ring::write) + sectors);
    if (ld32(c, f + file::ring + ring::write) >= ld32(c, mod(c, g_ringSectors)))
        st32(c, f + file::ring + ring::write, 0);

    bool roomOrEnd = true;
    if (ld32(c, f + file::ring + ring::free) == 0)
        roomOrEnd = call(c, mod(c, RwFSFileIsEOF), f) != 0;
    if (!roomOrEnd)
    {
        // ring full and more file to come
        const uint32_t thread = ld32(c, mod(c, g_asyncThread));
        if (thread != 0xFFFFFFFFu)
            call(c, mod(c, stub::WakeupThread), thread);
    }
    ret(c, call(c, mod(c, stub::SetEventFlag), ld32(c, mod(c, g_workEvent)), 2));
}
} // namespace fn_rtfssiop_01498_RwFSReadRequestCompleted

// ===== 01594_RwFSGetNextReadCommand (was 01594_RwFSGetNextReadCommand.cpp) =====
// rtfssiop 0x1594 RwFSGetNextReadCommand(command): finds the first open file that wants data and makes a disc read
// for it: g_readChunk sectors (fewer at the end of the file) into the ring's write slot (returns 1). A seek the EE
// asked for is done first (ring emptied, EE told). A file whose ring has no room for a chunk, or that is at its end,
// gets no read; if it is an async file at its end, the free count of the file in command (the last one handed out,
// not this one: kept as the original does it) is zeroed and the async thread woken. Returns 0 when nothing wants
// reading.
#include "rtfssiop.h"
namespace fn_rtfssiop_01594_RwFSGetNextReadCommand {
using namespace rtfssiop;

static constexpr uint32_t RwFSFlushRingBuffer = 0x2460, RwFSSeekFile = 0x1AB0, RwFSEETransferNotifyCompletion = 0x0F94,
                          RwFSFileIsEOF = 0x1B44;

IOP_DECOMP(rtfssiop, 0x1594, RwFSGetNextReadCommand)
{
    const uint32_t cmd = arg(c, 0);
    frame(c, 0x20);
    for (int32_t i = 0; i < static_cast<int32_t>(ld32(c, mod(c, g_maxFiles))); i++)
    {
        const uint32_t f = ld32(c, mod(c, g_files)) + i * 0x90;
        if (ld32(c, f + file::inUse) == 0 || ld32(c, f + file::wantData) == 0)
            continue;
        if (ld32(c, f + file::seekPending) != 0)
        {
            call(c, mod(c, RwFSFlushRingBuffer), f + file::ring);
            call(c, mod(c, RwFSSeekFile), f, ld32(c, f + file::seekTarget));
            st32(c, f + file::seekPending, 0);
            call(c, mod(c, RwFSEETransferNotifyCompletion), i, 0);
        }
        if (ld32(c, f + file::ring + ring::free) >= ld32(c, mod(c, g_readChunk)) &&
            call(c, mod(c, RwFSFileIsEOF), f) == 0)
        {
            st32(c, cmd + readcmd::file, f);
            st32(c, cmd + readcmd::sectors, ld32(c, mod(c, g_readChunk)));
            st32(c, cmd + readcmd::closes, ld32(c, f + file::closes));
            st32(c, cmd + readcmd::dest, ld32(c, f + file::buffer) + (ld32(c, f + file::ring + ring::write) << 11));
            const uint32_t left = ld32(c, f + file::sectors) - ld32(c, f + file::position);
            if (left < ld32(c, mod(c, g_readChunk)))
                st32(c, cmd + readcmd::sectors, left);
            if (ld32(c, f + file::keepWanting) == 0)
                st32(c, f + file::wantData, 0);
            ret(c, 1);
            return;
        }
        if (ld32(c, f + file::async) != 0 && call(c, mod(c, RwFSFileIsEOF), f) != 0)
        {
            st32(c, ld32(c, cmd + readcmd::file) + file::ring + ring::free, 0);
            if (ld32(c, mod(c, g_asyncActive)) != 0)
                call(c, mod(c, stub::WakeupThread), ld32(c, mod(c, g_asyncThread)));
        }
    }
    ret(c, 0);
}
} // namespace fn_rtfssiop_01594_RwFSGetNextReadCommand

// ===== 01744_RwFSOpenFile (was 01744_RwFSOpenFile.cpp) =====
// rtfssiop 0x1744 RwFSOpenFile(path, file): opens path into file. Returns 1 on success, 0 on failure.
//   device 2 (disc): "\" is put in front unless path starts with one, ";1" added unless it ends with it, the
//     whole name made upper case and looked up in the TOC.
//   device 1 (host) and 3 (HDD): path gets "host:" or the HDD prefix in front unless it already names a device
//     (has a ':'), then io_open read-only; the size comes from seeking to the end.
//   other devices: fails.
// On success the file is marked in use, at sector 0, its close count goes up and its sector count is the byte size
// rounded up. Paths of 512 characters or more fail at once.
// Quirks kept: device 2 never takes g_ioSema but still signals it at the end; a successful io_open also writes
// the file descriptor over file::handle; an HDD path with no prefix set opens whatever was left in the buffer.
#include "rtfssiop.h"
namespace fn_rtfssiop_01744_RwFSOpenFile {
using namespace rtfssiop;

static constexpr uint32_t RwFSSearchTOC = 0x214C;

IOP_DECOMP(rtfssiop, 0x1744, RwFSOpenFile)
{
    const uint32_t path = arg(c, 0), f = arg(c, 1);
    const uint32_t name = frame(c, 0x220) + 0x20; // char name[512]
    uint32_t ok = 0;
    if (call(c, mod(c, stub::strlen), path) >= 0x200)
    {
        ret(c, 0);
        return;
    }
    if (ld32(c, f + file::device) != 2)
        call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_ioSema)));

    const uint32_t device = ld32(c, f + file::device);
    if (device == 2)
    {
        if (lds8(c, path) != '\\')
            call(c, mod(c, stub::strcpy), name, mod(c, s_backslash));
        else
            st8(c, name, 0);
        call(c, mod(c, stub::strcat), name, path);
        if (lds8(c, path + call(c, mod(c, stub::strlen), path) - 1) != '1' ||
            lds8(c, path + call(c, mod(c, stub::strlen), path) - 2) != ';')
            call(c, mod(c, stub::strcat), name, mod(c, s_version));
        for (uint32_t i = 0; lds8(c, name + i) != 0; i++)
            st8(c, name + i, call(c, mod(c, stub::_toupper), static_cast<int32_t>(lds8(c, name + i))));
        ok = call(c, mod(c, RwFSSearchTOC), name, f);
    }
    else if (device == 3 || device == 1)
    {
        if (call(c, mod(c, stub::strchr), path, ':') == 0)
        {
            if (ld32(c, f + file::device) == 1)
            {
                call(c, mod(c, stub::strcpy), name, mod(c, s_host));
                call(c, mod(c, stub::strcat), name, path);
            }
            else if (ld32(c, f + file::device) == 3 && ld32(c, mod(c, g_hddPrefix)) != 0)
            {
                call(c, mod(c, stub::strcpy), name, ld32(c, mod(c, g_hddPrefix)));
                call(c, mod(c, stub::strcat), name, path);
            }
        }
        else
        {
            call(c, mod(c, stub::strcpy), name, path);
        }
        const int32_t fd = static_cast<int32_t>(call(c, mod(c, stub::io_open), name, 1)); // O_RDONLY
        if (fd > 0)
        {
            st32(c, f + file::fd, fd);
            ok = 1;
            st32(c, f + file::bytes, call(c, mod(c, stub::io_lseek), fd, 0, 2)); // SEEK_END
            st32(c, f + file::handle, fd);
            call(c, mod(c, stub::io_lseek), fd, 0, 0);
        }
    }
    // (the original's "Invalid Device Type" asserts after this can't be reached: device is neither 1 nor 3 there)

    if (ok != 0)
    {
        st32(c, f + file::inUse, 1);
        st32(c, f + file::readPos, 0);
        st32(c, f + file::position, 0);
        st32(c, f + file::closes, ld32(c, f + file::closes) + 1);
        st32(c, f + file::sectors, ld32(c, f + file::bytes) >> 11);
        if ((ld32(c, f + file::bytes) & 0x7FF) != 0)
            st32(c, f + file::sectors, ld32(c, f + file::sectors) + 1);
    }
    call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_ioSema)));
    ret(c, ok);
}
} // namespace fn_rtfssiop_01744_RwFSOpenFile

// ===== 01A40_RwFSCloseFile (was 01A40_RwFSCloseFile.cpp) =====
// rtfssiop 0x1A40 RwFSCloseFile(file): marks the file free and counts the close; files opened through ioman
// (anything but device 2, the raw disc) are also closed there, under the ioman semaphore.
#include "rtfssiop.h"
namespace fn_rtfssiop_01A40_RwFSCloseFile {
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x1A40, RwFSCloseFile)
{
    const uint32_t f = arg(c, 0);
    frame(c, 0x18);
    st32(c, f + file::inUse, 0);
    st32(c, f + file::closes, ld32(c, f + file::closes) + 1);
    // returns nothing: v0 is SignalSema's result, or untouched for the raw disc
    if (ld32(c, f + file::device) == 2)
        return;
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_ioSema)));
    call(c, mod(c, stub::io_close), ld32(c, f + file::fd));
    ret(c, call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_ioSema))));
}
} // namespace fn_rtfssiop_01A40_RwFSCloseFile

// ===== 01AB0_RwFSSeekFile (was 01AB0_RwFSSeekFile.cpp) =====
// rtfssiop 0x1AB0 RwFSSeekFile(file, sector): moves the file to a sector, clamped to 0..size. Files opened
// through ioman are also seeked there (in bytes), under the ioman semaphore.
#include "rtfssiop.h"
namespace fn_rtfssiop_01AB0_RwFSSeekFile {
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x1AB0, RwFSSeekFile)
{
    const uint32_t f = arg(c, 0);
    int32_t sector = static_cast<int32_t>(arg(c, 1));
    frame(c, 0x20);
    const int32_t size = static_cast<int32_t>(ld32(c, f + file::sectors));
    if (size < sector)
        sector = size;
    else if (sector < 0)
        sector = 0;
    st32(c, f + file::position, sector);
    st32(c, f + file::readPos, sector);
    if (ld32(c, f + file::device) == 2)
        return; // returns nothing; v0 untouched
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_ioSema)));
    call(c, mod(c, stub::io_lseek), ld32(c, f + file::fd), static_cast<uint32_t>(sector) << 11, 0);
    ret(c, call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_ioSema))));
}
} // namespace fn_rtfssiop_01AB0_RwFSSeekFile

// ===== 01B44_RwFSFileIsEOF (was 01B44_RwFSFileIsEOF.cpp) =====
// rtfssiop 0x1B44 RwFSFileIsEOF(file): 1 when the file's position has reached its size (in sectors).
#include "rtfssiop.h"
namespace fn_rtfssiop_01B44_RwFSFileIsEOF {
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x1B44, RwFSFileIsEOF)
{
    const uint32_t f = arg(c, 0);
    ret(c, ld32(c, f + file::position) == ld32(c, f + file::sectors) ? 1 : 0);
}
} // namespace fn_rtfssiop_01B44_RwFSFileIsEOF

// ===== 01B5C_RwFSReadFile (was 01B5C_RwFSReadFile.cpp) =====
// rtfssiop 0x1B5C RwFSReadFile(command): does one read for the read thread, under g_ioSema.
// Raw disc files (device 2): sceCdRead at the file's sector, retried until it succeeds. While retrying the EE is
// told what is wrong, once per change: 1 = no disc (then it waits for one), 2 = error 0x20, 3 = error 0x30 or any
// other error except 0x31 (which is retried quietly), 0 = reading again after an error.
// Other files: io_read, unless a non-async file was closed since the command was made.
// Returns SignalSema's result.
#include "rtfssiop.h"
namespace fn_rtfssiop_01B5C_RwFSReadFile {
using namespace rtfssiop;

static constexpr uint32_t RwFSEENotifyError = 0x1370;

IOP_DECOMP(rtfssiop, 0x1B5C, RwFSReadFile)
{
    const uint32_t cmd = arg(c, 0);
    frame(c, 0x20);
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_ioSema)));
    const uint32_t f = ld32(c, cmd + readcmd::file);
    if (ld32(c, f + file::device) == 2)
    {
        uint32_t reported = 0; // last error sent to the EE (only its low byte is looked at)
        uint32_t error;
        do
        {
            if (call(c, mod(c, stub::sceCdDiskReady), 1) == 6) // SCECdNotReady
            {
                call(c, mod(c, RwFSEENotifyError), 1);
                call(c, mod(c, stub::sceCdDiskReady), 0);
                reported = 1;
            }
            const uint32_t file = ld32(c, cmd + readcmd::file);
            if (call(c, mod(c, stub::sceCdRead), ld32(c, file + file::position) + ld32(c, file + file::sector),
                     ld32(c, cmd + readcmd::sectors), ld32(c, cmd + readcmd::dest), mod(c, g_readMode)) == 0)
            {
                error = 1; // request refused: start again
                continue;
            }
            call(c, mod(c, stub::sceCdSync), 0);
            error = call(c, mod(c, stub::sceCdGetError));
            if (error == 0)
            {
                if ((reported & 0xFF) != 0)
                    call(c, mod(c, RwFSEENotifyError), 0);
            }
            else if (error == 0x20)
            {
                if ((reported & 0xFF) != 2)
                {
                    call(c, mod(c, RwFSEENotifyError), 2);
                    reported = 2;
                }
            }
            else if (error != 0x31)
            {
                if ((reported & 0xFF) != 3)
                {
                    call(c, mod(c, RwFSEENotifyError), 3);
                    reported = 3;
                }
            }
        } while (error != 0);
    }
    else if (ld32(c, f + file::async) != 0 || ld32(c, cmd + readcmd::closes) == ld32(c, f + file::closes))
    {
        call(c, mod(c, stub::io_read), ld32(c, f + file::fd), ld32(c, cmd + readcmd::dest),
             ld32(c, cmd + readcmd::sectors) << 11);
    }
    ret(c, call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_ioSema))));
}
} // namespace fn_rtfssiop_01B5C_RwFSReadFile

// ===== 01D00_makeInt (was 01D00_makeInt.cpp) =====
// rtfssiop 0x1D00 _makeInt(offset): the little-endian 32-bit number at g_sectorBuffer + offset (any alignment).
#include "rtfssiop.h"
namespace fn_rtfssiop_01D00_makeInt {
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x1D00, makeInt)
{
    const uint32_t at = mod(c, g_sectorBuffer) + arg(c, 0);
    const uint32_t b0 = ld8(c, at + 0), b1 = ld8(c, at + 1), b2 = ld8(c, at + 2), b3 = ld8(c, at + 3);
    ret(c, (b3 << 24) + ((b2 << 16) + (b0 + (b1 << 8))));
}
} // namespace fn_rtfssiop_01D00_makeInt

// ===== 01D5C_TOCRead (was 01D5C_TOCRead.cpp) =====
// rtfssiop 0x1D5C _TOCRead(count, sector, buffer): reads count sectors from the disc into buffer, asking again
// until sceCdRead accepts the request, then waits for it to finish. Returns sceCdSync's result.
#include "rtfssiop.h"
namespace fn_rtfssiop_01D5C_TOCRead {
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x1D5C, TOCRead)
{
    const uint32_t count = arg(c, 0), sector = arg(c, 1), buffer = arg(c, 2);
    frame(c, 0x20);
    const uint32_t readMode = mod(c, 0x40A8); // sceCdRMode in .data
    while (call(c, mod(c, stub::sceCdRead), sector, count, buffer, readMode) == 0)
    {
    }
    ret(c, call(c, mod(c, stub::sceCdSync), 0));
}
} // namespace fn_rtfssiop_01D5C_TOCRead

// ===== 01DBC_catString (was 01DBC_catString.cpp) =====
// rtfssiop 0x1DBC _catString(dest, first, last): appends the bytes g_sectorBuffer[first..last] (inclusive) to
// the C string at dest, then ends it with a 0. Nothing is appended when last < first.
#include "rtfssiop.h"
namespace fn_rtfssiop_01DBC_catString {
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x1DBC, catString)
{
    uint32_t dest = arg(c, 0);
    int32_t index = static_cast<int32_t>(arg(c, 1));
    const int32_t last = static_cast<int32_t>(arg(c, 2));
    while (ld8(c, dest) != 0)
        dest++;
    while (index <= last)
    {
        st8(c, dest, ld8(c, mod(c, g_sectorBuffer) + index));
        index++;
        dest++;
    }
    st8(c, dest, 0);
}
} // namespace fn_rtfssiop_01DBC_catString

// ===== 01E0C_GetDirDetails (was 01E0C_GetDirDetails.cpp) =====
// rtfssiop 0x1E0C _GetDirDetails(rootSector, rootSectors): reads the disc's ISO 9660 directory tree into the TOC,
// breadth first. Each directory's records are read a sector at a time; "." and ".." are skipped, subdirectories go
// on the queue (their path is the parent's path + name + "\"), files go into g_toc with their directory's path.
// Counts are clamped (0x9F directories, 0x351 files) but not stopped: past the limit the last slot is overwritten.
// Quirk kept: the directory queue holds 8-bit indexes into a stack array and dirNames, and the directory count
// clamp doesn't stop new queue entries. Returns nothing (v0 is the last call's result).
#include "rtfssiop.h"
namespace fn_rtfssiop_01E0C_GetDirDetails {
using namespace rtfssiop;

static constexpr uint32_t TOCRead = 0x1D5C, makeInt = 0x1D00, catString = 0x1DBC;

IOP_DECOMP(rtfssiop, 0x1E0C, GetDirDetails)
{
    const uint32_t fr = frame(c, 0x850);
    // locals the original keeps in its frame
    const uint32_t dirName = fr + 0x3C, size = fr + 0x40, extent = fr + 0x44, nameLast = fr + 0x48,
                   nameFirst = fr + 0x4C;
    const uint32_t queue = fr + 0x50; // struct { u32 sector, sectors; } queue[256]

    st32(c, mod(c, g_dirCount), 1);
    st32(c, queue + 0, arg(c, 0));
    st32(c, queue + 4, arg(c, 1));
    uint32_t queued = 1, next = 0, dirIndex = 0;
    call(c, mod(c, stub::strcpy), mod(c, g_dirNames), mod(c, s_backslash));
    st32(c, mod(c, g_tocCount), 0);

    while (next != queued)
    {
        const uint32_t sector = ld32(c, queue + next * 8 + 0);
        const int32_t sectors = static_cast<int32_t>(ld32(c, queue + next * 8 + 4));
        next++;
        st32(c, dirName, mod(c, g_dirNames) + (dirIndex << 7));
        for (int32_t s = 0; s < sectors; s++)
        {
            call(c, mod(c, TOCRead), 1, sector + s, mod(c, g_sectorBuffer));
            uint32_t at = 0; // offset of this record in the sector
            for (uint32_t record = mod(c, g_sectorBuffer); ld8(c, record) != 0; record = mod(c, g_sectorBuffer) + at)
            {
                st32(c, extent, call(c, mod(c, makeInt), at + 2));
                st32(c, size, call(c, mod(c, makeInt), at + 10));
                const uint32_t nameLen = ld8(c, record + 0x20);
                const bool dot = nameLen == 1 && ld8(c, record + 0x21) == 0;
                const bool dotDot = nameLen == 1 && ld8(c, record + 0x21) == 1;
                if (!dot && !dotDot)
                {
                    st32(c, nameFirst, at + 0x21);
                    st32(c, nameLast, at + 0x20 + nameLen);
                    if (ld8(c, record + 0x19) & 2) // directory
                    {
                        const uint32_t path = mod(c, g_dirNames) + (queued << 7);
                        call(c, mod(c, stub::strcpy), path, ld32(c, dirName));
                        call(c, mod(c, catString), path, ld32(c, nameFirst), ld32(c, nameLast));
                        call(c, mod(c, stub::strcat), path, mod(c, s_backslash));
                        st32(c, queue + queued * 8 + 0, ld32(c, extent));
                        st32(c, queue + queued * 8 + 4, (ld32(c, size) + 0x7FF) >> 11);
                        queued = (queued + 1) & 0xFF;
                        st32(c, mod(c, g_dirCount), ld32(c, mod(c, g_dirCount)) + 1);
                        if (static_cast<int32_t>(ld32(c, mod(c, g_dirCount))) >= 0xA0)
                            st32(c, mod(c, g_dirCount), 0x9F);
                    }
                    else // file
                    {
                        const uint32_t entry = mod(c, g_toc) + ld32(c, mod(c, g_tocCount)) * 0x1C;
                        st32(c, entry + toc::dir, ld32(c, dirName));
                        st32(c, entry + toc::sector, ld32(c, extent));
                        st32(c, entry + toc::size, ld32(c, size));
                        st8(c, entry + toc::name, 0);
                        call(c, mod(c, catString), entry, ld32(c, nameFirst), ld32(c, nameLast));
                        st32(c, mod(c, g_tocCount), ld32(c, mod(c, g_tocCount)) + 1);
                        if (static_cast<int32_t>(ld32(c, mod(c, g_tocCount))) >= 0x352)
                            st32(c, mod(c, g_tocCount), 0x351);
                    }
                }
                at += ld8(c, record);
            }
        }
        dirIndex++;
    }
}
} // namespace fn_rtfssiop_01E0C_GetDirDetails

// ===== 020E4_ReadTOC (was 020E4_ReadTOC.cpp) =====
// rtfssiop 0x20E4 _ReadTOC(): reads the disc's primary volume descriptor (sector 16), finds the root directory
// in it (sector at byte 0x9E, size at byte 0xA6) and reads the whole directory tree into the TOC.
// Returns what _GetDirDetails returned.
#include "rtfssiop.h"
namespace fn_rtfssiop_020E4_ReadTOC {
using namespace rtfssiop;

static constexpr uint32_t TOCRead = 0x1D5C, makeInt = 0x1D00, GetDirDetails = 0x1E0C;

IOP_DECOMP(rtfssiop, 0x20E4, ReadTOC)
{
    frame(c, 0x18);
    call(c, mod(c, TOCRead), 1, 16, mod(c, g_sectorBuffer));
    const uint32_t rootSector = call(c, mod(c, makeInt), 0x9E);
    const uint32_t rootBytes = call(c, mod(c, makeInt), 0xA6);
    const int32_t rootSectors = static_cast<int32_t>(rootBytes + 0x7FF) / 0x800; // rounds up for sizes >= 0
    const uint32_t result = call(c, mod(c, GetDirDetails), rootSector, rootSectors);
    st32(c, mod(c, g_tocRead), 1);
    ret(c, result); // v0 is still GetDirDetails' result
}
} // namespace fn_rtfssiop_020E4_ReadTOC

// ===== 0214C_RwFSSearchTOC (was 0214C_RwFSSearchTOC.cpp) =====
// rtfssiop 0x214C RwFSSearchTOC(path, file): looks path up in the TOC (each entry's directory + name). When found,
// copies its first sector and byte size into file and returns 1; returns 0 when it is not there.
#include "rtfssiop.h"
namespace fn_rtfssiop_0214C_RwFSSearchTOC {
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x214C, RwFSSearchTOC)
{
    const uint32_t path = arg(c, 0), f = arg(c, 1);
    const uint32_t fullName = frame(c, 0x128) + 0x28; // char fullName[256]
    uint32_t entry = mod(c, g_toc);
    for (int32_t i = 0; i < static_cast<int32_t>(ld32(c, mod(c, g_tocCount))); i++, entry += 0x1C)
    {
        call(c, mod(c, stub::strcpy), fullName, ld32(c, entry + toc::dir));
        call(c, mod(c, stub::strcat), fullName, entry + toc::name);
        if (call(c, mod(c, stub::strcmp), fullName, path) == 0)
        {
            st32(c, f + file::sector, ld32(c, entry + toc::sector));
            st32(c, f + file::bytes, ld32(c, entry + toc::size));
            ret(c, 1);
            return;
        }
    }
    ret(c, 0);
}
} // namespace fn_rtfssiop_0214C_RwFSSearchTOC

// ===== 02200_RwFSIOPAsyncInterfaceOpen (was 02200_RwFSIOPAsyncInterfaceOpen.cpp) =====
// rtfssiop 0x2200 RwFSIOPAsyncInterfaceOpen(): opens the async file system (its arguments passed on); 1 if it worked, else 0.
#include "rtfssiop.h"
namespace fn_rtfssiop_02200_RwFSIOPAsyncInterfaceOpen {
using namespace rtfssiop;

static constexpr uint32_t RtFsAsyncFsystemOpen = 0x2F40;

IOP_DECOMP(rtfssiop, 0x2200, RwFSIOPAsyncInterfaceOpen)
{
    frame(c, 0x18);
    ret(c, call(c, mod(c, RtFsAsyncFsystemOpen), arg(c, 0), arg(c, 1), arg(c, 2), arg(c, 3)) != 0 ? 1 : 0);
}
} // namespace fn_rtfssiop_02200_RwFSIOPAsyncInterfaceOpen

// ===== 02220_RwFSIOPAsyncInterfaceClose (was 02220_RwFSIOPAsyncInterfaceClose.cpp) =====
// rtfssiop 0x2220 RwFSIOPAsyncInterfaceClose(): closes the async file system (jumps straight to
// RtFsAsyncFsystemClose, which returns for it).
#include "rtfssiop.h"
namespace fn_rtfssiop_02220_RwFSIOPAsyncInterfaceClose {
using namespace rtfssiop;

static constexpr uint32_t RtFsAsyncFsystemClose = 0x3020;

IOP_DECOMP(rtfssiop, 0x2220, RwFSIOPAsyncInterfaceClose)
{
    ret(c, call(c, mod(c, RtFsAsyncFsystemClose), arg(c, 0), arg(c, 1), arg(c, 2), arg(c, 3)));
}
} // namespace fn_rtfssiop_02220_RwFSIOPAsyncInterfaceClose

// ===== 02228_RwFSIOPInitialise (was 02228_RwFSIOPInitialise.cpp) =====
// rtfssiop 0x2228 RwFSIOPInitialise(const Config *config, uint32_t *tkInterfaceOut): sets the file system up from
// the EE's config block (words 0-3 and 5 into g_config). For the disc it waits until a disc is in (polling once a
// second) and reads the TOC once. Then, with interrupts held off: an optional SIF command buffer (config word 4),
// the SIF command handler (command 4, RwFSCmdHandler), the g_files table on the first call, and (on every call) a
// new ring buffer per EE file and a one-sector buffer per TkSky file. Quirk kept: a second call leaks the old
// buffers. Finally gives back g_eeSema (taken by RwFSMainRPCThread) and
// hands out the TkSky function table. Returns nothing (v0 is SignalSema's result).
#include "rtfssiop.h"
namespace fn_rtfssiop_02228_RwFSIOPInitialise {
using namespace rtfssiop;

static constexpr uint32_t RwFSCmdHandler = 0xAD0;
static constexpr uint32_t ReadTOC = 0x20E4;

IOP_DECOMP(rtfssiop, 0x2228, RwFSIOPInitialise)
{
    const uint32_t config = arg(c, 0);
    const uint32_t tkInterfaceOut = arg(c, 1);
    const uint32_t oldState = frame(c, 0x30) + 0x2C;
    st32(c, mod(c, g_config + 0x0), ld32(c, config + 0x0)); // g_maxFiles
    st32(c, mod(c, g_config + 0x4), ld32(c, config + 0x4)); // g_tkFiles
    st32(c, mod(c, g_config + 0x8), ld32(c, config + 0x8)); // g_ringSectors
    st32(c, mod(c, g_config + 0xC), ld32(c, config + 0xC)); // g_readChunk
    st32(c, mod(c, g_deviceType), ld32(c, config + 0x14));
    st32(c, mod(c, g_doneDmaId), 0);
    st32(c, mod(c, g_notifyDmaId), 0);

    call(c, mod(c, stub::sceCdDiskReady), 0);
    uint32_t diskType = call(c, mod(c, stub::sceCdGetDiskType));
    if (ld32(c, config + 0x14) == 2)
    {
        while (diskType < 2) // no disc yet, or still detecting
        {
            call(c, mod(c, stub::DelayThread), 1000000);
            diskType = call(c, mod(c, stub::sceCdGetDiskType));
        }
        if (ld32(c, mod(c, g_tocRead)) == 0)
            call(c, mod(c, ReadTOC));
    }

    call(c, mod(c, stub::CpuSuspendIntr), oldState);
    if (ld32(c, config + 0x10) != 0)
        call(c, mod(c, stub::sceSifSetCmdBuffer), mod(c, g_cmdBuffer), 2);
    call(c, mod(c, stub::sceSifAddCmdHandler), 4, mod(c, RwFSCmdHandler), mod(c, g_config));
    if (ld32(c, mod(c, g_files)) == 0)
    {
        const int32_t entries = static_cast<int32_t>(ld32(c, mod(c, g_maxFiles)) + ld32(c, mod(c, g_tkFiles)));
        st32(c, mod(c, g_files), call(c, mod(c, stub::AllocSysMemory), 0, entries * 0x90, 0));
    }
    // every call (not just the first) gives every entry a new buffer: the old ones are never freed here
    uint32_t bufferSize = ld32(c, mod(c, g_ringSectors)) << 11;
    for (int32_t i = 0; i < static_cast<int32_t>(ld32(c, mod(c, g_maxFiles)) + ld32(c, mod(c, g_tkFiles))); ++i)
    {
        if (static_cast<uint32_t>(i) == ld32(c, mod(c, g_maxFiles)))
            bufferSize = 0x800; // the TkSky entries buffer one sector
        const uint32_t offset = i * 0x90;
        st32(c, ld32(c, mod(c, g_files)) + offset + file::inUse, 0);
        const uint32_t buffer = call(c, mod(c, stub::AllocSysMemory), 0, bufferSize, 0);
        st32(c, ld32(c, mod(c, g_files)) + offset + file::buffer, buffer);
        st32(c, ld32(c, mod(c, g_files)) + offset + file::closes, 0);
    }
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, oldState));
    call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_eeSema)));
    st32(c, tkInterfaceOut, mod(c, g_tkInterface));
}
} // namespace fn_rtfssiop_02228_RwFSIOPInitialise

// ===== 02460_RwFSFlushRingBuffer (was 02460_RwFSFlushRingBuffer.cpp) =====
// rtfssiop 0x2460 RwFSFlushRingBuffer(ring): empties a ring buffer: both positions to 0, every slot free.
#include "rtfssiop.h"
namespace fn_rtfssiop_02460_RwFSFlushRingBuffer {
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x2460, RwFSFlushRingBuffer)
{
    const uint32_t r = arg(c, 0);
    st32(c, r + ring::read, 0);
    st32(c, r + ring::write, 0);
    st32(c, r + ring::free, ld32(c, mod(c, g_ringSectors)));
}
} // namespace fn_rtfssiop_02460_RwFSFlushRingBuffer

// ===== 02478_RwFSAdvanceRingBuffer (was 02478_RwFSAdvanceRingBuffer.cpp) =====
// rtfssiop 0x2478 RwFSAdvanceRingBuffer(ring, sectors): marks sectors as used up: frees their slots and moves the
// read position on, wrapping once at the ring size.
#include "rtfssiop.h"
namespace fn_rtfssiop_02478_RwFSAdvanceRingBuffer {
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x2478, RwFSAdvanceRingBuffer)
{
    const uint32_t r = arg(c, 0), sectors = arg(c, 1);
    st32(c, r + ring::free, ld32(c, r + ring::free) + sectors);
    st32(c, r + ring::read, ld32(c, r + ring::read) + sectors);
    const uint32_t size = ld32(c, mod(c, g_ringSectors));
    const uint32_t read = ld32(c, r + ring::read);
    if (read >= size)
        st32(c, r + ring::read, read - size);
}
} // namespace fn_rtfssiop_02478_RwFSAdvanceRingBuffer

// ===== 024C0_TkSkyIOPFSystemGetFileHandle (was 024C0_TkSkyIOPFSystemGetFileHandle.cpp) =====
// rtfssiop 0x24C0 TkSkyIOPFSystemGetFileHandle(device, int *handleOut): takes the first free TkSky entry of g_files
// (entries g_maxFiles .. g_maxFiles + g_tkFiles - 1), marks it in use with nothing buffered and returns it; 0 when
// all are taken. *handleOut is always written: the entry's handle, or one past the last entry when none was free.
#include "rtfssiop.h"
namespace fn_rtfssiop_024C0_TkSkyIOPFSystemGetFileHandle {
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
} // namespace fn_rtfssiop_024C0_TkSkyIOPFSystemGetFileHandle

// ===== 02548_TkSkyIOPFSystemOpen (was 02548_TkSkyIOPFSystemOpen.cpp) =====
// rtfssiop 0x2548 TkSkyIOPFSystemOpen(name, mode, callback, cbData, File *reuse): opens a file for IOP-side code.
// Without a callback it opens now (RwFSOpenFile) on a new TkSky entry, or on reuse when given (keeping its device
// and handle), and returns the handle, 0 on failure. With a callback it strips a "hfs:"/"dvd:"/"hdd:" prefix (which
// picks the device), takes an entry and queues an async open (RtFsAsyncFopen), returning 0.
// Quirks kept: no free entry on the sync path returns with g_tkSema still held; on the async path it marks the
// entry async before checking it, so with no free entry it writes 1 to address 4.
#include "rtfssiop.h"
namespace fn_rtfssiop_02548_TkSkyIOPFSystemOpen {
using namespace rtfssiop;

static constexpr uint32_t TkSkyIOPFSystemGetFileHandle = 0x24C0;
static constexpr uint32_t RwFSOpenFile = 0x1744;
static constexpr uint32_t RtFsAsyncFopen = 0x35FC;

IOP_DECOMP(rtfssiop, 0x2548, TkSkyIOPFSystemOpen)
{
    uint32_t name = arg(c, 0);
    const uint32_t mode = arg(c, 1);
    const uint32_t callback = arg(c, 2);
    const uint32_t cbData = arg(c, 3);
    const uint32_t reuse = arg(c, 4);
    const uint32_t handleOut = frame(c, 0x38) + 0x34;

    const uint32_t deviceType = ld32(c, mod(c, g_deviceType));
    uint32_t device = deviceType != 0 ? deviceType : 2;

    if (callback != 0)
    {
        static const uint32_t prefixes[3] = {s_hfs, s_dvd, s_hdd};
        for (int i = 0; i < 3; ++i)
        {
            if (call(c, mod(c, stub::strstr), name, mod(c, prefixes[i])) != 0)
            {
                device = i + 1;
                name += 4;
                break;
            }
        }
        const uint32_t f = call(c, mod(c, TkSkyIOPFSystemGetFileHandle), device, handleOut);
        st32(c, f + file::async, 1);
        if (f != 0)
            call(c, mod(c, RtFsAsyncFopen), name, mode, callback, cbData, device, f);
        ret(c, 0);
        return;
    }

    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_tkSema)));
    uint32_t f = reuse;
    uint32_t handle;
    if (f == 0)
    {
        f = call(c, mod(c, TkSkyIOPFSystemGetFileHandle), device, handleOut);
        if (f == 0)
        {
            ret(c, 0);
            return;
        }
        st32(c, f + file::async, 0);
    }
    else
        device = ld32(c, f + file::device);
    handle = ld32(c, f + file::handle);

    if (call(c, mod(c, RwFSOpenFile), name, f) == 0)
    {
        st32(c, f + file::inUse, 0);
        call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_tkSema)));
        ret(c, 0);
        return;
    }
    call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_tkSema)));
    st32(c, f + file::device, device);
    st32(c, f + file::handle, handle);
    ret(c, ld32(c, f + file::handle));
}
} // namespace fn_rtfssiop_02548_TkSkyIOPFSystemOpen

// ===== 02710_TkSkyIOPFSystemClose (was 02710_TkSkyIOPFSystemClose.cpp) =====
// rtfssiop 0x2710 TkSkyIOPFSystemClose(handle): closes a TkSky file; returns 0, or 9 for a bad handle. An async file
// first has its pending operation cancelled. Quirk kept: a file that is still async after that is closed without
// taking g_tkSema (and stays marked in use), but g_tkSema is signalled either way.
#include "rtfssiop.h"
namespace fn_rtfssiop_02710_TkSkyIOPFSystemClose {
using namespace rtfssiop;

static constexpr uint32_t rtFsAsyncFcancel = 0x3948;
static constexpr uint32_t RwFSCloseFile = 0x1A40;

IOP_DECOMP(rtfssiop, 0x2710, TkSkyIOPFSystemClose)
{
    const int32_t index = static_cast<int32_t>(arg(c, 0)) - 1;
    frame(c, 0x18);
    if (index < 0)
    {
        ret(c, 9);
        return;
    }
    const uint32_t f = ld32(c, mod(c, g_files)) + index * 0x90;
    if (ld32(c, f + file::async) != 0)
        call(c, mod(c, rtFsAsyncFcancel), f, 1);
    if (ld32(c, f + file::async) == 0)
    {
        st32(c, f + file::inUse, 0);
        call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_tkSema)));
    }
    call(c, mod(c, RwFSCloseFile), f);
    call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_tkSema)));
    ret(c, 0);
}
} // namespace fn_rtfssiop_02710_TkSkyIOPFSystemClose

// ===== 027C4_TkSkyIOPFSystemRead (was 027C4_TkSkyIOPFSystemRead.cpp) =====
// rtfssiop 0x27C4 TkSkyIOPFSystemRead(dest, size, count, handle, callback, cbData): reads size * count bytes.
// With a callback it queues an async read (RtFsAsyncFread) and returns 0. Without one it reads now and returns the
// byte count (cut to what is left of the file): first what is left in the buffered sector, then whole sectors
// straight into dest, then one sector into file::buffer for the tail, until done. Returns 0 for a bad handle.
// Quirk kept: the loop always runs once, so a read of 0 bytes (or past the end) still copies with a size of 0 or
// less.
#include "rtfssiop.h"
namespace fn_rtfssiop_027C4_TkSkyIOPFSystemRead {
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
} // namespace fn_rtfssiop_027C4_TkSkyIOPFSystemRead

// ===== 029D8_TkSkyIOPFSystemSeek (was 029D8_TkSkyIOPFSystemSeek.cpp) =====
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
namespace fn_rtfssiop_029D8_TkSkyIOPFSystemSeek {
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
} // namespace fn_rtfssiop_029D8_TkSkyIOPFSystemSeek

// ===== 02B5C_TkSkyIOPFSystemCancel (was 02B5C_TkSkyIOPFSystemCancel.cpp) =====
// rtfssiop 0x2B5C TkSkyIOPFSystemCancel(handle): cancels an async file's pending operation. Does nothing for a
// bad handle or a file that isn't async. Returns nothing (v0 is rtFsAsyncFcancel's result, else as it was).
#include "rtfssiop.h"
namespace fn_rtfssiop_02B5C_TkSkyIOPFSystemCancel {
using namespace rtfssiop;

static constexpr uint32_t rtFsAsyncFcancel = 0x3948;

IOP_DECOMP(rtfssiop, 0x2B5C, TkSkyIOPFSystemCancel)
{
    const int32_t index = static_cast<int32_t>(arg(c, 0)) - 1;
    frame(c, 0x18);
    if (index < 0)
        return;
    const uint32_t f = ld32(c, mod(c, g_files)) + index * 0x90;
    if (ld32(c, f + file::async) != 0)
        ret(c, call(c, mod(c, rtFsAsyncFcancel), f, 0, arg(c, 2), arg(c, 3))); // a2, a3 passed on unchanged
}
} // namespace fn_rtfssiop_02B5C_TkSkyIOPFSystemCancel

// ===== 02BB0_TkSkyIOPFSystemTell (was 02BB0_TkSkyIOPFSystemTell.cpp) =====
// rtfssiop 0x2BB0 TkSkyIOPFSystemTell(handle): the file's position (the async one for async files); 0 for a bad
// handle.
#include "rtfssiop.h"
namespace fn_rtfssiop_02BB0_TkSkyIOPFSystemTell {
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
} // namespace fn_rtfssiop_02BB0_TkSkyIOPFSystemTell

// ===== 02C10_TkSkyIOPFSystemWait (was 02C10_TkSkyIOPFSystemWait.cpp) =====
// rtfssiop 0x2C10 TkSkyIOPFSystemWait(handle): waits for an async file's pending operation. Does nothing for a bad
// handle or a file that isn't async. Returns nothing (v0 is RtFsAsyncFwait's result, else as it was).
#include "rtfssiop.h"
namespace fn_rtfssiop_02C10_TkSkyIOPFSystemWait {
using namespace rtfssiop;

static constexpr uint32_t RtFsAsyncFwait = 0x3A54;

IOP_DECOMP(rtfssiop, 0x2C10, TkSkyIOPFSystemWait)
{
    const int32_t index = static_cast<int32_t>(arg(c, 0)) - 1;
    frame(c, 0x18);
    if (index < 0)
        return;
    const uint32_t f = ld32(c, mod(c, g_files)) + index * 0x90;
    if (ld32(c, f + file::async) != 0)
        ret(c, call(c, mod(c, RtFsAsyncFwait), f, arg(c, 1), arg(c, 2), arg(c, 3))); // a1-a3 passed on unchanged
}
} // namespace fn_rtfssiop_02C10_TkSkyIOPFSystemWait

// ===== 02CA0_ExportNop (was 02CA0_ExportNop.cpp) =====
// rtfssiop 0x2CA0 (no symbol): returns at once. The first five entries of the module's "rtfsiop" export table
// point here (the usual start/stop/reserved slots of an IOP library).
#include "rtfssiop.h"
namespace fn_rtfssiop_02CA0_ExportNop {
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x2CA0, ExportNop)
{
}
} // namespace fn_rtfssiop_02CA0_ExportNop

// ===== 02CA8_RtFsAsyncFThread (was 02CA8_RtFsAsyncFThread.cpp) =====
// rtfssiop 0x2CA8 _RtFsAsyncFThread(): the async file thread. While the async file system is open: takes the oldest
// queued op and runs it through the TkSky interface (open "rb", read, seek), then signals the op done and calls its
// callback(handle, result, errors, op, cbData) unless it was cancelled. errors: 1 short read, 2 open failed,
// 4 seek failed. A failed open calls the callback at once, destroys the op's semaphore and skips the rest.
// Returns 0 once the file system is closed.
#include "rtfssiop.h"
namespace fn_rtfssiop_02CA8_RtFsAsyncFThread {
using namespace rtfssiop;

static constexpr uint32_t QueueWait = 0x3528, QueueGet = 0x33A8, SemaWait = 0x3BD4, SemaSignal = 0x3C34,
                          RtFsSemaphoreDestroy = 0x3B6C, TkSkyOpen = 0x2548, TkSkyRead = 0x27C4, TkSkySeek = 0x29D8;

IOP_DECOMP(rtfssiop, 0x2CA8, RtFsAsyncFThread)
{
    frame(c, 0x30);
    do
    {
        call(c, mod(c, QueueWait), mod(c, g_asyncQueue));
        c.v0 = ld32(c, mod(c, g_asyncActive));
        if (c.v0 == 0)
            continue;
        uint32_t errors = 0, result = 0;
        call(c, mod(c, SemaWait), mod(c, g_queueSemaB));
        const uint32_t op = call(c, mod(c, QueueGet), mod(c, g_asyncQueue), mod(c, g_asyncRequest));
        st32(c, mod(c, g_asyncCurrent), op);
        if (op == 0)
        {
            call(c, mod(c, SemaSignal), mod(c, g_queueSemaB));
            continue;
        }
        call(c, mod(c, SemaSignal), mod(c, g_queueSemaB));

        const uint32_t type = ld32(c, op + fileop::op);
        const uint32_t afile = ld32(c, op + file::self);
        if (type == 5) // read
        {
            c.v0 = 5;
            result = call(c, mod(c, TkSkyRead), ld32(c, op + fileop::addr), 1, ld32(c, op + fileop::size),
                          ld32(c, op + file::handle), 0, 0);
            if (result != ld32(c, op + fileop::size))
                errors |= 1;
            c.v0 = ld32(c, afile + fileop::status) + (result != 0 ? result : 0);
            st32(c, afile + fileop::status, c.v0);
        }
        else if (type == 4) // seek
        {
            c.v0 = 4;
            if (call(c, mod(c, TkSkySeek), ld32(c, op + file::handle), ld32(c, op + fileop::offset), 0, 0, 0) == 0)
            {
                result = ld32(c, op + fileop::offset);
                st32(c, afile + fileop::status, result);
            }
            else
                errors |= 4;
        }
        else if (type == 2) // open
        {
            c.v0 = 2;
            st32(c, afile + file::handle,
                 call(c, mod(c, TkSkyOpen), ld32(c, op + fileop::filename), mod(c, s_rb), 0, 0, afile));
            st32(c, op + fileop::status, 0);
            st32(c, afile + file::async, 1);
            c.v0 = ld32(c, afile + file::handle);
            if (c.v0 == 0)
            {
                errors |= 2;
                c.v0 = ld32(c, op + fileop::callback); // jalr v0
                call(c, c.v0, ld32(c, afile + file::handle), result, errors, ld32(c, op + fileop::op),
                     ld32(c, op + fileop::cbData));
                call(c, mod(c, RtFsSemaphoreDestroy), afile + fileop::done);
                continue;
            }
        }
        else
        {
            ASYNC_ASSERT(c, false, s_invalidFileOp);
        }

        call(c, mod(c, SemaWait), mod(c, g_queueSemaA));
        call(c, mod(c, SemaSignal), afile + fileop::done);
        call(c, mod(c, SemaWait), mod(c, g_queueSemaB));
        c.v0 = ld32(c, mod(c, g_asyncCurrentCb));
        if (c.v0 != 0)
        {
            c.v0 = ld32(c, op + fileop::callback);
            if (c.v0 != 0)
                call(c, c.v0, ld32(c, afile + file::handle), result, errors, ld32(c, op + fileop::op),
                     ld32(c, op + fileop::cbData));
        }
        st32(c, mod(c, g_asyncCurrent), 0);
        call(c, mod(c, SemaSignal), mod(c, g_queueSemaB));
        call(c, mod(c, SemaSignal), mod(c, g_queueSemaA));
    } while (ld32(c, mod(c, g_asyncActive)) != 0);
    ret(c, 0);
}
} // namespace fn_rtfssiop_02CA8_RtFsAsyncFThread

// ===== 02F40_RtFsAsyncFsystemOpen (was 02F40_RtFsAsyncFsystemOpen.cpp) =====
// rtfssiop 0x2F40 RtFsAsyncFsystemOpen(): starts the async file system: makes the op queue and starts the async
// file thread, then switches the semaphores on (g_kernelMode = 2). Returns 1, or 0 (everything undone) on failure.
#include "rtfssiop.h"
namespace fn_rtfssiop_02F40_RtFsAsyncFsystemOpen {
using namespace rtfssiop;

static constexpr uint32_t QueueCreate = 0x309C, QueueDestroy = 0x31C4, RtFsThreadCreate = 0x3CEC,
                          RtFsThreadStart = 0x3DB8, RtFsAsyncFThread = 0x2CA8;

IOP_DECOMP(rtfssiop, 0x2F40, RtFsAsyncFsystemOpen)
{
    frame(c, 0x18);
    ASYNC_ASSERT(c, ld32(c, mod(c, g_asyncActive)) == 0, s_notOpenYet);
    st32(c, mod(c, g_asyncActive), 1);
    c.v0 = 1;
    if (call(c, mod(c, QueueCreate), mod(c, g_asyncQueue)) != 0)
    {
        if (call(c, mod(c, RtFsThreadCreate), mod(c, g_asyncThreadObj), mod(c, RtFsAsyncFThread),
                 ld32(c, mod(c, g_asyncPriority)), 0x1000) != 0 &&
            call(c, mod(c, RtFsThreadStart), mod(c, g_asyncThreadObj), 0) != 0)
        {
            st32(c, mod(c, g_kernelMode), 2);
            st32(c, mod(c, g_asyncThread), ld32(c, mod(c, g_asyncThreadObj) + rtthread::handle));
            ret(c, 1);
            return;
        }
        call(c, mod(c, QueueDestroy), mod(c, g_asyncQueue));
    }
    st32(c, mod(c, g_asyncActive), 0);
    ret(c, 0);
}
} // namespace fn_rtfssiop_02F40_RtFsAsyncFsystemOpen

// ===== 03020_RtFsAsyncFsystemClose (was 03020_RtFsAsyncFsystemClose.cpp) =====
// rtfssiop 0x3020 RtFsAsyncFsystemClose(): stops the async file system: marks it closed, kills the async thread,
// then destroys the op queue. Returns _RtFsAsyncFileOpQueueDestroy's result.
#include "rtfssiop.h"
namespace fn_rtfssiop_03020_RtFsAsyncFsystemClose {
using namespace rtfssiop;

static constexpr uint32_t WaitEmpty = 0x34F4, RtFsThreadTerminate = 0x3E4C, QueueWait = 0x3528,
                          QueueDestroy = 0x31C4;

IOP_DECOMP(rtfssiop, 0x3020, RtFsAsyncFsystemClose)
{
    frame(c, 0x18);
    c.v0 = ld32(c, mod(c, g_asyncActive));
    ASYNC_ASSERT(c, c.v0 != 0, s_isOpen);
    call(c, mod(c, WaitEmpty), mod(c, g_asyncQueue));
    st32(c, mod(c, g_asyncActive), 0);
    call(c, mod(c, RtFsThreadTerminate), mod(c, g_asyncThreadObj));
    call(c, mod(c, QueueWait), mod(c, g_asyncQueue));
    call(c, mod(c, QueueDestroy), mod(c, g_asyncQueue));
}
} // namespace fn_rtfssiop_03020_RtFsAsyncFsystemClose

// ===== 0309C_RtFsAsyncFileOpQueueCreate (was 0309C_RtFsAsyncFileOpQueueCreate.cpp) =====
// rtfssiop 0x309C _RtFsAsyncFileOpQueueCreate(queue): empties the queue and makes its lock and the two global
// queue semaphores. Returns queue, or 0 if a semaphore couldn't be made.
// Quirk kept: on failure it destroys the semaphore that failed as well as the ones before it (asserting each).
#include "rtfssiop.h"
namespace fn_rtfssiop_0309C_RtFsAsyncFileOpQueueCreate {
using namespace rtfssiop;

static constexpr uint32_t RtFsSemaphoreCreate = 0x3AE0, RtFsSemaphoreDestroy = 0x3B6C;

IOP_DECOMP(rtfssiop, 0x309C, RtFsAsyncFileOpQueueCreate)
{
    const uint32_t q = arg(c, 0);
    frame(c, 0x18);
    ASYNC_ASSERT(c, q != 0, s_queue);
    st32(c, q + opqueue::count, 0);
    st32(c, q + opqueue::next, q);
    st32(c, q + opqueue::prev, q);
    const auto destroy = [&](uint32_t sema)
    { ASYNC_ASSERT(c, call(c, mod(c, RtFsSemaphoreDestroy), sema) != 0, s_destroyed); };
    if (call(c, mod(c, RtFsSemaphoreCreate), q + opqueue::lock, 1, 1) == 0)
    {
        destroy(q + opqueue::lock);
    }
    else if (call(c, mod(c, RtFsSemaphoreCreate), mod(c, g_queueSemaA), 1, 1) == 0)
    {
        destroy(mod(c, g_queueSemaA));
        destroy(q + opqueue::lock);
    }
    else if (call(c, mod(c, RtFsSemaphoreCreate), mod(c, g_queueSemaB), 1, 1) == 0)
    {
        destroy(mod(c, g_queueSemaB));
        destroy(mod(c, g_queueSemaA));
        destroy(q + opqueue::lock);
    }
    else
    {
        ret(c, q);
        return;
    }
    ret(c, 0);
}
} // namespace fn_rtfssiop_0309C_RtFsAsyncFileOpQueueCreate

// ===== 031C4_RtFsAsyncFileOpQueueDestroy (was 031C4_RtFsAsyncFileOpQueueDestroy.cpp) =====
// rtfssiop 0x31C4 _RtFsAsyncFileOpQueueDestroy(queue): waits for the queue to empty, then destroys its lock and
// the first global queue semaphore (not the second). Returns RtFsSemaphoreDestroy's result.
#include "rtfssiop.h"
namespace fn_rtfssiop_031C4_RtFsAsyncFileOpQueueDestroy {
using namespace rtfssiop;

static constexpr uint32_t WaitEmpty = 0x34F4, RtFsSemaphoreDestroy = 0x3B6C;

IOP_DECOMP(rtfssiop, 0x31C4, RtFsAsyncFileOpQueueDestroy)
{
    const uint32_t q = arg(c, 0);
    frame(c, 0x18);
    ASYNC_ASSERT(c, q != 0, s_queue);
    call(c, mod(c, WaitEmpty), q);
    call(c, mod(c, RtFsSemaphoreDestroy), q + opqueue::lock);
    call(c, mod(c, RtFsSemaphoreDestroy), mod(c, g_queueSemaA));
}
} // namespace fn_rtfssiop_031C4_RtFsAsyncFileOpQueueDestroy

// ===== 03220_RtFsAsyncFileOpQueueAdd (was 03220_RtFsAsyncFileOpQueueAdd.cpp) =====
// rtfssiop 0x3220 _RtFsAsyncFileOpQueueAdd(queue, op): puts op at the front of the queue, under its lock. Returns
// __rwaSemaphoreSignal's result (the new count when it doesn't signal).
#include "rtfssiop.h"
namespace fn_rtfssiop_03220_RtFsAsyncFileOpQueueAdd {
using namespace rtfssiop;

static constexpr uint32_t SemaWait = 0x3BD4, SemaSignal = 0x3C34;

IOP_DECOMP(rtfssiop, 0x3220, RtFsAsyncFileOpQueueAdd)
{
    const uint32_t q = arg(c, 0), op = arg(c, 1);
    frame(c, 0x20);
    ASYNC_ASSERT(c, q != 0, s_queue);
    ASYNC_ASSERT(c, op != 0, s_file);
    call(c, mod(c, SemaWait), q + opqueue::lock);
    const uint32_t node = op + fileop::node;
    st32(c, node + 0, ld32(c, q + opqueue::next)); // node->next
    st32(c, node + 4, q);                          // node->prev
    st32(c, ld32(c, q + opqueue::next) + 4, node); // old first ->prev
    st32(c, q + opqueue::next, node);
    const uint32_t count = ld32(c, q + opqueue::count) + 1;
    st32(c, q + opqueue::count, count);
    c.v0 = count; // still in v0 at the call: returned when the signal is skipped (g_kernelMode != 2)
    call(c, mod(c, SemaSignal), q + opqueue::lock);
}
} // namespace fn_rtfssiop_03220_RtFsAsyncFileOpQueueAdd

// ===== 032C8_RtFsAsyncFileOpQueueRemove (was 032C8_RtFsAsyncFileOpQueueRemove.cpp) =====
// rtfssiop 0x32C8 _RtFsAsyncFileOpQueueRemove(queue, op): takes op out of the queue, under its lock. Returns 1 if it
// was there, else 0. It walks the whole list even after finding it (following the removed node's own next).
#include "rtfssiop.h"
namespace fn_rtfssiop_032C8_RtFsAsyncFileOpQueueRemove {
using namespace rtfssiop;

static constexpr uint32_t SemaWait = 0x3BD4, SemaSignal = 0x3C34;

IOP_DECOMP(rtfssiop, 0x32C8, RtFsAsyncFileOpQueueRemove)
{
    const uint32_t q = arg(c, 0), op = arg(c, 1);
    frame(c, 0x20);
    uint32_t found = 0;
    ASYNC_ASSERT(c, q != 0, s_queue);
    ASYNC_ASSERT(c, op != 0, s_file);
    call(c, mod(c, SemaWait), q + opqueue::lock);
    for (uint32_t node = ld32(c, q + opqueue::next); node != q; node = ld32(c, node + 0))
    {
        if (node - fileop::node == op)
        {
            found = 1;
            st32(c, ld32(c, node + 4) + 0, ld32(c, node + 0)); // prev->next = next
            st32(c, ld32(c, node + 0) + 4, ld32(c, node + 4)); // next->prev = prev
            st32(c, q + opqueue::count, ld32(c, q + opqueue::count) - 1);
        }
    }
    call(c, mod(c, SemaSignal), q + opqueue::lock);
    ret(c, found);
}
} // namespace fn_rtfssiop_032C8_RtFsAsyncFileOpQueueRemove

// ===== 033A8_RtFsAsyncFileOpQueueGet (was 033A8_RtFsAsyncFileOpQueueGet.cpp) =====
// rtfssiop 0x33A8 _RtFsAsyncFileOpQueueGet(queue, request): takes the oldest op (the back of the queue) out, under
// its lock, and copies its nine request words (op+0x64) into request. Returns the op, or 0 if the queue was empty.
#include "rtfssiop.h"
namespace fn_rtfssiop_033A8_RtFsAsyncFileOpQueueGet {
using namespace rtfssiop;

static constexpr uint32_t SemaWait = 0x3BD4, SemaSignal = 0x3C34;

IOP_DECOMP(rtfssiop, 0x33A8, RtFsAsyncFileOpQueueGet)
{
    const uint32_t q = arg(c, 0), out = arg(c, 1);
    const uint32_t copy = frame(c, 0x48) + 0x24; // u32 copy[9]
    ASYNC_ASSERT(c, q != 0, s_queue);
    call(c, mod(c, SemaWait), q + opqueue::lock);
    if (ld32(c, q + opqueue::count) == 0)
    {
        call(c, mod(c, SemaSignal), q + opqueue::lock);
        ret(c, 0);
        return;
    }
    const uint32_t node = ld32(c, q + opqueue::prev);
    const uint32_t op = node - fileop::node;
    for (uint32_t i = 0; i < 9; i++)
        st32(c, copy + 4 * i, ld32(c, op + fileop::request + 4 * i));
    st32(c, ld32(c, node + 4) + 0, ld32(c, node + 0)); // prev->next = next
    st32(c, ld32(c, node + 0) + 4, ld32(c, node + 4)); // next->prev = prev
    st32(c, node + 4, 0);
    st32(c, node + 0, 0);
    st32(c, q + opqueue::count, ld32(c, q + opqueue::count) - 1);
    static const uint32_t order[9] = {2, 6, 5, 7, 1, 8, 4, 3, 0}; // the order the original stores them in
    for (uint32_t i : order)
        st32(c, out + 4 * i, ld32(c, copy + 4 * i));
    call(c, mod(c, SemaSignal), q + opqueue::lock);
    ret(c, op);
}
} // namespace fn_rtfssiop_033A8_RtFsAsyncFileOpQueueGet

// ===== 034F4_RtFsAsyncFileOpQueueWaitEmpty (was 034F4_RtFsAsyncFileOpQueueWaitEmpty.cpp) =====
// rtfssiop 0x34F4 _RtFsAsyncFileOpQueueWaitEmpty(queue): only checks queue isn't 0; it doesn't wait for anything.
// Returns nothing.
#include "rtfssiop.h"
namespace fn_rtfssiop_034F4_RtFsAsyncFileOpQueueWaitEmpty {
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x34F4, RtFsAsyncFileOpQueueWaitEmpty)
{
    frame(c, 0x18);
    ASYNC_ASSERT(c, arg(c, 0) != 0, s_queue);
}
} // namespace fn_rtfssiop_034F4_RtFsAsyncFileOpQueueWaitEmpty

// ===== 03528_RtFsAsyncFileOpQueueWait (was 03528_RtFsAsyncFileOpQueueWait.cpp) =====
// rtfssiop 0x3528 _RtFsAsyncFileOpQueueWait(queue): takes and gives back the queue's lock (both branches of its
// count test do the same). Returns __rwaSemaphoreSignal's result (the count when it doesn't signal).
#include "rtfssiop.h"
namespace fn_rtfssiop_03528_RtFsAsyncFileOpQueueWait {
using namespace rtfssiop;

static constexpr uint32_t SemaWait = 0x3BD4, SemaSignal = 0x3C34;

IOP_DECOMP(rtfssiop, 0x3528, RtFsAsyncFileOpQueueWait)
{
    const uint32_t q = arg(c, 0);
    frame(c, 0x18);
    ASYNC_ASSERT(c, q != 0, s_queue);
    call(c, mod(c, SemaWait), q + opqueue::lock);
    c.v0 = ld32(c, q + opqueue::count); // still in v0 at the call: returned when the signal is skipped
    call(c, mod(c, SemaSignal), q + opqueue::lock);
}
} // namespace fn_rtfssiop_03528_RtFsAsyncFileOpQueueWait

// ===== 03598_RtFsAsyncFileOpQueueFileOpWait (was 03598_RtFsAsyncFileOpQueueFileOpWait.cpp) =====
// rtfssiop 0x3598 _RtFsAsyncFileOpQueueFileOpWait(queue, op): waits on the op's done semaphore. Returns
// _rtFsSemaphoreWait's result.
#include "rtfssiop.h"
namespace fn_rtfssiop_03598_RtFsAsyncFileOpQueueFileOpWait {
using namespace rtfssiop;

static constexpr uint32_t SemaWait = 0x3BD4;

IOP_DECOMP(rtfssiop, 0x3598, RtFsAsyncFileOpQueueFileOpWait)
{
    const uint32_t op = arg(c, 1);
    frame(c, 0x18);
    ASYNC_ASSERT(c, arg(c, 0) != 0, s_queue);
    ASYNC_ASSERT(c, op != 0, s_file);
    call(c, mod(c, SemaWait), op + fileop::done);
}
} // namespace fn_rtfssiop_03598_RtFsAsyncFileOpQueueFileOpWait

// ===== 035FC_RtFsAsyncFopen (was 035FC_RtFsAsyncFopen.cpp) =====
// rtfssiop 0x35FC RtFsAsyncFopen(filename, mode, callback, cbData, device, afile): queues an async open of filename
// into afile (a g_files entry). With no afile, or if its done semaphore can't be made, calls
// callback(afile, 0, 2, afile->op, cbData) at once instead. mode is only checked for 0. Returns the last call's
// result.
#include <initializer_list>
#include "rtfssiop.h"
namespace fn_rtfssiop_035FC_RtFsAsyncFopen {
using namespace rtfssiop;

static constexpr uint32_t RtFsSemaphoreCreate = 0x3AE0, QueueAdd = 0x3220;

IOP_DECOMP(rtfssiop, 0x35FC, RtFsAsyncFopen)
{
    const uint32_t filename = arg(c, 0), mode = arg(c, 1), callback = arg(c, 2), cbData = arg(c, 3);
    const uint32_t device = arg(c, 4), afile = arg(c, 5);
    frame(c, 0x30);
    ASYNC_ASSERT(c, filename != 0, s_filename);
    ASYNC_ASSERT(c, mode != 0, s_mode);
    ASYNC_ASSERT(c, callback != 0, s_callback);
    if (afile != 0)
    {
        st32(c, afile + file::self, afile);
        for (uint32_t field : {fileop::op, fileop::filename, fileop::offset, fileop::size, fileop::addr,
                               fileop::callback, fileop::cbData, fileop::node + 4, fileop::node + 0, fileop::status})
            st32(c, afile + field, 0);
        if (call(c, mod(c, RtFsSemaphoreCreate), afile + fileop::done, 0, 1) != 0)
        {
            st32(c, afile + fileop::callback, callback);
            st32(c, afile + fileop::cbData, cbData);
            st32(c, afile + fileop::filename, filename);
            st32(c, afile + fileop::op, 2);
            st32(c, afile + file::async, 1);
            st32(c, afile + file::device, device);
            call(c, mod(c, QueueAdd), mod(c, g_asyncQueue), afile);
            return;
        }
    }
    // reads afile->op even when afile is 0 (IOP address 0x64)
    call(c, callback, afile, 0, 2, ld32(c, afile + fileop::op), cbData);
}
} // namespace fn_rtfssiop_035FC_RtFsAsyncFopen

// ===== 03768_RtFsAsyncFread (was 03768_RtFsAsyncFread.cpp) =====
// rtfssiop 0x3768 RtFsAsyncFread(afile, addr, size, callback, cbData): waits for afile's last op to finish, then
// queues a read of size bytes into addr. Returns _RtFsAsyncFileOpQueueAdd's result.
#include "rtfssiop.h"
namespace fn_rtfssiop_03768_RtFsAsyncFread {
using namespace rtfssiop;

static constexpr uint32_t FileOpWait = 0x3598, QueueAdd = 0x3220;

IOP_DECOMP(rtfssiop, 0x3768, RtFsAsyncFread)
{
    const uint32_t afile = arg(c, 0), addr = arg(c, 1), size = arg(c, 2), callback = arg(c, 3);
    frame(c, 0x28);
    ASYNC_ASSERT(c, afile != 0, s_file);
    ASYNC_ASSERT(c, ld32(c, afile + file::handle) != 0, s_afileFile);
    ASYNC_ASSERT(c, addr != 0, s_addr);
    ASYNC_ASSERT(c, size != 0, s_size);
    ASYNC_ASSERT(c, callback != 0, s_callback);
    call(c, mod(c, FileOpWait), mod(c, g_asyncQueue), afile);
    st32(c, afile + fileop::op, 5);
    st32(c, afile + fileop::addr, addr);
    st32(c, afile + fileop::size, size);
    st32(c, afile + fileop::callback, callback);
    st32(c, afile + fileop::cbData, arg(c, 4));
    call(c, mod(c, QueueAdd), mod(c, g_asyncQueue), afile);
}
} // namespace fn_rtfssiop_03768_RtFsAsyncFread

// ===== 0388C_RtFsAsyncFseek (was 0388C_RtFsAsyncFseek.cpp) =====
// rtfssiop 0x388C RtFsAsyncFseek(afile, offset, whence, callback): waits for afile's last op to finish, then queues
// a seek. Returns _RtFsAsyncFileOpQueueAdd's result.
#include "rtfssiop.h"
namespace fn_rtfssiop_0388C_RtFsAsyncFseek {
using namespace rtfssiop;

static constexpr uint32_t FileOpWait = 0x3598, QueueAdd = 0x3220;

IOP_DECOMP(rtfssiop, 0x388C, RtFsAsyncFseek)
{
    const uint32_t afile = arg(c, 0), offset = arg(c, 1), whence = arg(c, 2), callback = arg(c, 3);
    frame(c, 0x28);
    ASYNC_ASSERT(c, afile != 0, s_file);
    ASYNC_ASSERT(c, ld32(c, afile + file::handle) != 0, s_fileFile);
    call(c, mod(c, FileOpWait), mod(c, g_asyncQueue), afile);
    st32(c, afile + fileop::op, 4);
    st32(c, afile + fileop::offset, offset);
    st32(c, afile + fileop::callback, whence);
    st32(c, afile + fileop::cbData, callback);
    call(c, mod(c, QueueAdd), mod(c, g_asyncQueue), afile);
}
} // namespace fn_rtfssiop_0388C_RtFsAsyncFseek

// ===== 03948_rtFsAsyncFcancel (was 03948_rtFsAsyncFcancel.cpp) =====
// rtfssiop 0x3948 rtFsAsyncFcancel(afile, wait): cancels afile's op. If it was still queued it is taken out and its
// done semaphore signalled; if the async thread is running it, its callback is cleared so it won't be called.
// With wait set, then waits for the op as RtFsAsyncFwait does. Returns the last call's result.
#include "rtfssiop.h"
namespace fn_rtfssiop_03948_rtFsAsyncFcancel {
using namespace rtfssiop;

static constexpr uint32_t SemaWait = 0x3BD4, SemaSignal = 0x3C34, QueueRemove = 0x32C8, RtFsAsyncFwait = 0x3A54;

IOP_DECOMP(rtfssiop, 0x3948, rtFsAsyncFcancel)
{
    const uint32_t afile = arg(c, 0), wait = arg(c, 1);
    frame(c, 0x20);
    ASYNC_ASSERT(c, afile != 0, s_file);
    ASYNC_ASSERT(c, ld32(c, afile + file::handle) != 0, s_afileFile);
    call(c, mod(c, SemaWait), mod(c, g_queueSemaA));
    if (call(c, mod(c, QueueRemove), mod(c, g_asyncQueue), afile) == 0)
    {
        call(c, mod(c, SemaWait), mod(c, g_queueSemaB));
        c.v0 = ld32(c, mod(c, g_asyncCurrent)); // v0 holds the last of these loads at the signal below
        if (afile == c.v0)
        {
            c.v0 = ld32(c, mod(c, g_asyncCurrentCb));
            if (ld32(c, afile + fileop::callback) == c.v0)
                st32(c, mod(c, g_asyncCurrentCb), 0);
        }
        call(c, mod(c, SemaSignal), mod(c, g_queueSemaB));
    }
    else
    {
        call(c, mod(c, SemaSignal), afile + fileop::done);
    }
    call(c, mod(c, SemaSignal), mod(c, g_queueSemaA));
    if (wait != 0)
        call(c, mod(c, RtFsAsyncFwait), afile);
}
} // namespace fn_rtfssiop_03948_rtFsAsyncFcancel

// ===== 03A54_RtFsAsyncFwait (was 03A54_RtFsAsyncFwait.cpp) =====
// rtfssiop 0x3A54 RtFsAsyncFwait(afile): waits until afile's op is done (takes and gives back its done semaphore),
// then passes through the queue semaphore the same way. Returns the last call's result.
#include "rtfssiop.h"
namespace fn_rtfssiop_03A54_RtFsAsyncFwait {
using namespace rtfssiop;

static constexpr uint32_t SemaWait = 0x3BD4, SemaSignal = 0x3C34;

IOP_DECOMP(rtfssiop, 0x3A54, RtFsAsyncFwait)
{
    const uint32_t afile = arg(c, 0);
    frame(c, 0x18);
    ASYNC_ASSERT(c, afile != 0, s_file);
    ASYNC_ASSERT(c, ld32(c, afile + file::handle) != 0, s_afileFile);
    c.v0 = ld32(c, afile + file::handle); // the assert loaded it into v0; the semaphore calls may hand it back
    call(c, mod(c, SemaWait), afile + fileop::done);
    call(c, mod(c, SemaSignal), afile + fileop::done);
    call(c, mod(c, SemaWait), mod(c, g_queueSemaA));
    call(c, mod(c, SemaSignal), mod(c, g_queueSemaA));
}
} // namespace fn_rtfssiop_03A54_RtFsAsyncFwait

// ===== 03AE0_RtFsSemaphoreCreate (was 03AE0_RtFsSemaphoreCreate.cpp) =====
// rtfssiop 0x3AE0 RtFsSemaphoreCreate(sema, initial, max): makes an IOP semaphore into sema->id. Returns sema,
// or 0 when CreateSema failed (id <= 0).
#include "rtfssiop.h"
namespace fn_rtfssiop_03AE0_RtFsSemaphoreCreate {
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x3AE0, RtFsSemaphoreCreate)
{
    const uint32_t sema = arg(c, 0), initial = arg(c, 1), max = arg(c, 2);
    const uint32_t params = frame(c, 0x30) + 0x20; // iop_sema_t: attr, option (left unset), initial, max
    RWASSERT(c, sema != 0, s_sema);
    st32(c, params + 0x0, 1);
    st32(c, params + 0x8, initial);
    st32(c, params + 0xC, max);
    st32(c, sema, call(c, mod(c, stub::CreateSema), params));
    ret(c, static_cast<int32_t>(ld32(c, sema)) > 0 ? sema : 0);
}
} // namespace fn_rtfssiop_03AE0_RtFsSemaphoreCreate

// ===== 03B6C_RtFsSemaphoreDestroy (was 03B6C_RtFsSemaphoreDestroy.cpp) =====
// rtfssiop 0x3B6C RtFsSemaphoreDestroy(sema): deletes the semaphore. On success sets sema->id to -1 and
// returns 1; returns 0 if DeleteSema failed.
#include "rtfssiop.h"
namespace fn_rtfssiop_03B6C_RtFsSemaphoreDestroy {
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x3B6C, RtFsSemaphoreDestroy)
{
    const uint32_t sema = arg(c, 0);
    frame(c, 0x18);
    RWASSERT(c, sema != 0, s_sema);
    if (call(c, mod(c, stub::DeleteSema), ld32(c, sema)) != 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, sema, static_cast<uint32_t>(-1));
    ret(c, 1);
}
} // namespace fn_rtfssiop_03B6C_RtFsSemaphoreDestroy

// ===== 03BD4_rtFsSemaphoreWait (was 03BD4_rtFsSemaphoreWait.cpp) =====
// rtfssiop 0x3BD4 _rtFsSemaphoreWait(sema): WaitSema(sema->id), only when g_kernelMode is 2. Returns nothing
// (v0 is WaitSema's result, else as it was).
#include "rtfssiop.h"
namespace fn_rtfssiop_03BD4_rtFsSemaphoreWait {
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x3BD4, rtFsSemaphoreWait)
{
    const uint32_t sema = arg(c, 0);
    frame(c, 0x18);
    RWASSERT(c, sema != 0, s_sema);
    if (ld32(c, mod(c, g_kernelMode)) == 2)
        ret(c, call(c, mod(c, stub::WaitSema), ld32(c, sema)));
}
} // namespace fn_rtfssiop_03BD4_rtFsSemaphoreWait

// ===== 03C34_rwaSemaphoreSignal (was 03C34_rwaSemaphoreSignal.cpp) =====
// rtfssiop 0x3C34 __rwaSemaphoreSignal(sema): SignalSema(sema->id), only when g_kernelMode is 2. Returns nothing
// (v0 is SignalSema's result, else as it was).
#include "rtfssiop.h"
namespace fn_rtfssiop_03C34_rwaSemaphoreSignal {
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x3C34, rwaSemaphoreSignal)
{
    const uint32_t sema = arg(c, 0);
    frame(c, 0x18);
    RWASSERT(c, sema != 0, s_sema);
    if (ld32(c, mod(c, g_kernelMode)) == 2)
        ret(c, call(c, mod(c, stub::SignalSema), ld32(c, sema)));
}
} // namespace fn_rtfssiop_03C34_rwaSemaphoreSignal

// ===== 03C94_RtFsThreadFunc (was 03C94_RtFsThreadFunc.cpp) =====
// rtfssiop 0x3C94 _RtFsThreadFunc(thread): every RtFs thread starts here: runs thread->func(thread->param),
// then ExitThread. Returns ExitThread's result if it ever comes back.
#include "rtfssiop.h"
namespace fn_rtfssiop_03C94_RtFsThreadFunc {
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x3C94, RtFsThreadFunc)
{
    const uint32_t thread = arg(c, 0);
    frame(c, 0x18);
    RWASSERT(c, thread != 0, s_param);
    // a1-a3 reach the thread function unchanged; v0 holds its address (jalr v0)
    c.v0 = ld32(c, thread + rtthread::func);
    call(c, ld32(c, thread + rtthread::func), ld32(c, thread + rtthread::param), arg(c, 1), arg(c, 2), arg(c, 3));
    ret(c, call(c, mod(c, stub::ExitThread)));
}
} // namespace fn_rtfssiop_03C94_RtFsThreadFunc

// ===== 03CEC_RtFsThreadCreate (was 03CEC_RtFsThreadCreate.cpp) =====
// rtfssiop 0x3CEC _RtFsThreadCreate(thread, func, priority, stackSize): creates an IOP thread (attr TH_C) that
// will run func through _RtFsThreadFunc. Returns thread, or 0 when CreateThread failed (handle <= 0).
#include "rtfssiop.h"
namespace fn_rtfssiop_03CEC_RtFsThreadCreate {
using namespace rtfssiop;

static constexpr uint32_t RtFsThreadFunc = 0x3C94;

IOP_DECOMP(rtfssiop, 0x3CEC, RtFsThreadCreate)
{
    const uint32_t thread = arg(c, 0), func = arg(c, 1), priority = arg(c, 2), stackSize = arg(c, 3);
    const uint32_t params = frame(c, 0x40) + 0x2C; // iop_thread_t: attr, option, thread, stacksize, priority
    RWASSERT(c, thread != 0, s_thread);
    RWASSERT(c, func != 0, s_threadFunc);
    st32(c, params + 0x00, 0x02000000); // TH_C
    st32(c, params + 0x08, mod(c, RtFsThreadFunc));
    st32(c, params + 0x10, priority);
    st32(c, params + 0x0C, stackSize);
    st32(c, params + 0x04, thread);     // option: _RtFsThreadFunc gets the RtFsThread
    st32(c, thread + rtthread::handle, call(c, mod(c, stub::CreateThread), params));
    st32(c, thread + rtthread::func, func);
    ret(c, static_cast<int32_t>(ld32(c, thread + rtthread::handle)) > 0 ? thread : 0);
}
} // namespace fn_rtfssiop_03CEC_RtFsThreadCreate

// ===== 03DB8_RtFsThreadStart (was 03DB8_RtFsThreadStart.cpp) =====
// rtfssiop 0x3DB8 _RtFsThreadStart(thread, param): stores param and starts the thread (StartThread hands it the
// RtFsThread). Returns thread, or 0 when StartThread failed.
#include "rtfssiop.h"
namespace fn_rtfssiop_03DB8_RtFsThreadStart {
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x3DB8, RtFsThreadStart)
{
    const uint32_t thread = arg(c, 0), param = arg(c, 1);
    frame(c, 0x20);
    RWASSERT(c, thread != 0, s_thread);
    RWASSERT(c, static_cast<int32_t>(ld32(c, thread + rtthread::handle)) > 0, s_threadHandle);
    st32(c, thread + rtthread::param, param);
    ret(c, call(c, mod(c, stub::StartThread), ld32(c, thread + rtthread::handle), thread) != 0 ? 0 : thread);
}
} // namespace fn_rtfssiop_03DB8_RtFsThreadStart

// ===== 03E4C_RtFsThreadTerminate (was 03E4C_RtFsThreadTerminate.cpp) =====
// rtfssiop 0x3E4C RtFsThreadTerminate(thread): stops and deletes the thread. Returns DeleteThread's result.
#include "rtfssiop.h"
namespace fn_rtfssiop_03E4C_RtFsThreadTerminate {
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x3E4C, RtFsThreadTerminate)
{
    const uint32_t thread = arg(c, 0);
    frame(c, 0x18);
    RWASSERT(c, thread != 0, s_thread);
    call(c, mod(c, stub::TerminateThread), ld32(c, thread + rtthread::handle));
    ret(c, call(c, mod(c, stub::DeleteThread), ld32(c, thread + rtthread::handle)));
}
} // namespace fn_rtfssiop_03E4C_RtFsThreadTerminate

// ===== 03EA4_malloc (was 03EA4_malloc.cpp) =====
// rtfssiop 0x3EA4 malloc(size): AllocSysMemory(0 = first fit, size, 0) with interrupts held off around it.
#include "rtfssiop.h"
namespace fn_rtfssiop_03EA4_malloc {
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x3EA4, malloc)
{
    const uint32_t size = arg(c, 0);
    const uint32_t oldState = frame(c, 0x20) + 0x1C; // int oldState
    call(c, mod(c, stub::CpuSuspendIntr), oldState);
    const uint32_t block = call(c, mod(c, stub::AllocSysMemory), 0, size, 0);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, oldState));
    ret(c, block);
}
} // namespace fn_rtfssiop_03EA4_malloc

// ===== 03EEC_free (was 03EEC_free.cpp) =====
// rtfssiop 0x3EEC free(block): FreeSysMemory(block) with interrupts held off around it. Returns
// CpuResumeIntr's result.
#include "rtfssiop.h"
namespace fn_rtfssiop_03EEC_free {
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x3EEC, free)
{
    const uint32_t block = arg(c, 0);
    const uint32_t oldState = frame(c, 0x20) + 0x1C; // int oldState
    call(c, mod(c, stub::CpuSuspendIntr), oldState);
    call(c, mod(c, stub::FreeSysMemory), block);
    ret(c, call(c, mod(c, stub::CpuResumeIntr), ld32(c, oldState)));
}
} // namespace fn_rtfssiop_03EEC_free
