// sdrdrv.irx (Sony "sdr_driver" 4.0.1, the EE's remote control for libsd): offsets of its import stubs and
// globals. Offsets are from the module's start (text at 0, rodata 0x1330, data 0x14C0, bss 0x14F0-0x1CC8). Symbols
// are stripped; the names are ours, from what the code does (Sony's sceSdr* names where it exports them).
//
// What it does: an RPC server (0x80000701) whose function numbers are libsd calls (0x8000 sceSdInit, 0x8010
// sceSdSetParam, ...); each runs the call with the words the EE sent and sends back one word (or a block for the
// batch and effect calls). A second thread passes libsd's DMA-done and SPU2 interrupts back to the EE as RPC calls
// to the EE's server 0x80000704.
#pragma once
#include "iop_decomp.h"

namespace sdrdrv
{
    using namespace iop_decomp;

    // Import stubs (jr ra; li zero, ordinal), called like any function.
    namespace stub
    {
        constexpr uint32_t sceSdInit                 = 0x010D4; // libsd 4
        constexpr uint32_t sceSdSetParam             = 0x010DC; // libsd 5
        constexpr uint32_t sceSdGetParam             = 0x010E4; // libsd 6
        constexpr uint32_t sceSdSetSwitch            = 0x010EC; // libsd 7
        constexpr uint32_t sceSdGetSwitch            = 0x010F4; // libsd 8
        constexpr uint32_t sceSdSetAddr              = 0x010FC; // libsd 9
        constexpr uint32_t sceSdGetAddr              = 0x01104; // libsd 10
        constexpr uint32_t sceSdSetCoreAttr          = 0x0110C; // libsd 11
        constexpr uint32_t sceSdGetCoreAttr          = 0x01114; // libsd 12
        constexpr uint32_t sceSdNote2Pitch           = 0x0111C; // libsd 13
        constexpr uint32_t sceSdPitch2Note           = 0x01124; // libsd 14
        constexpr uint32_t sceSdProcBatch            = 0x0112C; // libsd 15
        constexpr uint32_t sceSdProcBatchEx          = 0x01134; // libsd 16
        constexpr uint32_t sceSdVoiceTrans           = 0x0113C; // libsd 17
        constexpr uint32_t sceSdBlockTrans           = 0x01144; // libsd 18
        constexpr uint32_t sceSdVoiceTransStatus     = 0x0114C; // libsd 19
        constexpr uint32_t sceSdBlockTransStatus     = 0x01154; // libsd 20
        constexpr uint32_t sceSdSetEffectAttr        = 0x0115C; // libsd 23
        constexpr uint32_t sceSdGetEffectAttr        = 0x01164; // libsd 24
        constexpr uint32_t sceSdClearEffectWorkArea  = 0x0116C; // libsd 25
        constexpr uint32_t sceSdSetTransIntrHandler  = 0x01174; // libsd 26
        constexpr uint32_t sceSdSetSpu2IntrHandler   = 0x0117C; // libsd 27
        constexpr uint32_t sceSdStopTrans            = 0x01184; // libsd 30
        constexpr uint32_t sceSdCleanEffectWorkArea  = 0x0118C; // libsd 31
        constexpr uint32_t sceSdSetEffectMode        = 0x01194; // libsd 32
        constexpr uint32_t sceSdSetEffectModeParams  = 0x0119C; // libsd 33
        constexpr uint32_t Kprintf                   = 0x011C0; // sysmem 14
        constexpr uint32_t CpuSuspendIntr            = 0x011E4; // intrman 17
        constexpr uint32_t CpuResumeIntr             = 0x011EC; // intrman 18
        constexpr uint32_t RegisterLibraryEntries    = 0x01210; // loadcore 6
        constexpr uint32_t ReleaseLibraryEntries     = 0x01218; // loadcore 7
        constexpr uint32_t sceSifInitRpc             = 0x0123C; // sifcmd 14
        constexpr uint32_t sceSifBindRpc             = 0x01244; // sifcmd 15
        constexpr uint32_t sceSifCallRpc             = 0x0124C; // sifcmd 16
        constexpr uint32_t sceSifRegisterRpc         = 0x01254; // sifcmd 17
        constexpr uint32_t sceSifSetRpcQueue         = 0x0125C; // sifcmd 19
        constexpr uint32_t sceSifRpcLoop             = 0x01264; // sifcmd 22
        constexpr uint32_t sceSifRemoveRpc           = 0x0126C; // sifcmd 24
        constexpr uint32_t sceSifRemoveRpcQueue      = 0x01274; // sifcmd 25
        constexpr uint32_t look_ctype_table          = 0x01298; // sysclib 8
        constexpr uint32_t strncmp                   = 0x012A0; // sysclib 29
        constexpr uint32_t strtol                    = 0x012A8; // sysclib 36
        constexpr uint32_t CreateThread              = 0x012CC; // thbase 4
        constexpr uint32_t DeleteThread              = 0x012D4; // thbase 5
        constexpr uint32_t StartThread               = 0x012DC; // thbase 6
        constexpr uint32_t TerminateThread           = 0x012E4; // thbase 10
        constexpr uint32_t ChangeThreadPriority      = 0x012EC; // thbase 14
        constexpr uint32_t GetThreadId               = 0x012F4; // thbase 20
        constexpr uint32_t ReferThreadStatus         = 0x012FC; // thbase 22
        constexpr uint32_t SleepThread               = 0x01304; // thbase 24
        constexpr uint32_t iWakeupThread             = 0x0130C; // thbase 26
        constexpr uint32_t iCancelWakeupThread       = 0x01314; // thbase 28
    }

