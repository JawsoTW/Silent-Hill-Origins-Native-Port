// rwa.irx (RenderWare Audio, IOP side, module "renderware_audio_spu2"): offsets of its import stubs and globals.
// Offsets are from the module's start (text 0-0x1D7D0, data 0x1D7D0, bss 0x1F140-0x28770, gp 0x27130). The module
// is stripped, so every function and global name here is ours, from what the code does.
#pragma once
#include "iop_decomp.h"

namespace rwa
{
    using namespace iop_decomp;

    // Import stubs (jr ra; li zero, ordinal), called like any function.
    namespace stub
    {
        constexpr uint32_t AllocSysMemory         = 0x141F0; // sysmem 4
        constexpr uint32_t FreeSysMemory          = 0x141F8; // sysmem 5
        constexpr uint32_t QueryMaxFreeMemSize    = 0x14200; // sysmem 7
        constexpr uint32_t Kprintf                = 0x14208; // sysmem 14
        constexpr uint32_t CpuSuspendIntr         = 0x1422C; // intrman 17
        constexpr uint32_t CpuResumeIntr          = 0x14234; // intrman 18
        constexpr uint32_t io_open                = 0x14258; // ioman 4
        constexpr uint32_t io_close               = 0x14260; // ioman 5
        constexpr uint32_t io_read                = 0x14268; // ioman 6
        constexpr uint32_t io_write               = 0x14270; // ioman 7
        constexpr uint32_t io_lseek               = 0x14278; // ioman 8
        constexpr uint32_t sceSifInitCmd          = 0x1429C; // sifcmd 4
        constexpr uint32_t sceSifSetCmdBuffer     = 0x142A4; // sifcmd 8
        constexpr uint32_t sceSifAddCmdHandler    = 0x142AC; // sifcmd 10
        constexpr uint32_t sceSifRemoveCmdHandler = 0x142B4; // sifcmd 11
        constexpr uint32_t sceSifSendCmd          = 0x142BC; // sifcmd 12
        constexpr uint32_t isceSifSendCmd         = 0x142C4; // sifcmd 13
        constexpr uint32_t sceSifSetDma           = 0x142E8; // sifman 7
        constexpr uint32_t sceSifDmaStat          = 0x142F0; // sifman 8
        constexpr uint32_t printf                 = 0x14314; // stdio 4
        constexpr uint32_t _tolower               = 0x14338; // sysclib 7
        constexpr uint32_t memcmp                 = 0x14340; // sysclib 11
        constexpr uint32_t memcpy                 = 0x14348; // sysclib 12
        constexpr uint32_t memset                 = 0x14350; // sysclib 14
        constexpr uint32_t sprintf                = 0x14358; // sysclib 19
        constexpr uint32_t strcat                 = 0x14360; // sysclib 20
        constexpr uint32_t strchr                 = 0x14368; // sysclib 21
        constexpr uint32_t strcmp                 = 0x14370; // sysclib 22
        constexpr uint32_t strcpy                 = 0x14378; // sysclib 23
        constexpr uint32_t strlen                 = 0x14380; // sysclib 27
        constexpr uint32_t strncat                = 0x14388; // sysclib 28
        constexpr uint32_t strncpy                = 0x14390; // sysclib 30
        constexpr uint32_t strrchr                = 0x14398; // sysclib 32
        constexpr uint32_t strstr                 = 0x143A0; // sysclib 34
        constexpr uint32_t strtok                 = 0x143A8; // sysclib 35
        constexpr uint32_t vsprintf               = 0x143B0; // sysclib 42
        constexpr uint32_t CreateThread           = 0x143D4; // thbase 4
        constexpr uint32_t DeleteThread           = 0x143DC; // thbase 5
        constexpr uint32_t StartThread            = 0x143E4; // thbase 6
        constexpr uint32_t ExitThread             = 0x143EC; // thbase 8
        constexpr uint32_t TerminateThread        = 0x143F4; // thbase 10
        constexpr uint32_t ChangeThreadPriority   = 0x143FC; // thbase 14
        constexpr uint32_t GetThreadId            = 0x14404; // thbase 20
        constexpr uint32_t SleepThread            = 0x1440C; // thbase 24
        constexpr uint32_t WakeupThread           = 0x14414; // thbase 25
        constexpr uint32_t iWakeupThread          = 0x1441C; // thbase 26
        constexpr uint32_t DelayThread            = 0x14424; // thbase 33
        constexpr uint32_t GetSystemTime          = 0x1442C; // thbase 34
        constexpr uint32_t USec2SysClock          = 0x14434; // thbase 39
        constexpr uint32_t SysClock2USec          = 0x1443C; // thbase 40
        constexpr uint32_t GetSystemTimeLow       = 0x14444; // thbase 43
        constexpr uint32_t CreateEventFlag        = 0x14468; // thevent 4
        constexpr uint32_t DeleteEventFlag        = 0x14470; // thevent 5
        constexpr uint32_t SetEventFlag           = 0x14478; // thevent 6
        constexpr uint32_t ClearEventFlag         = 0x14480; // thevent 8
        constexpr uint32_t WaitEventFlag          = 0x14488; // thevent 10
        constexpr uint32_t PollEventFlag          = 0x14490; // thevent 11
        constexpr uint32_t CreateSema             = 0x144B4; // thsemap 4
        constexpr uint32_t DeleteSema             = 0x144BC; // thsemap 5
        constexpr uint32_t SignalSema             = 0x144C4; // thsemap 6
        constexpr uint32_t iSignalSema            = 0x144CC; // thsemap 7
        constexpr uint32_t WaitSema               = 0x144D4; // thsemap 8
        constexpr uint32_t PollSema               = 0x144DC; // thsemap 9
        constexpr uint32_t sceSdInit              = 0x14500; // libsd 4
        constexpr uint32_t sceSdSetParam          = 0x14508; // libsd 5
        constexpr uint32_t sceSdGetParam          = 0x14510; // libsd 6
        constexpr uint32_t sceSdSetSwitch         = 0x14518; // libsd 7
        constexpr uint32_t sceSdGetSwitch         = 0x14520; // libsd 8
        constexpr uint32_t sceSdSetAddr           = 0x14528; // libsd 9
        constexpr uint32_t sceSdGetAddr           = 0x14530; // libsd 10
        constexpr uint32_t sceSdSetCoreAttr       = 0x14538; // libsd 11
        constexpr uint32_t sceSdGetCoreAttr       = 0x14540; // libsd 12
        constexpr uint32_t sceSdVoiceTrans        = 0x14548; // libsd 17
        constexpr uint32_t sceSdVoiceTransStatus  = 0x14550; // libsd 19
        constexpr uint32_t sceSdSetEffectAttr     = 0x14558; // libsd 23
        constexpr uint32_t sceSdSetTransIntrHandler = 0x14560; // libsd 26
        constexpr uint32_t sceSdSetSpu2IntrHandler = 0x14568; // libsd 27
        constexpr uint32_t sceSdGetTransIntrHandlerArgument = 0x14570; // libsd 28
        constexpr uint32_t sceSdGetSpu2IntrHandlerArgument = 0x14578; // libsd 29
    }

