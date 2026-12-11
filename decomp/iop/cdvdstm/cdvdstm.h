// cdvdstm.irx (Sony "cdvd_st_driver" 2.2, CD/DVD streaming): offsets of its import stubs and globals. Offsets are
// from the module's start (text at 0, rodata 0x4280, data 0x4670, sbss 0x4770, bss 0x4780-0x4C00). Symbols are
// stripped; the names are ours, following ps2sdk's open reimplementation of the same module (iop/cdvd/cdvdstm),
// which helped to read the code. The code here copies the disc's module, not ps2sdk.
//
// What it does: an iomanX device "cdrom_stm" whose devctl calls run three streams:
//   0x4393 / 0x4394 the IOP stream (sceCdStream0: banks of a ring buffer in IOP RAM, filled by sceCdRE reads)
//   0x4396 the EE stream (the same, copied to EE memory by SIF DMA)
//   0x4398 the EE CD-DA stream (sceCdReadCDDA, 2352-byte sectors)
// Each stream's reads are chained from cdvdman's stream callbacks (sceCdstm0Cb / sceCdstm1Cb) and alarms.
#pragma once
#include "iop_decomp.h"

namespace cdvdstm
{
    using namespace iop_decomp;

    // Import stubs (jr ra; li zero, ordinal), called like any function.
    namespace stub
    {
        constexpr uint32_t Kprintf              = 0x04064; // sysmem 14
        constexpr uint32_t RegisterLibraryEntries = 0x04088; // loadcore 6
        constexpr uint32_t ReleaseLibraryEntries = 0x04090; // loadcore 7
        constexpr uint32_t CpuSuspendIntr       = 0x040B4; // intrman 17
        constexpr uint32_t CpuResumeIntr        = 0x040BC; // intrman 18
        constexpr uint32_t QueryIntrContext     = 0x040C4; // intrman 23
        constexpr uint32_t printf               = 0x040E8; // stdio 4
        constexpr uint32_t DelayThread          = 0x0410C; // thbase 33
        constexpr uint32_t iSetAlarm            = 0x04114; // thbase 36
        constexpr uint32_t CancelAlarm          = 0x0411C; // thbase 37
        constexpr uint32_t iCancelAlarm         = 0x04124; // thbase 38
        constexpr uint32_t SetEventFlag         = 0x04148; // thevent 6
        constexpr uint32_t iSetEventFlag        = 0x04150; // thevent 7
        constexpr uint32_t ClearEventFlag       = 0x04158; // thevent 8
        constexpr uint32_t iClearEventFlag      = 0x04160; // thevent 9
        constexpr uint32_t WaitEventFlag        = 0x04168; // thevent 10
        constexpr uint32_t CreateSema           = 0x0418C; // thsemap 4
        constexpr uint32_t DeleteSema           = 0x04194; // thsemap 5
        constexpr uint32_t SignalSema           = 0x0419C; // thsemap 6
        constexpr uint32_t WaitSema             = 0x041A4; // thsemap 8
        constexpr uint32_t sceSifSetDma         = 0x041C8; // sifman 7
        constexpr uint32_t sceSifDmaStat        = 0x041D0; // sifman 8
        constexpr uint32_t AddDrv               = 0x041F4; // ioman 20
        constexpr uint32_t DelDrv               = 0x041FC; // ioman 21
        constexpr uint32_t sceCdSync            = 0x04220; // cdvdman 11
        constexpr uint32_t sceCdGetDiskType     = 0x04228; // cdvdman 12
        constexpr uint32_t sceCdBreak           = 0x04230; // cdvdman 39
        constexpr uint32_t sceCdReadCDDA        = 0x04238; // cdvdman 40
        constexpr uint32_t sceCdNop             = 0x04240; // cdvdman 46
        constexpr uint32_t sceCdstm0Cb          = 0x04248; // cdvdman 48
        constexpr uint32_t sceCdstm1Cb          = 0x04250; // cdvdman 49
        constexpr uint32_t sceCdSC              = 0x04258; // cdvdman 50
        constexpr uint32_t sceCdStStop          = 0x04260; // cdvdman 61
        constexpr uint32_t sceCdRE              = 0x04268; // cdvdman 114
    }

