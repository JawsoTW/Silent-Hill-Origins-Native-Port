// rtfssiop.irx (RenderWare file system, IOP side, module "rtfsiop"): offsets of its import stubs and globals.
// Offsets are from the module's start (text at 0, data 0x3F30, bss 0x41F0-0xF950). The function names are the
// module's own (it keeps its symbol table); global names are ours, from how the code uses them.
#pragma once
#include "iop_decomp.h"

namespace rtfssiop
{
    using namespace iop_decomp;

    // Import stubs (jr ra; li zero, ordinal), called like any function.
    namespace stub
    {
        constexpr uint32_t AllocSysMemory         = 0x00014; // sysmem 4
        constexpr uint32_t FreeSysMemory          = 0x0001C; // sysmem 5
        constexpr uint32_t Kprintf                = 0x00024; // sysmem 14
        constexpr uint32_t CpuSuspendIntr         = 0x00048; // intrman 17
        constexpr uint32_t CpuResumeIntr          = 0x00050; // intrman 18
        constexpr uint32_t io_open                = 0x00074; // ioman 4
        constexpr uint32_t io_close               = 0x0007C; // ioman 5
        constexpr uint32_t io_read                = 0x00084; // ioman 6
        constexpr uint32_t io_lseek               = 0x0008C; // ioman 8
        constexpr uint32_t ioman_28               = 0x00094; // ioman 28: used as mount(mountPoint, "hdd0:part,pass", 2, 0, 0)
        constexpr uint32_t RegisterLibraryEntries = 0x000B8; // loadcore 6
        constexpr uint32_t sceSifSetCmdBuffer     = 0x000DC; // sifcmd 8
        constexpr uint32_t sceSifAddCmdHandler    = 0x000E4; // sifcmd 10
        constexpr uint32_t sceSifSendCmd          = 0x000EC; // sifcmd 12
        constexpr uint32_t sceSifInitRpc          = 0x000F4; // sifcmd 14
        constexpr uint32_t sceSifRegisterRpc      = 0x000FC; // sifcmd 17
        constexpr uint32_t sceSifSetRpcQueue      = 0x00104; // sifcmd 19
        constexpr uint32_t sceSifRpcLoop          = 0x0010C; // sifcmd 22
        constexpr uint32_t sceSifSetDma           = 0x00130; // sifman 7
        constexpr uint32_t sceSifDmaStat          = 0x00138; // sifman 8
        constexpr uint32_t _toupper               = 0x0015C; // sysclib 6
        constexpr uint32_t memcpy                 = 0x00164; // sysclib 12
        constexpr uint32_t strcat                 = 0x0016C; // sysclib 20
        constexpr uint32_t strchr                 = 0x00174; // sysclib 21
        constexpr uint32_t strcmp                 = 0x0017C; // sysclib 22
        constexpr uint32_t strcpy                 = 0x00184; // sysclib 23
        constexpr uint32_t strlen                 = 0x0018C; // sysclib 27
        constexpr uint32_t strstr                 = 0x00194; // sysclib 34
        constexpr uint32_t strtoul                = 0x0019C; // sysclib 38
        constexpr uint32_t CreateThread           = 0x001C0; // thbase 4
        constexpr uint32_t DeleteThread           = 0x001C8; // thbase 5
        constexpr uint32_t StartThread            = 0x001D0; // thbase 6
        constexpr uint32_t ExitThread             = 0x001D8; // thbase 8
        constexpr uint32_t TerminateThread        = 0x001E0; // thbase 10
        constexpr uint32_t GetThreadId            = 0x001E8; // thbase 20
        constexpr uint32_t WakeupThread           = 0x001F0; // thbase 25
        constexpr uint32_t iWakeupThread          = 0x001F8; // thbase 26
        constexpr uint32_t DelayThread            = 0x00200; // thbase 33
        constexpr uint32_t CreateEventFlag        = 0x00224; // thevent 4
        constexpr uint32_t SetEventFlag           = 0x0022C; // thevent 6
        constexpr uint32_t ClearEventFlag         = 0x00234; // thevent 8
        constexpr uint32_t WaitEventFlag          = 0x0023C; // thevent 10
        constexpr uint32_t CreateSema             = 0x00260; // thsemap 4
        constexpr uint32_t DeleteSema             = 0x00268; // thsemap 5
        constexpr uint32_t SignalSema             = 0x00270; // thsemap 6
        constexpr uint32_t WaitSema               = 0x00278; // thsemap 8
        constexpr uint32_t sceCdRead              = 0x0029C; // cdvdman 6
        constexpr uint32_t sceCdGetError          = 0x002A4; // cdvdman 8
        constexpr uint32_t sceCdSync              = 0x002AC; // cdvdman 11
        constexpr uint32_t sceCdGetDiskType       = 0x002B4; // cdvdman 12
        constexpr uint32_t sceCdDiskReady         = 0x002BC; // cdvdman 13
    }