    // Globals
    constexpr uint32_t g_kernelMode = 0x1EFC4; // semaphores are only waited on / signalled when this is 2

    constexpr uint32_t g_allocHook  = 0x1F84C; // void *(*)(size, hint): the allocator every rwa allocation goes through
    constexpr uint32_t g_freeHook   = 0x1F850; // void (*)(void *)
    constexpr uint32_t g_guidPool   = 0x1F6C8; // FreeList of 16-byte GUIDs
    constexpr uint32_t g_guidPoolOpen = 0x1F6C4;

    // LinkList: { int count; Link head; }  Link: { Link *next; Link *prev; }. Objects kept in a LinkList have their
    // Link at +0x20, so an entry is (link - 0x20).
    namespace list
    {
        constexpr uint32_t count = 0x0, head = 0x4, first = 0x4, last = 0x8;
    }
    namespace link
    {
        constexpr uint32_t next = 0x0, prev = 0x4;
    }
    constexpr uint32_t kListLink = 0x20; // where an entry's Link is

    // Identity: { GUID *guid; char *name; uint32_t owns; } owns bit 0: guid is from g_guidPool, bit 1: name was
    // allocated
    namespace identity
    {
        constexpr uint32_t guid = 0x0, name = 0x4, owns = 0x8;
    }

