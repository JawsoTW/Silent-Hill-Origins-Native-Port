// libsd.irx (Sony "Sound_Device_Library" 3.3, the SPU2 driver): offsets of its import stubs and globals. Offsets
// are from the module's start (text at 0, rodata 0x4BB0, data 0x4D80, bss 0x5680-0x5CE0). Symbols are stripped;
// exported functions have Sony's sceSd* names (the export table at offset 0), the rest are ours.
//
// The SPU2's registers are reached through g_spu2 (a pointer in .data, 0xBF900000): core c's registers are at
// +c*0x400, its voice v's at +c*0x400 + v*0x10, and the "extra" core registers at +0x760 + c*0x28.
#pragma once
#include "iop_decomp.h"

namespace libsd
{
    using namespace iop_decomp;

    // Import stubs (jr ra; li zero, ordinal), called like any function.
    namespace stub
    {
        constexpr uint32_t RegisterIntrHandler = 0x04A94; // intrman 4
        constexpr uint32_t ReleaseIntrHandler  = 0x04A9C; // intrman 5
        constexpr uint32_t EnableIntr          = 0x04AA4; // intrman 6
        constexpr uint32_t DisableIntr         = 0x04AAC; // intrman 7
        constexpr uint32_t CpuSuspendIntr      = 0x04AB4; // intrman 17
        constexpr uint32_t CpuResumeIntr       = 0x04ABC; // intrman 18
        constexpr uint32_t QueryIntrContext    = 0x04AC4; // intrman 23
        constexpr uint32_t FlushDcache         = 0x04AE8; // loadcore 5
        constexpr uint32_t RegisterLibraryEntries = 0x04AF0; // loadcore 6
        constexpr uint32_t sceSifSetDma        = 0x04B14; // sifman 7
        constexpr uint32_t sceSifDmaStat       = 0x04B1C; // sifman 8
        constexpr uint32_t bzero               = 0x04B40; // sysclib 17
        constexpr uint32_t CreateEventFlag     = 0x04B64; // thevent 4
        constexpr uint32_t DeleteEventFlag     = 0x04B6C; // thevent 5
        constexpr uint32_t SetEventFlag        = 0x04B74; // thevent 6
        constexpr uint32_t iSetEventFlag       = 0x04B7C; // thevent 7
        constexpr uint32_t ClearEventFlag      = 0x04B84; // thevent 8
        constexpr uint32_t iClearEventFlag     = 0x04B8C; // thevent 9
        constexpr uint32_t WaitEventFlag       = 0x04B94; // thevent 10
    }

    // The module's own functions (filled in as they are written)
    constexpr uint32_t fn_SetEffectRegisterPair = 0x00110;
    constexpr uint32_t fn_EffectAreaEnd         = 0x01100;
    constexpr uint32_t fn_InitHardware          = 0x01550;
    constexpr uint32_t fn_DmaControl            = 0x02358;
    constexpr uint32_t fn_sceSdVoiceTrans       = 0x01890;
    constexpr uint32_t fn_sceSdVoiceTransStatus = 0x01B10;
    constexpr uint32_t fn_StackDelay            = 0x02050;
    constexpr uint32_t fn_ClearChainNext        = 0x00888;
    constexpr uint32_t fn_BlockTransStatus      = 0x02EB8;
    constexpr uint32_t fn_InitState             = 0x048C8;
    constexpr uint32_t fn_BusyWait              = 0x022B4;
    constexpr uint32_t fn_Wait                  = 0x02310;
    constexpr uint32_t fn_BlockTransWrite       = 0x02F4C;
    constexpr uint32_t fn_BlockTransRead        = 0x03174;
    constexpr uint32_t fn_SpuDelayClear         = 0x0225C;
    constexpr uint32_t fn_SpuDelaySet           = 0x02284;
    constexpr uint32_t fn_PioWrite              = 0x0280C;
    constexpr uint32_t fn_SetEffectParams       = 0x0013C;
    constexpr uint32_t fn_sceSdClearEffectWorkArea = 0x00660;
    constexpr uint32_t fn_CopyBytes             = 0x00B90;
    constexpr uint32_t fn_sceSdCleanEffectWorkArea = 0x0097C;
    constexpr uint32_t fn_SifSendAndWait        = 0x03340;
    constexpr uint32_t fn_sceSdSetParam         = 0x039A0;
    constexpr uint32_t fn_sceSdGetParam         = 0x039FC;
    constexpr uint32_t fn_sceSdSetSwitch        = 0x03A5C;
    constexpr uint32_t fn_sceSdGetSwitch        = 0x03A94;
    constexpr uint32_t fn_sceSdSetAddr          = 0x03ACC;
    constexpr uint32_t fn_sceSdGetAddr          = 0x03B30;
    constexpr uint32_t fn_sceSdSetCoreAttr      = 0x03FEC;
    constexpr uint32_t fn_sceSdGetCoreAttr      = 0x040A0;
    constexpr uint32_t fn_SetSpdifMode          = 0x03E20;
    constexpr uint32_t fn_SetAttrBit            = 0x03F50;
    constexpr uint32_t fn_InitHardwareFull      = 0x015E8;
    constexpr uint32_t fn_ResetSpu2             = 0x0206C;
    constexpr uint32_t fn_InitDriverState       = 0x04644;
    constexpr uint32_t fn_InitSpu2Registers     = 0x04344;
    constexpr uint32_t fn_InitCoreRegisters     = 0x01638;
    constexpr uint32_t fn_TransIntrHandler      = 0x029EC;
    constexpr uint32_t fn_Spu2IntrHandler       = 0x04220;