    // Globals
    constexpr uint32_t g_tocRead       = 0x41F0; // 1 once the disc's table of contents has been read
    constexpr uint32_t g_dirCount      = 0x41F4; // directories found while reading the TOC (at most 0x9F kept)
    constexpr uint32_t g_tocCount      = 0x41F8; // entries in g_toc (at most 0x351)
    constexpr uint32_t g_hddMounted    = 0x41FC; // the HDD partition has been mounted (or isn't needed)
    constexpr uint32_t g_dirNames      = 0x9F04; // char dirNames[][128]: each directory's full path, "\\..\\"
    constexpr uint32_t g_toc           = 0x420C; // TocEntry[g_tocCount]
    constexpr uint32_t g_sectorBuffer  = 0xEF40; // one 2048-byte disc sector, used while reading the TOC
    constexpr uint32_t g_config        = 0xF740; // the setup block copied from the EE (RwFSIOPInitialise)
    constexpr uint32_t g_ringSectors   = 0xF748; //   its third word: ring buffer size in sectors
    constexpr uint32_t g_readChunk     = 0xF74C; //   its fourth word: sectors the read thread reads at a time
    constexpr uint32_t g_deviceType    = 0xF750; //   its sixth word: 1 host, 2 disc, 3 HDD
    constexpr uint32_t g_tkFiles       = 0xF744; //   its second word: extra g_files entries for the TkSky interface,
                                                 //   after the first g_maxFiles
    constexpr uint32_t g_tkSema        = 0xF770; // semaphore around TkSky (IOP-side) opens and closes
    constexpr uint32_t g_startThread   = 0xF758; // thread id of RwFSMainRPCThread (made by start)
    constexpr uint32_t g_readThread    = 0xF75C; // thread id of RwFSReadThread
    constexpr uint32_t g_eeThread      = 0xF760; // thread id of RwFSEETransferThread
    constexpr uint32_t g_cmdBuffer     = 0xF77C; // SIF command buffer (sceSifSetCmdBuffer, 2 entries)
    constexpr uint32_t g_rpcBuffer     = 0xF7F0; // receive buffer of the "RTF" RPC server (id 0x525446)
    constexpr uint32_t g_exports       = 0x2C64; // the module's export table (library "rtfsiop")
    constexpr uint32_t g_tkInterface   = 0x3F70; // table of the TkSky functions handed to RwFSIOPInitialise's caller
    constexpr uint32_t s_space         = 0x3F94; // " " (passed as strtoul's end pointer by start)
    constexpr uint32_t g_hddPartition  = 0x4204; // HDD partition name string (malloc'd copy, RPC 10), 0 when none
    constexpr uint32_t g_hddPassword   = 0x4208; // HDD partition password string (RPC 11), 0 when none
    constexpr uint32_t g_rpcResult     = 0xF7E0; // the word RwFSHandleRPC sends back to the EE
    constexpr uint32_t g_rpcJumpTable  = 0x3F30; // RwFSHandleRPC's switch table (14 cases)
    constexpr uint32_t s_rpcAssertFormat = 0x3FA4; // "RWASSERT : %s" (RwFSHandleRPC's copy)
    constexpr uint32_t s_hddNames      = 0x3FB4; // "pName && pId && pPasswd"
    constexpr uint32_t s_setupHdd      = 0x3FCC; // "Please Setup the HDD using the EE RtSkyI..."
    constexpr uint32_t s_hfs           = 0x40AC; // "hfs:" (TkSky device prefixes: 1, 2, 3)
    constexpr uint32_t s_dvd           = 0x40B4; // "dvd:"
    constexpr uint32_t s_hdd           = 0x40BC; // "hdd:"
    constexpr uint32_t g_hddPrefix     = 0x4200; // pointer to the HDD path prefix (device 3), 0 when none
    constexpr uint32_t g_readMode      = 0x40A4; // sceCdRMode for file reads {5 tries, 1 = slow spin}
    constexpr uint32_t g_asyncThread   = 0x40C8; // thread id of the async (RtFs) file thread, -1 when none
    constexpr uint32_t g_asyncActive   = 0xF8F0; // the async file system is open
    constexpr uint32_t g_ioSema        = 0xF768; // semaphore around ioman calls
    constexpr uint32_t g_files         = 0xF754; // pointer to the open-file table (0x90 bytes each)

