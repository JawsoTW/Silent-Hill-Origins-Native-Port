// dbcman.irx (Sony "DBC" manager, module "dbcman" v3.10): the go-between for EE code and the IOP's controller
// drivers. A driver (padman) registers a "dep" (device entry point: ids plus a table of six functions) and attaches
// it when a device turns up on a port; the EE opens a "socket" describing the device it wants (by id, port/slot,
// type and/or name). dbcman links each socket to the first attached dep that matches, keeps a link table of
// sixteen {socket, dep} pairs, calls the dep's functions for the EE (RPC functions 0x80001301..0x80001363 and
// 0x8000131C / 0x8000131E+i for the bigger "send data" calls), copies data to EE buffers with SIF DMA, and sends
// the EE a 16-word "socket is linked" table (g_eeLinks) whenever a link changes.
// Module offsets: text 0, rodata 0x22A0, data 0x2710, bss 0x2730-0x5150. Symbols are stripped; the names are ours.
#pragma once
#include "iop_decomp.h"

namespace dbcman
{
    using namespace iop_decomp;

    // Import stubs (jr ra; li zero, ordinal), called like any function.
    namespace stub
    {
        constexpr uint32_t Kprintf                = 0x02124; // sysmem 14
        constexpr uint32_t CpuSuspendIntr         = 0x02148; // intrman 17
        constexpr uint32_t CpuResumeIntr          = 0x02150; // intrman 18
        constexpr uint32_t RegisterLibraryEntries = 0x02174; // loadcore 6
        constexpr uint32_t sceSifInitRpc          = 0x02198; // sifcmd 14
        constexpr uint32_t sceSifRegisterRpc      = 0x021A0; // sifcmd 17
        constexpr uint32_t sceSifSetRpcQueue      = 0x021A8; // sifcmd 19
        constexpr uint32_t sceSifRpcLoop          = 0x021B0; // sifcmd 22
        constexpr uint32_t sceSifInit             = 0x021D4; // sifman 5
        constexpr uint32_t sceSifSetDma           = 0x021DC; // sifman 7
        constexpr uint32_t sceSifDmaStat          = 0x021E4; // sifman 8
        constexpr uint32_t sceSifCheckInit        = 0x021EC; // sifman 29
        constexpr uint32_t sceSifSetDmaIntr       = 0x021F4; // sifman 32
        constexpr uint32_t printf                 = 0x02218; // stdio 4
        constexpr uint32_t CreateThread           = 0x0223C; // thbase 4
        constexpr uint32_t StartThread            = 0x02244; // thbase 6
        constexpr uint32_t GetThreadId            = 0x0224C; // thbase 20
        constexpr uint32_t DelayThread            = 0x02254; // thbase 33
        constexpr uint32_t CreateSema             = 0x02278; // thsemap 4
        constexpr uint32_t SignalSema             = 0x02280; // thsemap 6
        constexpr uint32_t iSignalSema            = 0x02288; // thsemap 7
        constexpr uint32_t WaitSema               = 0x02290; // thsemap 8
    }

