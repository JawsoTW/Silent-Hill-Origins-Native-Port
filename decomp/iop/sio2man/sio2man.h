// sio2man.irx (Sony SIO2 manager, module "sio2man" v2.4): offsets of its import stubs, globals and hardware.
// SIO2 is the controller / memory-card port. padman and mc2_d hand sio2man a transfer (sio2_transfer_data, below);
// sio2man's thread writes it to the SIO2 registers, starts it, waits for the SIO2 interrupt and reads the result.
// Module offsets: text 0, rodata 0xF40, data 0xFA0, bss 0xFC0-0xFF0. Symbols are stripped; function names follow
// the export table (ordinal order) and PS2SDK's names for the same library, global names are ours.
#pragma once
#include "iop_decomp.h"

namespace sio2man
{
    using namespace iop_decomp;

    // Import stubs (jr ra; li zero, ordinal), called like any function.
    namespace stub
    {
        constexpr uint32_t RegisterLibraryEntries = 0x00D94; // loadcore 6
        constexpr uint32_t RegisterIntrHandler    = 0x00DB8; // intrman 4
        constexpr uint32_t ReleaseIntrHandler     = 0x00DC0; // intrman 5
        constexpr uint32_t EnableIntr             = 0x00DC8; // intrman 6
        constexpr uint32_t DisableIntr            = 0x00DD0; // intrman 7
        constexpr uint32_t CpuSuspendIntr         = 0x00DD8; // intrman 17
        constexpr uint32_t CpuResumeIntr          = 0x00DE0; // intrman 18
        constexpr uint32_t printf                 = 0x00E04; // stdio 4
        constexpr uint32_t sceSetSliceDMA         = 0x00E28; // dmacman 28
        constexpr uint32_t sceStartDMA            = 0x00E30; // dmacman 32
        constexpr uint32_t sceSetDMAPriority      = 0x00E38; // dmacman 33
        constexpr uint32_t sceEnableDMAChannel    = 0x00E40; // dmacman 34
        constexpr uint32_t sceDisableDMAChannel   = 0x00E48; // dmacman 35
        constexpr uint32_t CreateThread           = 0x00E6C; // thbase 4
        constexpr uint32_t StartThread            = 0x00E74; // thbase 6
        constexpr uint32_t GetThreadId            = 0x00E7C; // thbase 20
        constexpr uint32_t CreateEventFlag        = 0x00EA0; // thevent 4
        constexpr uint32_t SetEventFlag           = 0x00EA8; // thevent 6
        constexpr uint32_t iSetEventFlag          = 0x00EB0; // thevent 7
        constexpr uint32_t ClearEventFlag         = 0x00EB8; // thevent 8
        constexpr uint32_t WaitEventFlag          = 0x00EC0; // thevent 10
        constexpr uint32_t CreateSema             = 0x00EE4; // thsemap 4
        constexpr uint32_t SignalSema             = 0x00EEC; // thsemap 6
        constexpr uint32_t WaitSema               = 0x00EF4; // thsemap 8
        constexpr uint32_t ReferSemaStatus        = 0x00EFC; // thsemap 11
        constexpr uint32_t look_ctype_table       = 0x00F20; // sysclib 8
        constexpr uint32_t strncmp                = 0x00F28; // sysclib 29
        constexpr uint32_t strtol                 = 0x00F30; // sysclib 36
    }

    // The module's own functions that others call.
    namespace fn
    {
        constexpr uint32_t sio2_ctrl_set        = 0x00000;
        constexpr uint32_t sio2_ctrl_get        = 0x00014;
        constexpr uint32_t sio2_stat6c_get      = 0x00028;
        constexpr uint32_t sio2_portN_ctrl1_set = 0x0003C;
        constexpr uint32_t sio2_portN_ctrl2_set = 0x0006C;
        constexpr uint32_t sio2_stat70_get      = 0x0009C;
        constexpr uint32_t sio2_regN_set        = 0x000B0;
        constexpr uint32_t sio2_stat74_get      = 0x000E0;
        constexpr uint32_t sio2_data_out        = 0x00144;
        constexpr uint32_t sio2_data_in         = 0x00154;
        constexpr uint32_t sio2_stat_set        = 0x00164;
        constexpr uint32_t sio2_stat_get        = 0x00178;
        constexpr uint32_t Sio2CtrlInit         = 0x0018C;
        constexpr uint32_t Sio2CtrlReset        = 0x001AC;
        constexpr uint32_t Sio2SendTransfer     = 0x001D4;
        constexpr uint32_t Sio2CtrlStart        = 0x002FC;
        constexpr uint32_t Sio2RecvTransfer     = 0x00324;
        constexpr uint32_t Sio2BasicThread      = 0x0039C;
        constexpr uint32_t Sio2IntrHandler      = 0x00584;
        constexpr uint32_t Sio2CreateEventFlag  = 0x005C0;
        constexpr uint32_t Sio2CreateThread     = 0x005EC;
        constexpr uint32_t sio2_pad_transfer_init = 0x00904;
        constexpr uint32_t sio2_mc_transfer_init  = 0x00954;
        constexpr uint32_t sio2_transfer_reset    = 0x00AEC;
    }