    // FreeList (RenderWare's RwFreeList): fixed-size entries handed out from blocks, each block
    //   { Link link; uint8_t used[heapSize]; (padding to alignment) entries[entriesPerBlock] }
    namespace fl
    {
        constexpr uint32_t entrySize = 0x00; // rounded up to the alignment
        constexpr uint32_t perBlock  = 0x04; // entries per block
        constexpr uint32_t heapSize  = 0x08; // bytes of the in-use bitmap: perBlock / 8 rounded up
        constexpr uint32_t alignment = 0x0C;
        constexpr uint32_t blocks    = 0x10; // Link head of the block list (next 0x10, prev 0x14)
        constexpr uint32_t flags     = 0x18; // bit 0: the FreeList lives in caller's space (not freed); bit 1:
                                             // empty blocks are given back
        constexpr uint32_t link      = 0x1C; // in g_freeLists (next 0x1C, prev 0x20)
        constexpr uint32_t size      = 0x24;
    }
    constexpr uint32_t g_freeLists      = 0x1F1C4; // Link head of every FreeList (except g_freeListOfLists)
    constexpr uint32_t g_freeListsOpen  = 0x1F198;
    constexpr uint32_t g_freeListOfLists = 0x1F19C; // FreeList * that FreeListCreate takes new FreeLists from
    constexpr uint32_t g_freeListOfListsSpace = 0x1F1A0; // its own 0x24 bytes

    constexpr int32_t KE_SEMA_ZERO = -419; // PollSema: the count is 0

    // the inlined "wait on an RwaSemaphore": only when it can't be taken at once, and only in kernel mode 2
    inline void SemaphoreWait(Ctx &c, uint32_t sema)
    {
        if (static_cast<int32_t>(call(c, mod(c, stub::PollSema), ld32(c, sema))) == KE_SEMA_ZERO &&
            ld32(c, mod(c, g_kernelMode)) == 2)
            call(c, mod(c, stub::WaitSema), ld32(c, sema));
    }
    // the inlined "signal an RwaSemaphore" (kernel mode 2 only)
    inline void SemaphoreSignal(Ctx &c, uint32_t sema)
    {
        if (ld32(c, mod(c, g_kernelMode)) == 2)
            call(c, mod(c, stub::SignalSema), ld32(c, sema));
    }

    // CommandQueue: a ring of 20-byte (5-word) commands guarded by an RwaSemaphore
    namespace cmdq
    {
        constexpr uint32_t entries = 0x0, capacity = 0x4 /*u16*/, write = 0x6 /*u16*/, read = 0x8 /*u16*/,
                           full = 0xA /*u16*/, sema = 0xC;
        constexpr uint32_t entrySize = 20;
    }

    // timing
    constexpr uint32_t g_ticksPerSecond = 0x1DDBC; // USec2SysClock(1 s), low word
    constexpr uint32_t g_timeBase       = 0x1F168; // iop_sys_clock_t read at TimerInit

    // PtrList: a Link-headed list of 12-byte nodes { next, prev, value } from g_ptrNodes
    constexpr uint32_t g_ptrNodes     = 0x1F174; // FreeList (in place)
    constexpr uint32_t g_ptrNodesOpen = 0x1F170;

    // the core's open/close state and its 11 subsystems (a table of {open, close} function pairs)
    constexpr uint32_t g_coreOpen     = 0x1F2A4;
    constexpr uint32_t g_coreClosing  = 0x1F2A8;
    constexpr uint32_t g_coreSuspends = 0x1F2B0; // counts CoreResume calls
    constexpr uint32_t g_coreSuspended = 0x1F2B4;
    constexpr uint32_t g_minWorkSize  = 0x1F2BC; // at least 16
    constexpr uint32_t g_subsystems   = 0x1DDC4; // {open, close}[11]

