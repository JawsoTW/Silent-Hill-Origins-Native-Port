// padman.irx (Sony controller driver, "PsIIpadman 3020", library "padman" v2.4): runs the controllers in the two
// ports and up to four multitap slots each. Per pad there is a thread that walks the pad through its setup
// (read its id, enter config mode, query actuators/modes, set the main mode, ...) by sending SIO2 commands, and a
// main thread that once per vblank runs every pad's transfer (through sio2man), then DMAs each open pad's 0x80-byte
// state block to the EE address the EE gave (padPortOpen). The command details per controller type come from a
// small "driver" table (type = high nibble of the pad id). EE calls arrive by RPC (0x80000100/0x80000101).
// Module offsets: text 0, rodata 0x7FF0, data 0x82E0, sbss 0x8320, bss 0x8330-0x9F00. Symbols are stripped; the
// names are ours.
#pragma once
#include "iop_decomp.h"

namespace padman
{
    using namespace iop_decomp;

    // Import stubs (jr ra; li zero, ordinal), called like any function.
    namespace stub
    {
        constexpr uint32_t Kprintf                  = 0x07CD4; // sysmem 14
        constexpr uint32_t RegisterLibraryEntries   = 0x07CF8; // loadcore 6
        constexpr uint32_t SetRebootTimeLibraryHandlingMode = 0x07D00; // loadcore 27
        constexpr uint32_t RegisterIntrHandler      = 0x07D24; // intrman 4
        constexpr uint32_t ReleaseIntrHandler       = 0x07D2C; // intrman 5
        constexpr uint32_t EnableIntr               = 0x07D34; // intrman 6
        constexpr uint32_t CpuSuspendIntr           = 0x07D3C; // intrman 17
        constexpr uint32_t CpuResumeIntr            = 0x07D44; // intrman 18
        constexpr uint32_t printf                   = 0x07D68; // stdio 4
        constexpr uint32_t sio2_stat70_get          = 0x07D8C; // sio2man 11
        constexpr uint32_t sio2_pad_transfer_init2  = 0x07D94; // sio2man 46
        constexpr uint32_t sio2_transfer2           = 0x07D9C; // sio2man 51
        constexpr uint32_t sio2_transfer_reset2     = 0x07DA4; // sio2man 52
        constexpr uint32_t sio2_mtap_change_slot    = 0x07DAC; // sio2man 57
        constexpr uint32_t sio2_mtap_get_slot_max   = 0x07DB4; // sio2man 58
        constexpr uint32_t sio2_mtap_update_slots   = 0x07DBC; // sio2man 60
        constexpr uint32_t CreateThread             = 0x07DE0; // thbase 4
        constexpr uint32_t DeleteThread             = 0x07DE8; // thbase 5
        constexpr uint32_t StartThread              = 0x07DF0; // thbase 6
        constexpr uint32_t ExitThread               = 0x07DF8; // thbase 8
        constexpr uint32_t GetThreadId              = 0x07E00; // thbase 20
        constexpr uint32_t ReferThreadStatus        = 0x07E08; // thbase 22
        constexpr uint32_t iReferThreadStatus       = 0x07E10; // thbase 23
        constexpr uint32_t CreateEventFlag          = 0x07E34; // thevent 4
        constexpr uint32_t DeleteEventFlag          = 0x07E3C; // thevent 5
        constexpr uint32_t SetEventFlag             = 0x07E44; // thevent 6
        constexpr uint32_t iSetEventFlag            = 0x07E4C; // thevent 7
        constexpr uint32_t ClearEventFlag           = 0x07E54; // thevent 8
        constexpr uint32_t WaitEventFlag            = 0x07E5C; // thevent 10
        constexpr uint32_t CreateSema               = 0x07E80; // thsemap 4
        constexpr uint32_t DeleteSema               = 0x07E88; // thsemap 5
        constexpr uint32_t iSignalSema              = 0x07E90; // thsemap 7
        constexpr uint32_t WaitSema                 = 0x07E98; // thsemap 8
        constexpr uint32_t AllocHardTimer           = 0x07EBC; // timrman 4
        constexpr uint32_t FreeHardTimer            = 0x07EC4; // timrman 6
        constexpr uint32_t SetTimerMode             = 0x07ECC; // timrman 7
        constexpr uint32_t SetTimerCounter          = 0x07ED4; // timrman 9
        constexpr uint32_t SetTimerCompare          = 0x07EDC; // timrman 11
        constexpr uint32_t GetHardTimerIntrCode     = 0x07EE4; // timrman 16
        constexpr uint32_t sceSifInit               = 0x07F08; // sifman 5
        constexpr uint32_t sceSifSetDma             = 0x07F10; // sifman 7
        constexpr uint32_t sceSifDmaStat            = 0x07F18; // sifman 8
        constexpr uint32_t sceSifCheckInit          = 0x07F20; // sifman 29
        constexpr uint32_t sceSifSetDmaIntr         = 0x07F28; // sifman 32
        constexpr uint32_t sceSifInitRpc            = 0x07F4C; // sifcmd 14
        constexpr uint32_t sceSifRegisterRpc        = 0x07F54; // sifcmd 17
        constexpr uint32_t sceSifSetRpcQueue        = 0x07F5C; // sifcmd 19
        constexpr uint32_t sceSifRpcLoop            = 0x07F64; // sifcmd 22
        constexpr uint32_t sceSifSendCmdIntr        = 0x07F6C; // sifcmd 28
        constexpr uint32_t RegisterVblankHandler    = 0x07F90; // vblank 8
        constexpr uint32_t ReleaseVblankHandler     = 0x07F98; // vblank 9
        constexpr uint32_t look_ctype_table         = 0x07FBC; // sysclib 8
        constexpr uint32_t memcpy                   = 0x07FC4; // sysclib 12
        constexpr uint32_t strncmp                  = 0x07FCC; // sysclib 29
        constexpr uint32_t strtol                   = 0x07FD4; // sysclib 36
    }