    // Data and globals.
    constexpr uint32_t s_wakeupWhy       = 0x00F48; // "SIO2_BASIC_THREAD : why I wakeup ? %08lx\n"
    constexpr uint32_t s_thpri           = 0x00F74; // "thpri="
    constexpr uint32_t s_invalidPriority = 0x00F7C; // "SIO2MAN:invalid priority_main %d\n"
    constexpr uint32_t g_exports         = 0x00C60; // library entry table (in .text)
    constexpr uint32_t g_loaded          = 0x00FB8; // set once the module has started (a second load gives up)
    constexpr uint32_t g_sema            = 0x00FC0; // transfer lock (pad/mc *_transfer_init ... transfer_reset)
    constexpr uint32_t g_intrData        = 0x00FC8; // handed to the interrupt handler; +4 is g_eventFlag
    constexpr uint32_t g_eventFlag       = 0x00FCC; // event bits between callers, the thread and the interrupt
    constexpr uint32_t g_threadId        = 0x00FD0;
    constexpr uint32_t g_threadPriority  = 0x00FD4; // 0x10, or "thpri=N" from the module arguments (9..123)
    constexpr uint32_t g_transfer        = 0x00FD8; // the sio2_transfer_data the thread is working on
    constexpr uint32_t g_mtapChangeSlot  = 0x00FDC; // multitap hooks (set by a multitap driver; 0 = none)
    constexpr uint32_t g_mtapGetSlotMax  = 0x00FE0;
    constexpr uint32_t g_mtapGetSlotMax2 = 0x00FE4;
    constexpr uint32_t g_mtapUpdateSlots = 0x00FE8;

    // Event flag bits: a caller sets a request bit, the thread answers with the bit above it.
    constexpr uint32_t EV_PAD_REQ = 0x1, EV_PAD_ACK = 0x2, EV_MC_REQ = 0x4, EV_MC_ACK = 0x8;
    constexpr uint32_t EV_MTAP_REQ = 0x10, EV_MTAP_ACK = 0x20, EV_RM_REQ = 0x40, EV_RM_ACK = 0x80;
    constexpr uint32_t EV_UNK_REQ = 0x100, EV_UNK_ACK = 0x200;
    constexpr uint32_t EV_TRANSFER = 0x400, EV_TRANSFER_DONE = 0x800, EV_RESET = 0x1000, EV_INTR = 0x2000;
    constexpr uint32_t EV_UNLOCK = 0x4000;

    // sio2_transfer_data (what padman/mc2_d pass to sio2_transfer)
    namespace td
    {
        constexpr uint32_t stat6c = 0x00, port_ctrl1 = 0x04, port_ctrl2 = 0x14, stat70 = 0x24, regdata = 0x28;
        constexpr uint32_t stat74 = 0x68, in_size = 0x6C, out_size = 0x70, in = 0x74, out = 0x78;
        constexpr uint32_t in_dma_addr = 0x7C, in_dma_size = 0x80, in_dma_count = 0x84;
        constexpr uint32_t out_dma_addr = 0x88, out_dma_size = 0x8C, out_dma_count = 0x90;
    }

    // SIO2 hardware registers (KSEG1 addresses, as the code uses them)
    namespace hw
    {
        constexpr uint32_t REGN       = 0xBF808200; // 16 words: the transfer's command list
        constexpr uint32_t PORT_CTRL1 = 0xBF808240; // per port, 8 bytes apart
        constexpr uint32_t PORT_CTRL2 = 0xBF808244;
        constexpr uint32_t DATA_OUT   = 0xBF808260; // byte FIFO to the device
        constexpr uint32_t DATA_IN    = 0xBF808264; // byte FIFO from the device
        constexpr uint32_t CTRL       = 0xBF808268;
        constexpr uint32_t STAT6C     = 0xBF80826C;
        constexpr uint32_t STAT70     = 0xBF808270;
        constexpr uint32_t STAT74     = 0xBF808274;
        constexpr uint32_t UNKN78     = 0xBF808278;
        constexpr uint32_t UNKN7C     = 0xBF80827C;
        constexpr uint32_t STAT       = 0xBF808280;
    }

    constexpr uint32_t IOP_DMAC_SIO2in = 11, IOP_DMAC_SIO2out = 12, IOP_IRQ_SIO2 = 0x11;
}