    // Handle, 0x18 bytes from g_handles: one reference to an object
    namespace handle
    {
        constexpr uint32_t object = 0x00, extra = 0x04, link = 0x08 /* next 8, prev C */, flags = 0x10,
                           refs = 0x14, size = 0x18;
    }
    constexpr uint32_t g_handles     = 0x1F2C4; // FreeList of Handles
    constexpr uint32_t g_handlesOpen = 0x1F2C0;
    constexpr uint32_t g_allHandles  = 0x1F2E8; // Link head of every live Handle (by its link)

    // RwaSemaphore: { int id; }   RwaThread: { int handle; void *(*func)(void *); void *param; }
    namespace rwthread
    {
        constexpr uint32_t handle = 0x00, func = 0x04, param = 0x08;
    }

    // RwaClass: the description of a kind of object. Classes form a tree (g_rootClass at the top): each holds a
    // Link list of the classes allowed under it (a child class's link is at its +0x18).
    namespace rwclass
    {
        constexpr uint32_t guid = 0x00, flags = 0x0C /* 4: has ports, 0x40: pool is a FreeList, 0x80: pool is a
                                                       block pool (0x8C9C) */,
                           children = 0x10 /* Link head */, childLink = 0x18, init = 0x28, suspend = 0x2C,
                           resume = 0x30, destroy = 0x34, defaults = 0x3C,
                           layout = 0x40 /* low 28 bits: data size; top 4: data alignment log2 */,
                           settingsSize = 0x44 /*u16*/, poolCount = 0x46 /*u16*/,
                           pool = 0x48 /* 0: not made yet, 1: none (MemAlloc) */, 
                           ports = 0x4C /* PortTable: +0 default port, +0xC u16 inputs, +0xE u16 outputs */,
                           memHint = 0x58;
        inline uint32_t dataSize(uint32_t layout) { return layout & 0x0FFFFFFF; }
        inline uint32_t dataAlign(uint32_t layout) { return 1u << (layout >> 28); }
    }
    constexpr uint32_t g_rootClass = 0x1F2A0;

    // RwaObject header (0x28 bytes), then the class's data block (at obj->data), then the port tables
    namespace rwobj
    {
        constexpr uint32_t cls = 0x00, link = 0x04 /* in g_objects */, children = 0x0C /* Link head */,
                           childLink = 0x14 /* in the parent's children */, flags = 0x1C, data = 0x20,
                           parent = 0x24, refsNoData = 0x28;
        // flags: 1 ports, 2 keeps its own reference count, 4 pooled, 8 allocation address at obj[-1],
        // 0x10 allocation address after the object, 0x20 the caller's allocator made it
    }
    constexpr uint32_t g_objects       = 0x1F348; // Link head of every live object (by obj->link)
    constexpr uint32_t g_mainScheduler = 0x1F2F0; // the root object
    constexpr uint32_t g_schedulerOpen = 0x1F2F4;
    constexpr uint32_t g_schedulerSpace = 0x1F2F8; // static space the main scheduler is made in
    constexpr uint32_t g_schedulerNodes = 0x1F320; // FreeList (in place), 0x1C-byte nodes
    constexpr uint32_t g_schedulerClosing = 0x1F344;
    constexpr uint32_t s_objectGuid    = 0x1DE2C; // 16 bytes: the GUID of classes whose data is aligned in place

    // the reference count of an object: in its data block at the class's data size, or at +0x28 without data
    inline uint32_t ObjectRefs(Ctx &c, uint32_t o)
    {
        const uint32_t data = ld32(c, o + rwobj::data);
        return data != 0 ? data + rwclass::dataSize(ld32(c, ld32(c, o + rwobj::cls) + rwclass::layout)) : o + rwobj::refsNoData;
    }