    // The module's own functions that others call (filled in as they are written).
    namespace fn
    {
        constexpr uint32_t PadTakeActRequest = 0x00000;
        constexpr uint32_t WaitEvent        = 0x0006C; // WaitEventFlag that ends the thread on the "exit" bit
        constexpr uint32_t VblankThreadsAlive = 0x000E4;
        constexpr uint32_t PadThreadsDone   = 0x001A8;
        constexpr uint32_t PadDeleteThreads = 0x002D8;
        constexpr uint32_t DmaDone          = 0x00340;
        constexpr uint32_t SendPadStates    = 0x00360;
        constexpr uint32_t ShiftReply       = 0x008B4;
        constexpr uint32_t PadReadId        = 0x00F74;
        constexpr uint32_t PadEnterConfig   = 0x01140;
        constexpr uint32_t PadExitConfig    = 0x012AC;
        constexpr uint32_t VblankDelete     = 0x00164;
        constexpr uint32_t VblankStart      = 0x00910;
        constexpr uint32_t VblankEnd        = 0x00924;
        constexpr uint32_t TransferThread   = 0x00A10;
        constexpr uint32_t MainThread       = 0x00A54;
        constexpr uint32_t PadPoll          = 0x00D98;
        constexpr uint32_t PadSetMainMode   = 0x01414;
        constexpr uint32_t PadSetActAlign   = 0x0159C;
        constexpr uint32_t PadQueryModel    = 0x0172C;
        constexpr uint32_t PadQueryAct      = 0x01910;
        constexpr uint32_t PadQueryComb     = 0x01AC4;
        constexpr uint32_t PadQueryMode     = 0x01C78;
        constexpr uint32_t PadSetButtonInfo = 0x01E1C;
        constexpr uint32_t PadQueryButtonMask = 0x01FA0;
        constexpr uint32_t PadSetButtonMask = 0x0214C;
        constexpr uint32_t PadState3D48     = 0x03D48;
        constexpr uint32_t ActPowerOthers   = 0x022DC;
        constexpr uint32_t PadReadyThread   = 0x02574;
        constexpr uint32_t PadSetupThread   = 0x02704;
        constexpr uint32_t MainModeThread   = 0x02C54;
        constexpr uint32_t ActAlignThread   = 0x02D8C;
        constexpr uint32_t ButtonInfoThread = 0x02EC4;
        constexpr uint32_t ButtonInfoOnlyThread = 0x03068;
        constexpr uint32_t TimerStart       = 0x031BC;
        constexpr uint32_t ParseArgs        = 0x032BC;
        constexpr uint32_t PadEnd           = 0x03858;
        constexpr uint32_t PadPortClose     = 0x03C78;
        constexpr uint32_t RpcThread        = 0x07A28;
        constexpr uint32_t Rpc2Thread       = 0x07AEC;
        constexpr uint32_t SifInit          = 0x07B80;
        constexpr uint32_t ActLimitPower    = 0x02448;
        constexpr uint32_t PadPortMax       = 0x048F0;
        constexpr uint32_t PadSlotMax       = 0x048F8;
        constexpr uint32_t PadPortMask      = 0x04950;
        constexpr uint32_t TdSetId          = 0x049D8;
        constexpr uint32_t TdSetActive      = 0x04A18;
        constexpr uint32_t TdActive         = 0x04A64;
        constexpr uint32_t TdSetMode        = 0x04AA4;
        constexpr uint32_t TdMode           = 0x04AF0;
        constexpr uint32_t TdQueue          = 0x04B30;
        constexpr uint32_t TdResult         = 0x04C4C;
        constexpr uint32_t TransferSlot     = 0x04DF8;
        constexpr uint32_t SelectSlot       = 0x050B0;
        constexpr uint32_t TransferAll      = 0x05194;
        constexpr uint32_t TdSetCtrl1       = 0x05250;
        constexpr uint32_t TdSetCtrl2       = 0x052A0;
        constexpr uint32_t TdSetCtrl3       = 0x052F0;
        constexpr uint32_t TdError          = 0x05340;
        constexpr uint32_t TdSetSendSize    = 0x05390;
        constexpr uint32_t TdSetSend        = 0x053E0;
        constexpr uint32_t TdSetRecvSize    = 0x05498;
        constexpr uint32_t TdGetRecv        = 0x054E8;
        constexpr uint32_t TdSetupProbe     = 0x055A0;
        constexpr uint32_t TransferOne      = 0x05680;
        constexpr uint32_t ProbeSlot        = 0x057D4;
        constexpr uint32_t TdsInit          = 0x04968;
        constexpr uint32_t DriversInit      = 0x05910;
        constexpr uint32_t DriverRegister   = 0x05940;
        constexpr uint32_t DriverKnown      = 0x05B0C;
        constexpr uint32_t DriverBuildCmd   = 0x05B68; // driver word +0x04
        constexpr uint32_t DriverCtrl1      = 0x05BF8; // +0x08
        constexpr uint32_t DriverCtrl2      = 0x05C90; // +0x0C
        constexpr uint32_t SendSize         = 0x05D24;
        constexpr uint32_t RecvSize         = 0x05D44;
        constexpr uint32_t Ctrl3            = 0x05D64;
        constexpr uint32_t DriverCall1C     = 0x05DB4; // +0x1C .. +0x44, one each
    }