    // Globals
    constexpr uint32_t g_exports        = 0x00000; // the "libsd" export table
    constexpr uint32_t g_spu2           = 0x54A0;  // pointer to the SPU2 registers (0xBF900000)
    constexpr uint32_t g_zeroBlock      = 0x5090;  // 0x400 zero bytes (transferred to clear sound RAM)
    constexpr uint32_t g_effectBlocks   = 0x4DB8;  // per effect mode (0-9): work area size in 8-byte blocks

    constexpr uint32_t g_pioDone        = 0x54A4;  // [2] per channel: 1 when the last voice transfer was a PIO one
                                                   //   (mode 8: written through the data port, already done)
    constexpr uint32_t g_transDone      = 0x5618;  // [2] per channel: set by the DMA interrupt when a transfer ends
    constexpr uint32_t g_transEvent     = 0x5620;  // [2] per channel: event flag id (bit 0: transfer ended)
    constexpr uint32_t g_blockCallback  = 0x5640;  // [2] 8 bytes per channel: {function, argument} that gives a block
                                                   //   transfer its next buffer (mode 0x80); cleared by every start
    constexpr uint32_t g_dmaIdle        = 0x54AC;  // [2] per DMA channel: 1 when no voice transfer is running
    constexpr uint32_t g_irqCallback    = 0x562C;  // sceSdSetIRQCallback's function (old style SPU2 IRQ callback)
    constexpr uint32_t g_spu2IntrHandler = 0x5630; // sceSdSetSpu2IntrHandler's function
    constexpr uint32_t g_spu2IntrArg    = 0x5634;  //   and its argument
    constexpr uint32_t g_transIntrHandler = 0x5638; // [2] sceSdSetTransIntrHandler's function per DMA channel
    constexpr uint32_t g_chainNext      = 0x5650;  // [2] per channel: function run when a chained transfer ends
                                                   //   (ClearChainNext while a work area is being cleaned)
    constexpr uint32_t g_transIntrData  = 0x5658;  // [2] 8 bytes per channel: +0 what is running (channel | 0x500
                                                   //   voice write, | 0x900 voice read, ...), +4 the handler's argument
    constexpr uint32_t g_chainCount     = 0x5680;  // [2] per channel: blocks in its g_chain list
    constexpr uint32_t g_chainIndex     = 0x5688;  // [2] per channel: the block being transferred
    constexpr uint32_t g_chain          = 0x5690;  // [2][97] {sound RAM address, bytes}: 0x308 bytes per channel
    constexpr uint32_t g_effect         = 0x55F4;  // [2] 0x14 bytes per core: the effect settings last set
    namespace effect
    {
        constexpr uint32_t mode = 0x0, delay = 0x8, feedback = 0xC;
    }
    constexpr uint32_t g_transCallback  = 0x5CD0;  // [2] sceSdSetTransCallback's function per DMA channel
    constexpr uint32_t g_blockHalf      = 0x5CA0;  // [2] per channel: which half of the block buffer is playing (0/1)
    constexpr uint32_t g_blockBuffer    = 0x5CA8;  // [2] per channel: the block transfer's buffer
    constexpr uint32_t g_blockHalfSize  = 0x5CB0;  // [2] per channel: the size of one half of it
    constexpr uint32_t g_paramRegs      = 0x4CA0;  // (.rodata) per entry >> 8: the SPU2 register the Set/Get calls use
    constexpr uint32_t g_noteTable      = 0x54C0;  // u16[12]: pitch of each semitone of an octave (0x8000 = 1.0)
    constexpr uint32_t g_fineTable      = 0x54D8;  // u16[128]: pitch of each 1/128 of a semitone
    constexpr uint32_t g_spdifMode      = 0x55E0;  // the last SetSpdifMode mode
    constexpr uint32_t g_attrBits       = 0x55E2;  // u16[]: per core attribute (entry >> 1 & 7) its ATTR bit; entry 0
                                                   //   reads the high half of g_spdifMode (the index runs from 0)
    constexpr uint32_t g_initSound      = 0x5668;  // u16[8]: written to sound RAM 0x5000 by InitSpu2Registers
    constexpr uint32_t g_initDone       = 0x5628;  // 1 once sceSdInit has run
    constexpr uint32_t g_batchWord      = 0x5CC0;  // the word a batch command 6 sends to the EE
    constexpr uint32_t g_effectStart    = 0x5CD8;  // [2] per core: start address of its reverb work area
    constexpr uint32_t g_effectPresets  = 0x4DE0;  // [10] 0x44-byte SetEffectParams blocks, one per effect mode