    // The module's own functions that others call.
    namespace fn
    {
        constexpr uint32_t SendLinkTable    = 0x000A4;
        constexpr uint32_t DmaDone          = 0x002F4; // DMA-end interrupt handler
        constexpr uint32_t CreateSocket     = 0x0054C;
        constexpr uint32_t DeleteSocket     = 0x005A4;
        constexpr uint32_t GetDepOfSocket   = 0x005F4;
        constexpr uint32_t FindSocketDep    = 0x00624;
        constexpr uint32_t InitDevice       = 0x00670;
        constexpr uint32_t EndDevice        = 0x006C4;
        constexpr uint32_t GetStatus        = 0x00718;
        constexpr uint32_t SendData         = 0x00740;
        constexpr uint32_t SendData2        = 0x007D0;
        constexpr uint32_t SetWorkData      = 0x00850;
        constexpr uint32_t SetEeLinkAddr    = 0x008D0;
        constexpr uint32_t GetModVersion    = 0x008F8;
        constexpr uint32_t DebugPrint       = 0x00930; // a printf compiled out: only stores its arguments
        constexpr uint32_t DepsInit         = 0x00950;
        constexpr uint32_t DepAlloc         = 0x00978;
        constexpr uint32_t DepFree          = 0x00A1C;
        constexpr uint32_t DepAttach        = 0x00A84;
        constexpr uint32_t DepDetach        = 0x00B68;
        constexpr uint32_t DepFindFree      = 0x00C00; // an attached, unlinked dep matching a socket's wishes
        constexpr uint32_t DepFind          = 0x00D24; // any attached dep (linked or not) matching
        constexpr uint32_t DepSetLinked     = 0x00E48;
        constexpr uint32_t DepSetUnlinked   = 0x00E88;
        constexpr uint32_t DepFunc          = 0x00ECC;
        constexpr uint32_t SocketsInit      = 0x00F20;
        constexpr uint32_t SocketAlloc      = 0x00F48;
        constexpr uint32_t SocketBuffer     = 0x01080;
        constexpr uint32_t SocketFree       = 0x010E0;
        constexpr uint32_t SocketFindFree   = 0x01148; // an open, unlinked socket that wants this dep
        constexpr uint32_t SocketSetLinked  = 0x01270;
        constexpr uint32_t SocketSetUnlinked= 0x012B0;
        constexpr uint32_t SocketValid      = 0x012F4;
        constexpr uint32_t DebugPrint2      = 0x01324; // another compiled-out printf
        constexpr uint32_t PrintLinkTable   = 0x01340;
        constexpr uint32_t LinksInit        = 0x013C0;
        constexpr uint32_t LinkDep          = 0x013FC;
        constexpr uint32_t UnlinkDep        = 0x014CC;
        constexpr uint32_t LinkSocket       = 0x0154C;
        constexpr uint32_t UnlinkSocket     = 0x01618;
        constexpr uint32_t DepOfSocket      = 0x01698;
        constexpr uint32_t SocketOfDep      = 0x016E0;
        constexpr uint32_t DepInit          = 0x01730; // dep function 0
        constexpr uint32_t DepEnd           = 0x01768; // dep function 1
        constexpr uint32_t DepFunc2         = 0x017A0; // dep function 2
        constexpr uint32_t DepSetWork       = 0x017D8; // dep function 3
        constexpr uint32_t DepSendData      = 0x01848; // dep function 4
        constexpr uint32_t DepSendData2     = 0x018CC; // dep function 5
        constexpr uint32_t RpcDispatch      = 0x01C88;
        constexpr uint32_t RpcThread        = 0x01D94;
        constexpr uint32_t RpcThread2       = 0x01E2C;
        constexpr uint32_t RpcThread3       = 0x01EC4;
        constexpr uint32_t StartThreads     = 0x01F98;
        // RPC handlers (data = the EE's buffer, returned as the reply)
        constexpr uint32_t RpcCreateSocket  = 0x01940;
        constexpr uint32_t RpcDeleteSocket  = 0x01978;
        constexpr uint32_t RpcGetDep        = 0x019AC;
        constexpr uint32_t RpcInitDevice    = 0x019E0;
        constexpr uint32_t RpcEndDevice     = 0x01A14;
        constexpr uint32_t RpcGetStatus     = 0x01A48;
        constexpr uint32_t RpcFindSocketDep = 0x01A7C;
        constexpr uint32_t RpcSendData      = 0x01AAC;
        constexpr uint32_t RpcSendData2     = 0x01AF8;
        constexpr uint32_t RpcSetWorkData   = 0x01B34;
        constexpr uint32_t RpcSendData2Big  = 0x01B70; // thread 3's server (0x90-byte buffer)
        constexpr uint32_t RpcSendData3     = 0x01BCC; // thread 2's server (0x2090-byte buffer)
        constexpr uint32_t RpcSetEeLinkAddr = 0x01C28;
        constexpr uint32_t RpcGetModVersion = 0x01C5C;
    }