    // Data and globals.
    constexpr uint32_t g_modName       = 0x082E0; // "PsIIpadman  3020"
    constexpr uint32_t g_version       = 0x082F4; // u16 0x422 (word 0x082F4)
    constexpr uint32_t g_debug         = 0x082F8; // debug print level (1)
    constexpr uint32_t g_frame         = 0x082FC; // vblank counter
    constexpr uint32_t g_overlap       = 0x08300; // vblanks since the main thread last caught up
    constexpr uint32_t g_mtapTick      = 0x08304; // main-thread rounds; every 3rd one updates the multitap slots
    constexpr uint32_t g_transferTick  = 0x08310;
    constexpr uint32_t g_vblankBusy    = 0x08320; // (sbss)
    constexpr uint32_t g_dmaList       = 0x08330; // SifDmaTransfer [8] {src, dest, size, attr}
    constexpr uint32_t g_sifCmd        = 0x08430; // SIF command packet (0x10 bytes; +0xC = frame)
    constexpr uint32_t g_pads          = 0x08440; // Pad [2 ports][4 slots], 0x1C4 each
    constexpr uint32_t g_openMask      = 0x09260; // u32 [2]: per port, bit = slot open
    constexpr uint32_t g_vblank        = 0x09268; // {+0 mode, +4 event flag, +8 enabled, +0xC busy, +0x10/+0x14 threads}
    constexpr uint32_t g_mainEvent     = 0x0926C;
    constexpr uint32_t g_mainBusy      = 0x09274;
    constexpr uint32_t g_inited        = 0x09288; // 1 while padInit'ed; +0x18 = g_timerRate (0x092A0)
    constexpr uint32_t g_threadPrio    = 0x09294; // s32 [2]: high (SIO2 + main threads), low (pad threads)
    constexpr uint32_t g_useSifCmd     = 0x0929C; // 1: DMA with an end interrupt, then a SIF command to the EE
    constexpr uint32_t g_dmaId         = 0x092A4;
    constexpr uint32_t g_dmaSema       = 0x092A8;
    constexpr uint32_t g_tds           = 0x092B0; // Td [2 ports][4 slots], 0x68 each
    constexpr uint32_t g_sio2          = 0x095F0; // sio2_transfer_data for sio2_transfer2
    constexpr uint32_t g_mtapSlots     = 0x09688; // s32 [4] for sio2_mtap_change_slot
    constexpr uint32_t g_portUsable    = 0x09698; // u32 [2]: 1 = the port can be used (multitap answer)
    constexpr uint32_t g_dmaIn         = 0x096A8; // SIO2 send buffer (0x100)
    constexpr uint32_t g_dmaOut        = 0x097A8; // SIO2 receive buffer (0x100)
    constexpr uint32_t g_drivers       = 0x098B0; // Driver [16], 0x48 each
    constexpr uint32_t g_driverCount   = 0x09D30;
    constexpr uint32_t g_rpcThreads    = 0x09D40; // RPC thread ids: +0 (0x80000100), +0xE0 (0x80000101)