    // Registers this code reaches at fixed addresses (not through g_spu2); + 0x400 per core unless noted
    constexpr uint32_t SPU2_ATTR    = 0xBF90019A; // core attributes (bit 7: effects on, bits 4-5: DMA mode)
    constexpr uint32_t SPU2_TSA     = 0xBF9001A8; // transfer start address (high, low halfwords)
    constexpr uint32_t SPU2_ADMAS   = 0xBF9001B0; // auto-DMA status
    constexpr uint32_t SPU2_DATA    = 0xBF9001AC; // the data port (PIO transfers)
    constexpr uint32_t SPU2_STAT    = 0xBF900344; // core status (bit 7: DMA ready)
    // IOP DMA channel 4 (core 0) registers; channel 7 (core 1) is + 0x440
    constexpr uint32_t DMA_MADR = 0xBF8010C0, DMA_BCR_SIZE = 0xBF8010C4, DMA_BCR_COUNT = 0xBF8010C6, DMA_CHCR = 0xBF8010C8;
    constexpr uint32_t SPU2_ESA     = 0xBF9002E0; // effect work area start (high, low halfwords)
    constexpr uint32_t SPU2_EVOL_L  = 0xBF900764; // effect depth left / right: + 0x28 per core
    constexpr uint32_t SPU2_EVOL_R  = 0xBF900766;

    // Copy a 0x44-byte effect preset word by word (the inlined copy of sceSdSetEffectMode/ModeParams)
    inline void CopyPreset(Ctx &c, uint32_t dest, uint32_t mode)
    {
        const uint32_t src = mod(c, g_effectPresets) + mode * 0x44;
        for (uint32_t i = 0; i < 0x44; i += 4)
            st32(c, dest + i, ld32(c, src + i));
    }

    // the register a sceSdSet/Get call reaches: g_paramRegs[(entry >> 8) & 0xFF] + core * coreStride
    inline uint32_t ParamReg(Ctx &c, uint32_t entry) { return ld32(c, mod(c, g_paramRegs) + ((entry >> 6) & 0x3FC)); }

    // SPU2 register helpers: 16-bit registers at g_spu2 + offset
    inline uint32_t spu2(Ctx &c) { return ld32(c, mod(c, g_spu2)); }
}