    // The module's own functions
    constexpr uint32_t fn_SdrStart                 = 0x00000;
    constexpr uint32_t fn_SdrUnload                = 0x00284;
    constexpr uint32_t fn_SdrMainThread            = 0x004E0;
    constexpr uint32_t fn_SdrRpcDispatch           = 0x00588;
    constexpr uint32_t fn_sceSdrChangeThreadPriority = 0x003D4;
    constexpr uint32_t fn_SdrCallbackLoop          = 0x00E10;
    constexpr uint32_t fn_SdrTrans0Handler         = 0x00F2C;
    constexpr uint32_t fn_SdrTrans1Handler         = 0x00F6C;
    constexpr uint32_t fn_SdrSpu2IrqHandler        = 0x00FAC;
    constexpr uint32_t fn_SdrCallbackThread        = 0x00FF0;

    // Globals
    constexpr uint32_t g_exports        = 0x1080; // the "sdrdrv" export table
    constexpr uint32_t g_mainThread     = 0x14C8; // id of the RPC server thread (SdrMainThread), 0 when none
    constexpr uint32_t g_callbackThread = 0x14CC; // id of the callback thread (SdrCallbackThread), 0 when none
    constexpr uint32_t g_result         = 0x14E0; // the one word most RPC calls send back
    constexpr uint32_t g_userCommands   = 0x14F0; // 16 user command functions for RPC 0x9000-0x90F0 (0: none)
    constexpr uint32_t g_events         = 0x1530; // 0x40 bytes: what the callback thread sends the EE
    constexpr uint32_t g_eventFlags     = 0x1530; //   word 0: 0x100 DMA channel 0 done, 0x200 channel 1 done,
                                                  //   0x400 SPU2 interrupt
    constexpr uint32_t g_eventIrqArg    = 0x1534; //   word 1: the SPU2 interrupt's argument
    constexpr uint32_t g_eventsSent     = 0x1570; // 0x40 bytes: the copy of g_events being sent
    constexpr uint32_t g_mainPriority   = 0x15B0; // priority of the RPC server thread (default 0x18)
    constexpr uint32_t g_rpcQueue       = 0x15C0; // sceSifQueueData of the RPC server
    constexpr uint32_t g_rpcServer      = 0x15E0; // sceSifServeData of server 0x80000701
    constexpr uint32_t g_callbackPriority = 0x1624; // priority of the callback thread (default 0x18)
    constexpr uint32_t g_batchCount     = 0x1630; // RPC 0x81C0/0x81D0 reply: the batch call's result,
    constexpr uint32_t g_batchResults   = 0x1634; //   then the batch's returned values
    constexpr uint32_t g_rpcBuffer      = 0x1C30; // the server's receive buffer (0x40 bytes)
    constexpr uint32_t g_effectAttr     = 0x1C70; // RPC 0x8140 reply: sceSdEffectAttr
    constexpr uint32_t g_eeClient       = 0x1CA0; // sceSifClientData bound to the EE's server 0x80000704
    constexpr uint32_t g_eeClientServer = 0x1CC4; //   its server pointer (non-zero once bound)

    // Strings
    constexpr uint32_t s_version       = 0x133C; // "SDR driver version 4.0.1 (C) SCEI\n"
    constexpr uint32_t s_thpri         = 0x1360; // "thpri="
    constexpr uint32_t s_badPriority   = 0x1368; // " SDR driver error: invalid priority %d\n"
    constexpr uint32_t s_error         = 0x1390; // " SDR driver ERROR:\n"
    constexpr uint32_t s_cbHigher      = 0x13A4; // "   callback th. priority is higher than main th. priority.\n"
    constexpr uint32_t s_priorities    = 0x13E0; // " SDR driver: thread priority: main=%d, callback=%d\n"
    constexpr uint32_t s_exitMain      = 0x1414; // " Exit rsd_main \n"
    constexpr uint32_t s_unloaded      = 0x1428; // " sdrdrv: unloaded! \n"
    constexpr uint32_t s_cbCreated     = 0x1440; // "SDR callback thread created\n"
    constexpr uint32_t s_cbDeleted     = 0x1460; // "SDR callback thread deleted\n"
    constexpr uint32_t s_unknownCmd    = 0x1480; // "SDR driver ERROR: unknown command %x \n"
    constexpr uint32_t s_bindError     = 0x14B0; // "error \n"

    // iop_thread_t, built on the stack for CreateThread
    namespace thread
    {
        constexpr uint32_t attr = 0x00, option = 0x04, entry = 0x08, stackSize = 0x0C, priority = 0x10;
    }
    constexpr uint32_t TH_C = 0x02000000;

    // Valid thread priorities: 9 to 0x7B
    inline bool validPriority(uint32_t p) { return p - 9u < 0x73u; }
}