    // Data and globals.
    constexpr uint32_t g_exports         = 0x020C0; // library entry table (in .text)
    constexpr uint32_t s_dmaFailedCommon = 0x022AC; // "dbcman: SIFDMA faild (Common)\n"
    constexpr uint32_t s_dmaFailed       = 0x022CC; // "dbcman: SIFDMA faild\n"
    constexpr uint32_t s_connect         = 0x022E4; // "dbcman: Connect DepNo.=%d\n"
    constexpr uint32_t s_panic           = 0x02300; // "PANIC\n"
    constexpr uint32_t s_connectNoLink   = 0x02308; // "dbcman: Connect (socket not link)\n"
    constexpr uint32_t s_connectLink     = 0x0232C; // "dbcman: Connect (socket link)\n"
    constexpr uint32_t s_disconnect      = 0x0234C; // "dbcman: DisConnect DepNo.=%d\n"
    constexpr uint32_t s_badSize         = 0x0236C; // "dbcman: dbcSignalData() - bad data size align (size = %d)\n"
    constexpr uint32_t s_setDmaFailed    = 0x023A8; // "dbcman: sceSifSetDma faild\n"
    constexpr uint32_t s_badSize2        = 0x023C4; // "dbcman: dbcSignalData2() - bad data size align (size = %d)\n"
    constexpr uint32_t s_badOffset2      = 0x02400; // "dbcman: dbcSignalData2() - bad offset aligin (ofs=%d)\n"
    constexpr uint32_t s_noStatus        = 0x02438; // "dbcman: status function is not support.\n"
    constexpr uint32_t s_modVersion      = 0x02464; // "ModVersion %x\n"
    constexpr uint32_t s_noBuffer        = 0x02480; // "dbcman: dma buffer not define.\n"
    constexpr uint32_t s_linkTableHead   = 0x024A0; // "****** link table *******\n"
    constexpr uint32_t s_linkTableRow    = 0x024BC; // "[%d] dep_num:%d socket_num:%d\n"
    constexpr uint32_t s_linkTableEnd    = 0x024DC; // "*************************\n"
    constexpr uint32_t s_send2Over       = 0x02500; // "dbcman: send_data2 buffer over (length=%d/%d)\n"
    constexpr uint32_t s_send3Over       = 0x02530; // "dbcman: send_data3 buffer over (length=%d/%d)\n"
    constexpr uint32_t k_rpcTable        = 0x02560; // jump table for RPC functions 0x80001301..0x80001363
    constexpr uint32_t s_sifNotInit      = 0x026EC; // "yet sif hasn't been init\n"
    constexpr uint32_t g_version         = 0x02714; // u16 0x310
    constexpr uint32_t g_dma1            = 0x02730; // SifDmaTransfer {src, dest, size, attr} for dbcSignalData
    constexpr uint32_t g_dma2            = 0x02750; // the same for dbcSignalData2
    constexpr uint32_t g_sema            = 0x02770; // held while a SIF DMA is in flight
    constexpr uint32_t g_eeLinkAddr      = 0x02774; // EE address of the EE's link table (0 = not told yet)
    constexpr uint32_t g_eeLinks         = 0x02778; // u32[16], per socket: 1 = linked (copied to the EE)
    constexpr uint32_t g_deps            = 0x027C0; // Dep[16]
    constexpr uint32_t g_sockets         = 0x02A40; // Socket[16]
    constexpr uint32_t g_links           = 0x02D40; // Link[16] {s16 socket, s16 dep}, -1 = free
    constexpr uint32_t g_rpcQueue        = 0x02D80; // sceSifQueueData for thread 1
    constexpr uint32_t g_rpcQueue2       = 0x02D98; // thread 2
    constexpr uint32_t g_rpcQueue3       = 0x02DB0; // [2], 0x18 each, threads 3
    constexpr uint32_t g_rpcServer       = 0x02DE0; // sceSifServeData (0x44 each)
    constexpr uint32_t g_rpcServer2      = 0x02E28;
    constexpr uint32_t g_rpcServer3      = 0x02E70; // [2]
    constexpr uint32_t g_threadId        = 0x02EF8;
    constexpr uint32_t g_threadId2       = 0x02EFC;
    constexpr uint32_t g_threadId3       = 0x02F00; // [2]
    constexpr uint32_t g_rpcBuffer       = 0x02F08; // 0x90
    constexpr uint32_t g_rpcBuffer2      = 0x02F98; // 0x2090
    constexpr uint32_t g_rpcBuffer3      = 0x05028; // [2] x 0x90

    // Dep: registered by a driver; state 0 free, 1 registered, 2 attached (a device is there), 3 linked to a socket
    namespace dep
    {
        constexpr uint32_t state = 0x00, id1 = 0x04, id2 = 0x08, funcs = 0x0C, port = 0x10, slot = 0x14;
        constexpr uint32_t name = 0x18, size = 0x28;
    }
    // Socket: opened by the EE; state 0 free, 1 open, 2 linked to a dep. The wish list at +4 is what DepFindFree
    // matches: flags (1 id1, 2 port+slot, 4 id2, 8 name), id1, port, slot, id2, name[16].
    namespace sock
    {
        constexpr uint32_t state = 0x00, flags = 0x04, id1 = 0x08, port = 0x0C, slot = 0x10, id2 = 0x14;
        constexpr uint32_t name = 0x18, buf0 = 0x28, buf1 = 0x2C, size = 0x30;
    }
    constexpr uint32_t COUNT = 16;

    inline uint32_t depAt(Ctx &c, uint32_t i) { return mod(c, g_deps) + i * dep::size; }
    inline uint32_t sockAt(Ctx &c, uint32_t i) { return mod(c, g_sockets) + i * sock::size; }
    inline uint32_t linkSock(Ctx &c, uint32_t i) { return mod(c, g_links) + i * 4; }
    inline uint32_t linkDep(Ctx &c, uint32_t i) { return mod(c, g_links) + i * 4 + 2; }
    inline uint32_t eeLink(Ctx &c, uint32_t i) { return mod(c, g_eeLinks) + i * 4; }

    // The name test of the matchers: compares up to and including a's terminating 0 (no length limit), and is
    // true when any byte differed.
    inline bool namesDiffer(Ctx &c, uint32_t a, uint32_t b)
    {
        bool differ = false;
        uint8_t ch;
        do
        {
            ch = ld8(c, a++);
            if (ch != ld8(c, b++))
                differ = true;
        } while (ch != 0);
        return differ;
    }

    // The compiled-out printfs store a0..a3 in the caller's argument slots (entry sp+0..0xC).
    inline void homeArgs(Ctx &c)
    {
        for (int i = 0; i < 4; ++i)
            st32(c, c.sp + 4u * i, c.a[i]);
    }
}