    constexpr uint32_t g_kernelMode    = 0xF944; // semaphores are only used when this is 2
    constexpr uint32_t g_maxFiles      = 0xF740; // g_config word 0: entries in g_files
    constexpr uint32_t g_workEvent     = 0xF764; // event flag that wakes the read thread (bit 1 open/seek, 2 read)
    constexpr uint32_t g_eeSema        = 0xF76C; // semaphore around the EE-side requests (open/read/seek/close)
    constexpr uint32_t g_notifyDmaId   = 0xF778; // SIF DMA id of the last message sent to the EE (0: none)
    constexpr uint32_t g_notifyPacket  = 0xF7C0; // 16-byte SIF command packet for error messages
    constexpr uint32_t g_notifyCode    = 0xF7CC; //   its error code word
    constexpr uint32_t g_doneDmaId     = 0xF774; // SIF DMA id of the last "transfer done" message (0: none)
    constexpr uint32_t g_donePacket    = 0xF7D0; // 16-byte SIF command packet for "transfer done"
    constexpr uint32_t g_doneWord      = 0xF7DC; //   its word: file index (low byte) | sectors left << 8

    // ReadCommand, 0x10 bytes: one disc read for RwFSReadFile (built by RwFSGetNextReadCommand)
    namespace readcmd
    {
        constexpr uint32_t file = 0x00, sectors = 0x04, dest = 0x08, closes = 0x0C; // closes: file::closes then
    }

    // EETransfer, 0x14 bytes: one DMA job for RwFSTransferToEE (built by RwFSGetNextEETransferCommand)
    namespace xfer
    {
        constexpr uint32_t file = 0x00, index = 0x04, start = 0x08, sectors = 0x0C, dest = 0x10;
    }

    // EE file handles are 1-based indexes into g_files
    inline uint32_t fileFromHandle(Ctx &c, uint32_t handle) { return ld32(c, mod(c, g_files)) + (handle - 1) * 0x90; }

    // Strings
    constexpr uint32_t s_assertFormat  = 0x41A0; // "RWASSERT : %s"
    constexpr uint32_t s_sema          = 0x41B0; // "sema"
    constexpr uint32_t s_param         = 0x41B8; // "param"
    constexpr uint32_t s_thread        = 0x41C0; // "thread"
    constexpr uint32_t s_threadFunc    = 0x41C8; // "threadFunc"
    constexpr uint32_t s_threadHandle  = 0x41D4; // "thread->handle > 0"
    constexpr uint32_t s_backslash     = 0x4014; // "\\"
    constexpr uint32_t s_version       = 0x4018; // ";1"
    constexpr uint32_t s_host          = 0x401C; // "host:"
    constexpr uint32_t s_hdd0          = 0x3F98; // "hdd0:"
    constexpr uint32_t s_comma         = 0x3FA0; // ","

    // The async file system (RtFsAsync*) has its own copy of the strings
    constexpr uint32_t s_asyncAssertFormat = 0x40D0; // "RWASSERT : %s"
    constexpr uint32_t s_invalidFileOp     = 0x40E0; // "Invalid file operation"
    constexpr uint32_t s_notOpenYet        = 0x40F8; // "FALSE == _asynchronousFileSystemOpen"
    constexpr uint32_t s_isOpen            = 0x4120; // "_asynchronousFileSystemOpen"
    constexpr uint32_t s_queue             = 0x413C; // "queue"
    constexpr uint32_t s_destroyed         = 0x4144; // "destroyed"
    constexpr uint32_t s_file              = 0x4150; // "file"
    constexpr uint32_t s_filename          = 0x4158; // "filename"
    constexpr uint32_t s_mode              = 0x4164; // "mode"
    constexpr uint32_t s_callback          = 0x416C; // "callback"
    constexpr uint32_t s_afileFile         = 0x4178; // "afile->file"
    constexpr uint32_t s_addr              = 0x4184; // "addr"
    constexpr uint32_t s_size              = 0x418C; // "size"
    constexpr uint32_t s_fileFile          = 0x4194; // "_file->file"

    // RWASSERT(condition): when it fails, prints "RWASSERT : <what>" and stops at a break 0.
    inline void RWASSERT(Ctx &c, bool ok, uint32_t what, uint32_t format = s_assertFormat)
    {
        if (!ok)
        {
            call(c, mod(c, stub::Kprintf), mod(c, format), mod(c, what));
            brk(c, 0);
        }
    }
    // the async file system's asserts use its own format string
    inline void ASYNC_ASSERT(Ctx &c, bool ok, uint32_t what) { RWASSERT(c, ok, what, s_asyncAssertFormat); }