    // Port (0x28 bytes): a named interface a class can offer: Identity at +0, then its input and output entries
    // (20 bytes each, a GUID pointer first), linked in g_ports
    namespace port
    {
        constexpr uint32_t outputs = 0x0C, inputs = 0x10, inCount = 0x14 /*u16*/, outCount = 0x16 /*u16*/,
                           flags = 0x18 /* 1: entries are the caller's, 2: the caller's Port space */, link = 0x20;
        constexpr uint32_t entrySize = 20;
    }
    constexpr uint32_t g_portsOpen = 0x1F350;
    constexpr uint32_t g_portPool  = 0x1F354; // FreeList (in place) of 0x28-byte Ports
    constexpr uint32_t g_ports     = 0x1F378; // Link head of every Port

    // Type (0x28 bytes): a data type the sound graph's ports carry: Identity at +0, two value buffers
    // (FormatAlignment(format) bytes each, from the pool of that size), format (u16; 0x4000 = derived from the
    // parent type at +0x18), flags (1: the record is the caller's, 2: the buffers are), link in g_types at +0x20
    namespace type
    {
        constexpr uint32_t valueA = 0x0C, valueB = 0x10, format = 0x14 /*u16*/, parent = 0x18, flags = 0x1C;
    }
    constexpr uint32_t g_typesOpen    = 0x1F380;
    constexpr uint32_t g_typePool     = 0x1F690; // FreeList (in place) of Types
    constexpr uint32_t g_typesClosing = 0x1F6B4;
    constexpr uint32_t g_types        = 0x1F6B8; // List (count, first, last) of Types (link at +0x20)
    constexpr uint32_t g_typeValuePools = 0x1DE90; // { FreeList *pool; uint32_t size; }[5]
    constexpr uint32_t s_builtinTypes = 0x1DEB8;   // TypeDesc[14] (32 bytes each)

    // WaveFormat: { sampleRate, const Guid *dataType, ?, u8 bitsPerSample (+0xC), u8 channels (+0xD),
    // ext (+0x10), extSize (+0x14), u8 flags (+0x18) }; the data type GUIDs live in .rodata
    namespace wfmt
    {
        constexpr uint32_t sampleRate = 0x00, dataType = 0x04, bits = 0x0C /*u8*/, channels = 0x0D /*u8*/,
                           ext = 0x10, extSize = 0x14, flags = 0x18 /*u8*/;
    }
    constexpr uint32_t s_guidPcm = 0x1D920, s_guid16 = 0x1D910, s_guid4 = 0x1D930, s_guid8 = 0x1D940,
                       s_guidAdpcmA = 0x1D950, s_guidAdpcmB = 0x1D9B0, s_guidMpeg = 0x1D970, s_guidMpeg2 = 0x1D980,
                       s_guidMpeg3 = 0x1D990, s_guid600 = 0x1D9A0;
    constexpr uint32_t g_dataTypes = 0x1E078; // const Guid *[9]: the data types a serialised format may name

    // Heap: a variable-size block allocator over MemAlloc'd chunks. Heap record (0x1C, from g_heapPool):
    // { flags (1: the caller's), chunkSize, alignment, chunk list head (+0xC), link in g_heaps (+0x14) }.
    // Chunk: { next, prev, first block, end }; blocks: 12-byte header { next, prev, size } then the data.
    namespace heap
    {
        constexpr uint32_t flags = 0x00, chunkSize = 0x04, alignment = 0x08, chunks = 0x0C, link = 0x14;
    }
    constexpr uint32_t g_heapsOpen = 0x1F6EC;
    constexpr uint32_t g_heaps     = 0x1F6F0; // Link head of every Heap (by its link)
    constexpr uint32_t g_heapPool  = 0x1F6F8; // FreeList (in place) of Heap records