    // sio2_transfer_data (sio2man)
    namespace sio2td
    {
        constexpr uint32_t stat6c = 0x00, port_ctrl1 = 0x04, port_ctrl2 = 0x14, stat70 = 0x24, regdata = 0x28;
        constexpr uint32_t in_size = 0x6C, out_size = 0x70, in = 0x74, out = 0x78;
        constexpr uint32_t in_dma = 0x7C, out_dma = 0x88;
    }
    // Td: one queued SIO2 exchange per port and slot
    namespace td
    {
        constexpr uint32_t active = 0x00, id = 0x04, mode = 0x0C, sendSize = 0x10, recvSize = 0x14;
        constexpr uint32_t send = 0x18, recv = 0x38, ctrl1 = 0x58, ctrl2 = 0x5C, ctrl3 = 0x60, result = 0x64;
        constexpr uint32_t size = 0x68;
    }
    // Driver: per controller type (high nibble of the pad id); +4.. are optional function pointers
    namespace drv
    {
        constexpr uint32_t type = 0x00, buildCmd = 0x04, ctrl1 = 0x08, ctrl2 = 0x0C, size = 0x48;
    }

    // The setup every pad command starts with: control words, command word and sizes for command `cmd` from the
    // driver table, stored in the exchange of the pad's port and slot. cmd < 0 means "the pad's id" (re-read from
    // +0xC1 for each step, as PadPoll does).
    inline void setupCommand(Ctx &c, uint32_t p, int32_t cmd)
    {
        const uint32_t port = ld16(c, p + 0x1AC), slot = ld16(c, p + 0x1AE);
        auto id = [&] { return cmd < 0 ? ld8(c, p + 0xC1) : static_cast<uint32_t>(cmd); };
        uint32_t v = call(c, mod(c, 0x05BF8), id(), ld32(c, p + 0x1B8), ld8(c, p + 0xC2)); // DriverCtrl1
        call(c, mod(c, 0x05250), port, slot, v);                                          // TdSetCtrl1
        v = call(c, mod(c, 0x05C90), id(), ld32(c, p + 0x1B8));                            // DriverCtrl2
        call(c, mod(c, 0x052A0), port, slot, v);                                          // TdSetCtrl2
        v = call(c, mod(c, 0x05D64), id());                                               // Ctrl3
        call(c, mod(c, 0x052F0), port, slot, v);                                          // TdSetCtrl3
        v = call(c, mod(c, 0x05D24), id());                                               // SendSize
        call(c, mod(c, 0x05390), port, slot, v);                                          // TdSetSendSize
        v = call(c, mod(c, 0x05D44), id());                                               // RecvSize
        call(c, mod(c, 0x05498), port, slot, v);                                          // TdSetRecvSize
    }