    // FileOpQueue: a circular doubly linked list of async file operations, newest at the front
    //   { Node *next; Node *prev; RtFsSemaphore lock; int count; }; Node = { next, prev } inside the op at +0x88
    namespace opqueue
    {
        constexpr uint32_t next = 0x0, prev = 0x4, lock = 0x8, count = 0xC;
    }
    constexpr uint32_t g_queueSemaA = 0xF920; // two more semaphores the queue makes and destroys
    constexpr uint32_t g_queueSemaB = 0xF91C;
    // AsyncFileOp: +0x64 nine words handed out by _RtFsAsyncFileOpQueueGet, +0x80 done semaphore, +0x88 Node
    // The async op lives in the same File struct (g_files entry): its request words are
    namespace fileop
    {
        constexpr uint32_t request = 0x64, done = 0x80, node = 0x88;
        constexpr uint32_t status   = 0x60;
        constexpr uint32_t op       = 0x64; // 2 open, 4 seek, 5 read
        constexpr uint32_t filename = 0x68;
        constexpr uint32_t addr     = 0x6C;
        constexpr uint32_t size     = 0x70;
        constexpr uint32_t offset   = 0x74;
        constexpr uint32_t callback = 0x78; // open/read: callback; seek: whence
        constexpr uint32_t cbData   = 0x7C; // open/read: callback data; seek: callback
    }
    constexpr uint32_t g_asyncQueue   = 0xF924; // the FileOpQueue of pending async ops
    constexpr uint32_t g_asyncCurrent = 0xF8F4; // the file whose op the async thread is running
    constexpr uint32_t g_asyncRequest  = 0xF8F8; // copy of the running op's nine request words (0xF8F8-0xF91B)
    constexpr uint32_t g_asyncCurrentCb = 0xF90C; //   its callback word (zeroed to cancel the callback)
    constexpr uint32_t g_asyncThreadObj = 0xF938; // RtFsThread of the async file thread
    constexpr uint32_t g_asyncPriority = 0x40C4; // its thread priority
    constexpr uint32_t s_rb            = 0x40CC; // "rb"

    // RtFsSemaphore: { int id; }   RtFsThread: { int handle; void (*func)(void *); void *param; }
    namespace rtthread
    {
        constexpr uint32_t handle = 0x00, func = 0x04, param = 0x08;
    }

    // TocEntry, 0x1C bytes: one file in the disc's table of contents
    namespace toc
    {
        constexpr uint32_t name   = 0x00; // file name (no directory)
        constexpr uint32_t dir    = 0x10; // pointer to the directory's path
        constexpr uint32_t sector = 0x14; // first sector on the disc
        constexpr uint32_t size   = 0x18; // size in bytes
    }

    // File, 0x90 bytes: one open file
    namespace file
    {
        constexpr uint32_t inUse    = 0x00;
        constexpr uint32_t keepWanting = 0x0C; // when 0, wantData is cleared once a read is handed out
        constexpr uint32_t wantData = 0x10; // asks the read thread to fill the ring
        constexpr uint32_t buffer   = 0x38; // the ring's sector buffer (g_ringSectors * 2048 bytes)
        constexpr uint32_t async    = 0x04; // opened through the async (TkSky) interface
        constexpr uint32_t device   = 0x08; // 2 = read straight from the disc (no ioman file)
        constexpr uint32_t sector   = 0x14; // first sector on the disc
        constexpr uint32_t fd       = 0x18; // ioman file descriptor
        constexpr uint32_t readPos  = 0x1C; // in sectors
        constexpr uint32_t position = 0x20; // in sectors
        constexpr uint32_t sectors  = 0x24; // size in sectors
        constexpr uint32_t bytes    = 0x28; // size in bytes
        constexpr uint32_t ring        = 0x2C; // RingBuffer of read-ahead sectors
        constexpr uint32_t readPending = 0x3C; // an EE read is waiting
        constexpr uint32_t readSectors = 0x40; //   sectors still to send
        constexpr uint32_t readDest    = 0x44; //   EE address the next sector goes to
        constexpr uint32_t seekPending = 0x48; // an EE seek is waiting
        constexpr uint32_t seekTarget  = 0x4C; //   sector
        constexpr uint32_t eeAck    = 0x50; // set to 1 when the EE answers a transfer (SIF command 4)
        constexpr uint32_t closes   = 0x54; // counts up on every close
        constexpr uint32_t self     = 0x58; // points back at the file
        constexpr uint32_t handle   = 0x5C; // EE handle (index + 1)
        constexpr uint32_t asyncPos = 0x60; // position for async files
    }

    // A file opened through TkSky (IOP-side callers) uses the ring words differently: one sector of read-ahead
    // in file::buffer and a byte position.
    namespace tk
    {
        constexpr uint32_t bufferPos = 0x2C; // byte offset into the buffered sector; 0x800 = nothing buffered
        constexpr uint32_t bytePos   = 0x30; // position in bytes
    }

    // RingBuffer
    namespace ring
    {
        constexpr uint32_t read  = 0x00; // oldest filled sector slot, wraps at g_ringSectors
        constexpr uint32_t write = 0x04;
        constexpr uint32_t free  = 0x08; // sector slots free
    }
}