    // the file I/O the host gives (asynchronous: every call reports back through a callback with a context):
    // +0 open(name, mode, cb, ctx), +4 close(handle), +8 read(buf, size, count, handle, cb, ctx),
    // +0xC seek(handle, pos, whence, cb, ctx), +0x10 cancel(handle), +0x14 tell(handle)
    constexpr uint32_t g_fileIo = 0x27A5C;
    namespace fileio
    {
        constexpr uint32_t open = 0x00, close = 0x04, read = 0x08, seek = 0x0C, cancel = 0x10, tell = 0x14;
    }
    constexpr uint32_t s_openMode = 0x1E09C;
    // Stream: { mode (2 = a file), ?, 0, handle (+0xC) }. Reader: { Stream * (+0), ..., state (+0x40: 1 opening,
    // 2 searching for a chunk, 3 a plain read or seek), callback (+0x44), callback param (+0x48), header magic (+0x4C),
    // header buffer (+0x50, 12 bytes: magic, size, ?), searching (+0x54) }
    namespace reader
    {
        constexpr uint32_t stream = 0x00, state = 0x40, callback = 0x44, param = 0x48, magic = 0x4C, header = 0x50,
                           searching = 0x54;
    }
    constexpr uint32_t kReaderCallback = 0x9264; // what every file I/O request reports back to
    inline uint32_t FileIo(Ctx &c, uint32_t fn) { return ld32(c, ld32(c, mod(c, g_fileIo)) + fn); }
    inline uint32_t ReaderHandle(Ctx &c, uint32_t r) { return ld32(c, ld32(c, r + reader::stream) + 0xC); }

    // Rings (0x9D44): a circular queue of 20-byte entries
    namespace ring
    {
        constexpr uint32_t head = 0, used = 1, spare = 2, size = 3, entries = 4; // head/used/spare/size are bytes
        constexpr uint32_t entrySize = 20;
    }

    // Platform (0x9F3C): the string functions table and the memory functions RW uses
    constexpr uint32_t g_stringFns = 0x1F808; // sprintf, vsprintf, strcpy, strncpy, strcat, strncat, strrchr, strchr,
                                              // strstr, strcmp, strncmp, stricmp, strlen, strupr, strlwr, strtok, sscanf
    constexpr uint32_t g_reallocHook = 0x1F854;
    constexpr uint32_t g_callocHook  = 0x1F858;
    constexpr uint32_t g_streamPort  = 0x1F71C; // the port 0x9DF8 creates
    constexpr uint32_t s_streamGuid  = 0x1D9C0;
    constexpr uint32_t s_streamOutputs = 0x1E0AC, s_streamInputs = 0x1E0E8;

    // The SPU voice thread (0xA2B8-0xA348)
    constexpr uint32_t g_outputHalf  = 0x1E280; // which half of the output buffer is next (0/1)
    constexpr uint32_t g_voiceSema   = 0x1E284;
    constexpr uint32_t g_outputBuffer = 0x1FF44, g_outputBytes = 0x1FF4C, g_voiceThreadRun = 0x1FF50;
    constexpr uint32_t g_voices = 0x20C00, g_voiceActive = 0x280F0; // 48 voices of 44 bytes, an active byte each
    constexpr uint32_t kVoiceSize = 44, kVoiceCount = 48;

    // The SPU2 device (SpuOpen 0xA3F0, SpuUpdate 0xA8EC): 48 voice slots of 32 bytes, then what the caller asks for
    // this frame (0x630-0x66C) and what was last written to the SPU2 (0x680-0x6CC, 0xB68-0xB7C)
    namespace spu
    {
        constexpr uint32_t voiceSize = 32;              // voice: state 0, loop address 8, position 0x14, flags 0x1C
        constexpr uint32_t vState = 0, vLoop = 8, vPosition = 0x14, vFlags = 0x1C;
        constexpr uint32_t mix = 0x630;                // per core, voice mix bits: +0 VMIXL, +8 VMIXR, +0x10 VMIXEL, +0x18 VMIXER
        constexpr uint32_t mixMask = 0x650;            // per core: which voices the mix bits are set for
        constexpr uint32_t effect = 0x658, effectVolume = 0x65C, masterVolume = 0x660, outputMode = 0x664, effectDelay = 0x668,
                           effectFeedback = 0x66C;
        constexpr uint32_t voiceCount = 0x68C, cores = 0x690, frameCallback = 0x694; // cores: bit per SPU2 core in use
        constexpr uint32_t keyOn = 0x698, keyOff = 0x6A0;  // per core, cleared by SpuSetKeys
        constexpr uint32_t mixSent = 0x6A8, mixMaskSent = 0x6C8;
        constexpr uint32_t effectAttr = 0x6D0, effectClear = 0x6E4; // sceSdEffectAttr; the transfer request clearing the effect area
        constexpr uint32_t sema = 0xB64, masterVolumeSent = 0xB68, effectSent = 0xB6C, effectVolumeSent = 0xB70,
                           outputModeSent = 0xB74, effectDelaySent = 0xB78, effectFeedbackSent = 0xB7C;
    }
}