    // The module's own functions
    constexpr uint32_t fn_vCancelAlarm          = 0x00000;
    constexpr uint32_t fn_vSetEventFlag         = 0x00050;
    constexpr uint32_t fn_vClearEventFlag       = 0x000A0;
    constexpr uint32_t fn_IopReadTimeout        = 0x00174; // alarm callback
    constexpr uint32_t fn_Stream0Bytes          = 0x001B8;
    constexpr uint32_t fn_sceCdStream0          = 0x00358;
    constexpr uint32_t fn_IopStreamHandler      = 0x00384;
    constexpr uint32_t fn_IopStreamIntr         = 0x00D30; // stream callback / alarm callback
    constexpr uint32_t fn_DevDeinit             = 0x013B0;
    constexpr uint32_t fn_EeReadTimeout         = 0x016D0; // alarm callback
    constexpr uint32_t fn_EeStreamHandler       = 0x01724;
    constexpr uint32_t fn_EeStreamIntr          = 0x02230;
    constexpr uint32_t fn_EeCddaStreamHandler   = 0x0289C;
    constexpr uint32_t fn_EeCddaStreamIntr      = 0x03530;
    constexpr uint32_t fn_CopyMemory            = 0x03C10;

    // Strings (.rodata)
    constexpr uint32_t str_DummyEntry   = 0x04290; // "Dummy Entry Called\n"
    constexpr uint32_t str_IopTimeout   = 0x042A4; // "Stm Iop Read Time Out %d(msec)\n"
    constexpr uint32_t str_Stream0Call  = 0x042C4; // "sceCdStream0 call read size= %d mode= %d addr= %08x\n"
    constexpr uint32_t str_Stream0Blk   = 0x042FC; // "sceCdStream0 BLK cur_size= %d req_size= %d err 0x%x\n"
    constexpr uint32_t str_StreamCall   = 0x04334; // "CD Stream Call mode= %d\n"
    constexpr uint32_t str_IopBuffer    = 0x04350; // "Stream Buffer 1Bank %dbyte %dbanks addr:%08x %dbyte used.\n"
    constexpr uint32_t str_IopOverRun   = 0x0438C; // "CD read buffer over run %d %d %d %d %d gp %d pp %d\n"
    constexpr uint32_t str_IopIntr      = 0x043C0; // "Intr Read call\n"
    constexpr uint32_t str_IopRetry     = 0x043D0; // "Stm Rtry stmstart:%d err:%02x retry:%d\n"
    constexpr uint32_t str_IopError     = 0x043F8; // "IOP Stream read Error code= 0x%02x retry= %d\n"
    constexpr uint32_t str_OnError      = 0x04428; // "On err %08x\n"
    constexpr uint32_t str_RetryStart   = 0x04438; // "Stm Rtry Start Tgt=%d Cur= %d\n"
    constexpr uint32_t str_IopFull      = 0x04458; // "read Full %d %d %d %d %d gp %d pp %d spn %d\n"
    constexpr uint32_t str_EeBuffer     = 0x044F0; // "Stream Buffer 1Bank %dbyte %dbanks %dbyte used\n"
    constexpr uint32_t str_EeOverRun    = 0x04520; // "CD read buffer over run %d %d %d %d %d gp %d pp %d\n"
    constexpr uint32_t str_EeIntr       = 0x04554; // "Intr EE Stm Read call\n"
    constexpr uint32_t str_EeError      = 0x0456C; // "EE Stream read LBN= %d Error code= 0x%02x retry= %d\n"
    constexpr uint32_t str_OnRetry      = 0x045A4; // "On Retry retry %d err %08x\n"
    constexpr uint32_t str_ReadFail     = 0x045C0; // "Stm Read Call fail\n"
    constexpr uint32_t str_EeFull       = 0x045D4; // "read Full %d %d %d %d %d gp %d pp %d spn %d\n"
    constexpr uint32_t str_ReadFail1    = 0x04604; // "Stm Read Call1 fail\n"
    constexpr uint32_t str_CddaBuffer   = 0x0461C; // "DA Stream Buffer 1Bank %dbyte %dbanks %dbyte used\n"
    constexpr uint32_t str_CddaIntr     = 0x04650; // "Intr EE DA Stm Read call\n"
    constexpr uint32_t str_UnsupportedDevctl = 0x04488; // "Un-support devctl %08x\n"
    constexpr uint32_t str_NullDev      = 0x044A0; // "nulldev0 call\n"
    constexpr uint32_t str_DevName      = 0x044BC; // "cdrom_stm"
    constexpr uint32_t str_EeTimeout    = 0x044D0; // "Stm EE Read Time Out %d(msec)\n"