    inline uint32_t padAt(Ctx &c, uint32_t port, uint32_t slot) { return mod(c, g_pads) + port * 0x710 + slot * 0x1C4; }
    inline uint32_t tdAt(Ctx &c, uint32_t port, uint32_t slot) { return mod(c, g_tds) + port * 0x1A0 + slot * td::size; }
    inline uint32_t drvAt(Ctx &c, uint32_t i) { return mod(c, g_drivers) + i * drv::size; }

    // The driver-table calls (0x5C90, 0x5DB4..0x637C): the function at word `slot` of the first driver whose type
    // is the pad id's high nibble, called with a1 (as a0; a1 unchanged, a2 = the driver index). Drivers without
    // that function are skipped. 0 when none has one.
    inline void driverCall(Ctx &c, uint32_t slotOffset)
    {
        const uint32_t type = (arg(c, 0) & 0xFF) >> 4, a1 = arg(c, 1);
        for (int32_t i = 0; i < static_cast<int32_t>(ld32(c, mod(c, g_driverCount))); ++i)
        {
            const uint32_t d = drvAt(c, i);
            if (ld8(c, d + drv::type) != type)
                continue;
            const uint32_t f = ld32(c, d + slotOffset);
            if (f == 0)
                continue;
            c.v0 = f; // v0 holds f when it is called
            call(c, f, a1, a1, i);
            return;
        }
        ret(c, 0);
    }

    // The second half of every pad command: hands the command bytes at p+0x108 to the pad's exchange, wakes the
    // main thread (flag 0x80) and waits for the transfer (0x100). True when it went through; the reply is then at
    // p+0x128 (shifted one byte on a multitap port, mode 1). The caller ends with exchangeDone().
    inline bool exchange(Ctx &c, uint32_t p, uint32_t port, uint32_t slot)
    {
        call(c, mod(c, 0x053E0), port, slot, 0, p + 0x108);                     // TdSetSend
        call(c, mod(c, stub::SetEventFlag), ld32(c, p + 0x1A8), 0x80);
        call(c, mod(c, 0x0006C), ld32(c, p + 0x1A8), 0x100, 0x10, 0);         // WaitEvent
        if (call(c, mod(c, 0x05340), port, slot) != 0)                          // TdError
            return false;
        call(c, mod(c, 0x054E8), port, slot, 0, p + 0x128);                     // TdGetRecv
        if (ld32(c, p + 0x1B8) == 1)
            call(c, mod(c, 0x008B4), p + 0x128);                                // ShiftReply
        return true;
    }
    // tells the main thread the command is finished (flag 0x200)
    inline void exchangeDone(Ctx &c, uint32_t p) { call(c, mod(c, stub::SetEventFlag), ld32(c, p + 0x1A8), 0x200); }
}
