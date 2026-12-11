// sio2d.irx (Sony SIO2 device driver, module "sio2d" v2.3): finds out what is plugged into each port (a controller
// answers the pad "0x42" command, a memory card the "0x81 0xF3" one), once a second per port from its own thread,
// and hands each device to the driver registered for that kind (dbcman registers them). It also wraps
// SecrAuthCard behind a lock. Built without optimisation: every function keeps its arguments in the caller's
// argument slots (entry sp+0..0xC, which homeArgs() copies) and its locals in its stack frame.
// Module offsets: text 0, rodata 0x1B20, data 0x1BC0, bss 0x1BE0-0x2D60. Symbols are stripped; the names are ours.
#pragma once
#include "iop_decomp.h"

namespace sio2d
{
    using namespace iop_decomp;

    // Import stubs (jr ra; li zero, ordinal), called like any function.
    namespace stub
    {
        constexpr uint32_t Kprintf                     = 0x019B4; // sysmem 14
        constexpr uint32_t RegisterLibraryEntries      = 0x019D8; // loadcore 6
        constexpr uint32_t printf                      = 0x019FC; // stdio 4
        constexpr uint32_t memcpy                      = 0x01A20; // sysclib 12
        constexpr uint32_t CreateThread                = 0x01A44; // thbase 4
        constexpr uint32_t StartThread                 = 0x01A4C; // thbase 6
        constexpr uint32_t CreateSema                  = 0x01A70; // thsemap 4
        constexpr uint32_t SignalSema                  = 0x01A78; // thsemap 6
        constexpr uint32_t WaitSema                    = 0x01A80; // thsemap 8
        constexpr uint32_t WaitVblankEnd               = 0x01AA4; // vblank 5
        constexpr uint32_t sio2_transfer               = 0x01AC8; // sio2man 51
        constexpr uint32_t sio2_pad_transfer_init_lock = 0x01AD0; // sio2man 61 (takes the lock)
        constexpr uint32_t sio2_transfer_reset_unlock  = 0x01AD8; // sio2man 62 (gives the lock back)
        constexpr uint32_t sio2_mc_transfer_init_lock  = 0x01AE0; // sio2man 63 (takes the lock)
        constexpr uint32_t SecrAuthCard                = 0x01B04; // secrman 6
    }

    // The module's own functions that others call.
    namespace fn
    {
        constexpr uint32_t Sio2dProbeAttach   = 0x00198;
        constexpr uint32_t Sio2dDriversInit   = 0x007B4;
        constexpr uint32_t Sio2dHasDriverType = 0x00834;
        constexpr uint32_t Sio2dPadProbe      = 0x00978;
        constexpr uint32_t Sio2dMcProbe       = 0x00A1C;
        constexpr uint32_t Sio2dThread        = 0x00AE4;
        constexpr uint32_t Sio2dInit          = 0x00E7C;
        constexpr uint32_t Sio2dStop          = 0x0108C;
        constexpr uint32_t Sio2dInitTransfers = 0x01170;
        constexpr uint32_t Sio2dPadSetup      = 0x01350;
        constexpr uint32_t Sio2dPadTransfer   = 0x014D8;
        constexpr uint32_t Sio2dPadResult     = 0x01518;
        constexpr uint32_t Sio2dMcSetup       = 0x0161C;
        constexpr uint32_t Sio2dMcResult      = 0x017F8;
        constexpr uint32_t Sio2dMcTransfer    = 0x01880;
    }

    // Data and globals.
    constexpr uint32_t g_exports        = 0x01940; // library entry table (in .text)
    constexpr uint32_t s_invalidType    = 0x01B28; // "sio2d: invalid type\n"
    constexpr uint32_t s_attachError    = 0x01B40; // "sio2d: sio2ProbAttach error\n"
    constexpr uint32_t k_padProbeCmd    = 0x01B60; // 8 bytes: 01 42 00 00 00 00 00 00 (pad "read data")
    constexpr uint32_t s_registerFailed = 0x01B68; // "sio2d: RegisterLibraryEntries Faild\n"
    constexpr uint32_t s_refresh        = 0x01B90; // "Sio2dDrv: Refresh request from EE\n"
    constexpr uint32_t g_tick           = 0x01BD8; // thread rounds (one per vblank); tick % 60 picks the port
    constexpr uint32_t g_running        = 0x01BE0; // 1 once the thread has started
    constexpr uint32_t g_driverCount    = 0x01BE4; // size of g_drivers (16)
    constexpr uint32_t g_threadId       = 0x01BE8;
    constexpr uint32_t g_sema           = 0x01BEC; // guards g_drivers and the probing
    constexpr uint32_t g_secrSema       = 0x01BF0; // guards SecrAuthCard
    constexpr uint32_t g_drivers        = 0x01BF4; // Driver *[16]
    constexpr uint32_t g_devices        = 0x01C38; // Device [4 ports][4 slots]
    constexpr uint32_t g_padTd          = 0x01DC0; // sio2_transfer_data for the pad command
    constexpr uint32_t g_padIn          = 0x01E58; // its send buffer (0x100)
    constexpr uint32_t g_padOut         = 0x01F58; // its receive buffer (0x100)
    constexpr uint32_t g_padCtrl1       = 0x02058; // port control words used for pads
    constexpr uint32_t g_padCtrl2       = 0x0205C;
    constexpr uint32_t g_mcTd           = 0x02060; // sio2_transfer_data for the memory-card command (DMA)
    constexpr uint32_t g_mcCtrl1        = 0x020F4;
    constexpr uint32_t g_mcCtrl2        = 0x020F8;
    constexpr uint32_t g_mcIn           = 0x02100; // DMA send buffer
    constexpr uint32_t g_mcOut          = 0x02730; // DMA receive buffer

    // sio2_transfer_data (sio2man)
    namespace td
    {
        constexpr uint32_t stat6c = 0x00, port_ctrl1 = 0x04, port_ctrl2 = 0x14, regdata = 0x28;
        constexpr uint32_t in_size = 0x6C, out_size = 0x70, in = 0x74, out = 0x78;
        constexpr uint32_t in_dma_addr = 0x7C, in_dma_size = 0x80, in_dma_count = 0x84;
        constexpr uint32_t out_dma_addr = 0x88, out_dma_size = 0x8C, out_dma_count = 0x90;
    }
    // Device: one per port and slot
    namespace dev
    {
        constexpr uint32_t port = 0x00, slot = 0x04, type = 0x08, attached = 0x10, driver = 0x14, size = 0x18;
    }
    // Driver (registered with Sio2dRegisterDriver): probe(dev) and attach(dev) return 1 when they take the device
    namespace drv
    {
        constexpr uint32_t probe = 0x0C, attach = 0x10, type = 0x28;
    }
    constexpr uint32_t TYPE_PAD = 1, TYPE_MC = 2;

    inline uint32_t device(Ctx &c, uint32_t port, uint32_t slot)
    {
        return mod(c, g_devices) + port * 0x60 + slot * dev::size;
    }
    inline uint32_t driverSlot(Ctx &c, uint32_t i) { return mod(c, g_drivers) + i * 4; }

    // The unoptimised code's prologue stores a0..a(n-1) in the caller's argument slots (entry sp+0, +4, ...).
    inline void homeArgs(Ctx &c, int n)
    {
        for (int i = 0; i < n; ++i)
            st32(c, c.sp + 4u * i, c.a[i]);
    }
}