    // Globals
    constexpr uint32_t g_exports        = 0x4010;  // the "cdvdstm" export table
    constexpr uint32_t g_verbose        = 0x4688;  // > 0: debug messages
    constexpr uint32_t g_inDelDrv       = 0x4690;  // 1 while the module is being unloaded (devctl refuses)
    // the IOP stream
    constexpr uint32_t g_iopBufMax      = 0x4694;  // buffer size given
    constexpr uint32_t g_iopBankBytes   = 0x4698;  // bytes per bank (sectors per bank << 11)
    constexpr uint32_t g_iopBankMax     = 0x469C;  // banks
    constexpr uint32_t g_iopBuffer      = 0x46A0;
    constexpr uint32_t g_iopBankSectors = 0x46A4;  // sectors per bank
    constexpr uint32_t g_iopLastError   = 0x46A8;
    constexpr uint32_t g_iopRetryError  = 0x46AC;
    constexpr uint32_t g_iopRetryCount  = 0x46B0;
    constexpr uint32_t g_device         = 0x4720;  // the iomanX device "cdrom_stm"
    // the EE stream (and the CD-DA one)
    constexpr uint32_t g_eeLastError    = 0x4740;
    constexpr uint32_t g_eeBufSize      = 0x4744;
    constexpr uint32_t g_eeBankBytes    = 0x4748;
    constexpr uint32_t g_eeBankMax      = 0x474C;
    constexpr uint32_t g_eeBuffer       = 0x4750;
    constexpr uint32_t g_eeBankSectors  = 0x4754;
    constexpr uint32_t g_eeRetryError   = 0x4758;
    constexpr uint32_t g_eeRetryCount   = 0x475C;
    constexpr uint32_t g_cddaSectorBytes = 0x4760; // 0x930 (2352)
    constexpr uint32_t g_cddaRetryCount = 0x4764;
    constexpr uint32_t g_stream0Mode    = 0x4770;  // (.sbss) sceCdRMode for sceCdStream0 (all 0)
    constexpr uint32_t g_iopTarget      = 0x4780;  // the sector the last IOP stream read started at
    constexpr uint32_t g_sema           = 0x4784;  // devctl's semaphore
    constexpr uint32_t g_cdIntrEvent    = 0x4788;  // cdvdman's interrupt event flag (bit 3: a read finished)
    constexpr uint32_t g_iopUsed        = 0x4790;  // u8[512]: 1 when the IOP stream bank holds data
    constexpr uint32_t g_iopLsn         = 0x4990;  // the next sector to read
    constexpr uint32_t g_iopBankGp      = 0x4994;  // the bank being filled
    constexpr uint32_t g_iopBankCur     = 0x4998;  // the bank being read out
    constexpr uint32_t g_iopBankOffs    = 0x499C;  // bytes read out of it
    constexpr uint32_t g_iopMode        = 0x49A0;  // sceCdRMode {trycount, spindlctrl, datapattern}
    constexpr uint32_t g_iopStmStart    = 0x49A4;  // 1 = starting, 2 = seek pending, 0 = running
    constexpr uint32_t g_iopClock       = 0x49A8;  // iop_sys_clock_t {lo, hi} for its alarms
    constexpr uint32_t g_eeDma          = 0x49B0;  // SifDmaTransfer {src, dest, size, attr}: the EE stream's copy
    constexpr uint32_t g_eeTarget       = 0x49C0;  // the sector the last EE stream read started at
    constexpr uint32_t g_cddaDma        = 0x49C8;  // SifDmaTransfer: the CD-DA stream's copy
    constexpr uint32_t g_cddaTarget     = 0x49D8;  // the sector the last CD-DA stream read started at
    constexpr uint32_t g_eeUsed         = 0x49E0;  // u8[512]
    constexpr uint32_t g_eeLsn          = 0x4BE0;
    constexpr uint32_t g_eeBankGp       = 0x4BE4;
    constexpr uint32_t g_eeBankCur      = 0x4BE8;
    constexpr uint32_t g_eeBankOffs     = 0x4BEC;
    constexpr uint32_t g_eeMode         = 0x4BF0;
    constexpr uint32_t g_eeStmStart     = 0x4BF4;
    constexpr uint32_t g_eeClock        = 0x4BF8;

    // a word stored with swl/swr (the result pointer may be unaligned): byte by byte
    inline void StoreUnaligned(Ctx &c, uint32_t address, uint32_t v)
    {
        for (uint32_t i = 0; i < 4; ++i)
            st8(c, address + i, v >> (8 * i));
    }

    // cdvdman's disc types the streams accept (PS1 CD, PS1 CD-DA, PS2 CD, PS2 CD-DA, PS2 DVD); others get 0xFD
    inline bool StreamDisc(uint32_t type) { return type >= 0x10 && type <= 0x14; }

    // printf-style debug message when g_verbose > 0 (the original tests it at each one)
    inline bool Verbose(Ctx &c) { return static_cast<int32_t>(ld32(c, mod(c, g_verbose))) > 0; }
}