namespace rwa
{
    // SPU2 transfer requests (0xAEAC-0xB1AC): a request holds up to `maxBlocks` blocks of 0x48 bytes queued with
    // 0xDC74; when the last queued block is done (TransferBlockDone) the next ones are queued
    namespace xfer
    {
        constexpr uint32_t blockSize = 0x48;
        // a block: queued 8, kind 0xC, source 0x10, destination 0x14, bytes 0x18, flag 0x1C, callback 0x28-0x30,
        // 0x34 and 0x38/0x3C cleared
        constexpr uint32_t bKind = 0xC, bSource = 0x10, bDest = 0x14, bBytes = 0x18;
        // the request: done event 0x1C, done callback 0x20/0x24, blocks left 0x68, last block's bytes 0x6C,
        // max blocks at a time 0xB0, blocks in flight 0xB4
        constexpr uint32_t doneEvent = 0x1C, doneCallback = 0x20, blocksLeft = 0x68, lastBytes = 0x6C, maxBlocks = 0xB0,
                           inFlight = 0xB4;
    }
}
namespace rwa
{
    // What SpuSuspend (0xB558) saves for SpuResume (0xB680): halfwords per core
    namespace spusave
    {
        constexpr uint32_t attrA = 0x1FF6C, attr6 = 0x1FF70, attr2 = 0x1FF74, param800 = 0x1FF78, masterVolume = 0x1FF7C,
                           mainVolume = 0x1FF84; // the volumes are left/right pairs
    }
}
namespace rwa
{
    // A voice (48 of them at g_voices, 44 bytes each) and the device voice slot it plays (v->slot)
    namespace voice
    {
        constexpr uint32_t index = 0, sdVoice = 4, pitchSent = 8, volumeL = 0x10, volumeR = 0x14, volumeLSent = 0x18,
                           volumeRSent = 0x1C, flags = 0x20, slot = 0x24, device = 0x28; // sdVoice: core | voice << 1
        // the slot (spu::voiceSize bytes in the device): state 0 (1 off, 2 starting, 3 stopped, 4 playing), start 4,
        // loop 8, sample rate 0xC, volume 0x10 (left << 16 | right), size in blocks 0x18, flags 0x1C (1 loops,
        // 2 right inverted, 4 left inverted)
        constexpr uint32_t sState = 0, sStart = 4, sLoop = 8, sRate = 0xC, sVolume = 0x10, sSize = 0x18, sFlags = 0x1C;
    }
}
namespace rwa
{
    // Events (0xC894): kind 0 (1 none, 2 call fn(a, b, arg), 3 SignalSema(arg), 4 WakeupThread(fn)), fn 4, arg 8
    namespace event
    {
        constexpr uint32_t kind = 0, fn = 4, arg = 8;
        constexpr uint32_t kNone = 1, kCall = 2, kSignal = 3, kWakeup = 4;
    }
    // SPU2 DMA queues (0xC53C-0xC894): a queue holds blocks on a list (queued at the front, started from the back)
    namespace dmaq
    {
        constexpr uint32_t next = 0, prev = 4, state = 8, channel = 0xC, idle = 0x10; // idle: event when it empties
        // a block: state 0 (2 done, 3 queued, 4 running), list node 4 (next 4, prev 8), kind 0xC (1 to SPU2 RAM),
        // IOP address 0x10, SPU2 address 0x14, bytes 0x18, started event 0x20, done event 0x2C
        constexpr uint32_t bState = 0, bNode = 4, bKind = 0xC, bIop = 0x10, bSpu = 0x14, bBytes = 0x18, bStarted = 0x20,
                           bDone = 0x2C;
        constexpr uint32_t g_running = 0x21A3C; // per channel (32 bytes apart): the queue it runs
    }
}
namespace rwa
{
    // The two SPU2 DMA channels (0xC930-0xCD14): 0x6C bytes each at g_channels
    namespace chan
    {
        constexpr uint32_t queues = 0, queueSize = 0x1C; // two DmaQueues
        constexpr uint32_t sema = 0x4C, index = 0x50, waitSema = 0x54, flags = 0x58, stream = 0x5C;
        constexpr uint32_t size = 0x6C;
    }
    constexpr uint32_t g_channels = 0x21440, s_channelConfig = 0x1E688, g_channelTick = 0x2151C,
                       g_channelsBusy = 0x21518, g_transferState = 0x1EFC4;
}
namespace rwa
{
    // closing a channel: written out inline in ChannelsOpen (0xCA64) and ChannelsClose (0xCD14)
    inline void ChannelClose(Ctx &c, uint32_t ch)
    {
        st32(c, ch + chan::flags, ld32(c, ch + chan::flags) & ~8u);
        if (ld32(c, mod(c, g_transferState)) == 2)
            call(c, mod(c, stub::SignalSema), ld32(c, ch + chan::sema));
        if (static_cast<int32_t>(call(c, mod(c, stub::PollSema), ld32(c, ch + chan::waitSema))) == KE_SEMA_ZERO &&
            ld32(c, mod(c, g_transferState)) == 2)
            call(c, mod(c, stub::WaitSema), ld32(c, ch + chan::waitSema));
        call(c, mod(c, 0x1AA1C), ch + chan::stream); // StreamDelete
        call(c, mod(c, stub::DeleteSema), ld32(c, ch + chan::waitSema));
        call(c, mod(c, stub::DeleteSema), ld32(c, ch + chan::sema));
    }
}
namespace rwa
{
    // Streams (0xD6A4-0xDBC8): sources waiting on three priority lists (g_streamLists, 8 bytes apart) are cut into
    // DMA blocks for the channels; per channel a ring of 8 requests (56 bytes, from state + 4) and a list of
    // fillers (state + 0x1C4) whose callbacks add blocks of their own
    namespace stream
    {
        constexpr uint32_t g_state = 0x21534, stateSize = 0x1CC, g_lists = 0x21538;
        // a source: list node 0, state 8, kind 0xC, IOP address 0x10, SPU2 address 0x14, bytes 0x18, started event
        // 0x1C, done event 0x28, bytes cut so far 0x34, request per channel 0x38, pieces cut 0x44
        constexpr uint32_t sState = 8, sBytes = 0x18, sStarted = 0x1C, sDone = 0x28, sCut = 0x34, sRequests = 0x38,
                           sPieces = 0x44;
        // a filler: next 0, callback 8, argument 0xC
    }
}
namespace rwa
{
    // (IOP worker 2, 0x14000 and up) the inlined log2 the class setups use for a data alignment: x is
    // (1 << LowestSetBit(align)) & 0xFFFF; 0 counts as 1; the answer comes from the byte table s_log2Table
    // (entry n = the number of bits in n), by the top non-zero byte
    constexpr uint32_t s_log2Table = 0x1E110;
    inline uint32_t TableLog2(Ctx &c, uint32_t x)
    {
        const uint32_t t = mod(c, s_log2Table);
        if (x == 0)
            x = 1;
        if (x & 0xFFFF0000u)
        {
            if ((x >> 16) & 0xFF00)
                return static_cast<uint32_t>(lds8(c, t + (x >> 24)) + 7) + 16;
            return static_cast<uint32_t>(lds8(c, t + (x >> 16)) - 1) + 16;
        }
        if (x & 0xFF00)
            return static_cast<uint32_t>(lds8(c, t + (x >> 8)) + 7);
        return static_cast<uint32_t>(lds8(c, t + x) - 1);
    }
    // 1 << LowestSetBit(mask), as a halfword (the shift uses the low 5 bits, so no bit set gives 1)
    inline uint32_t LowestBit16(Ctx &c, uint32_t mask)
    {
        return (1u << (call(c, mod(c, 0x5AC0), mask) & 31)) & 0xFFFF;
    }
}
