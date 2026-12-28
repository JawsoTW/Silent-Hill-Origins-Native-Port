// IOP module libsd, part 1 of 1 (61 functions), in offset order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   000A0_ExportNop
//   000B0_LibsdStart
//   00110_SetEffectRegisterPair
//   0013C_SetEffectParams
//   00660_sceSdClearEffectWorkArea
//   00888_ClearChainNext
//   0097C_sceSdCleanEffectWorkArea
//   00B90_CopyBytes
//   00BBC_sceSdGetEffectAttr
//   00C2C_sceSdSetEffectAttr
//   01100_EffectAreaEnd
//   01128_sceSdSetEffectMode
//   01380_sceSdSetEffectModeParams
//   01550_InitHardware
//   015E8_InitHardwareFull
//   01638_InitCoreRegisters
//   01890_sceSdVoiceTrans
//   01B10_sceSdVoiceTransStatus
//   01C08_sceSdStopTrans
//   01C70_sceSdBlockTrans
//   02024_sceSdBlockTransStatus
//   02050_StackDelay
//   0206C_ResetSpu2
//   0225C_SpuDelayClear
//   02284_SpuDelaySet
//   022B4_BusyWait
//   02310_Wait
//   02358_DmaControl
//   0280C_PioWrite
//   029A8_AutoDmaOff
//   029EC_TransIntrHandler
//   02EB8_BlockTransStatus
//   02F4C_BlockTransWrite
//   03174_BlockTransRead
//   03340_SifSendAndWait
//   033FC_sceSdProcBatch
//   035E8_sceSdProcBatchEx
//   039A0_sceSdSetParam
//   039FC_sceSdGetParam
//   03A5C_sceSdSetSwitch
//   03A94_sceSdGetSwitch
//   03ACC_sceSdSetAddr
//   03B30_sceSdGetAddr
//   03BD0_sceSdNote2Pitch
//   03CE4_sceSdPitch2Note
//   03E20_SetSpdifMode
//   03F50_SetAttrBit
//   03FEC_sceSdSetCoreAttr
//   040A0_sceSdGetCoreAttr
//   04130_sceSdSetTransCallback
//   0416C_sceSdSetTransIntrHandler
//   041A8_sceSdGetTransIntrHandlerArgument
//   041C0_sceSdSetIRQCallback
//   041E0_sceSdSetSpu2IntrHandler
//   04208_sceSdGetSpu2IntrHandlerArgument
//   04220_Spu2IntrHandler
//   04344_InitSpu2Registers
//   04644_InitDriverState
//   048C8_InitState
//   048E4_sceSdInit
//   049C4_sceSdQuit

// ===== 000A0_ExportNop (was 000A0_ExportNop.cpp) =====
// libsd 0x00A0 ExportNop(): returns at once (v0 untouched). Exports 1 and 3 of "libsd" (reserved slots) point here.
#include "libsd.h"
namespace fn_libsd_000A0_ExportNop {
using namespace libsd;

IOP_DECOMP(libsd, 0x00A0, ExportNop)
{
}
} // namespace fn_libsd_000A0_ExportNop

// ===== 000B0_LibsdStart (was 000B0_LibsdStart.cpp) =====
// libsd 0x00B0 LibsdStart(): the module's entry point (export 0). Registers the "libsd" export table, then sets
// up the SPU2 bus timing (InitHardware) and the driver's state (InitState). Returns 0 (stay resident), or 1 when
// the registration failed.
#include "libsd.h"
namespace fn_libsd_000B0_LibsdStart {
using namespace libsd;

IOP_DECOMP(libsd, 0x00B0, LibsdStart)
{
    const uint32_t intrState = frame(c, 0x20) + 0x10;
    saveRa(c, 0x1C);
    call(c, mod(c, stub::CpuSuspendIntr), intrState);
    const uint32_t registered = call(c, mod(c, stub::RegisterLibraryEntries), mod(c, g_exports));
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
    if (registered != 0)
    {
        ret(c, 1);
        return;
    }
    call(c, mod(c, fn_InitHardware));
    call(c, mod(c, fn_InitState));
    ret(c, 0);
}
} // namespace fn_libsd_000B0_LibsdStart

// ===== 00110_SetEffectRegisterPair (was 00110_SetEffectRegisterPair.cpp) =====
// libsd 0x0110 SetEffectRegisterPair(core, reg, value): writes a sound RAM address register pair of the core
// (reg is a halfword index from the core's registers): value * 4 split into the high halfword, then the low.
// v0 is left holding the high halfword.
#include "libsd.h"
namespace fn_libsd_00110_SetEffectRegisterPair {
using namespace libsd;

IOP_DECOMP(libsd, 0x0110, SetEffectRegisterPair)
{
    const uint32_t core = arg(c, 0), reg = arg(c, 1), value = arg(c, 2) << 2;
    const uint32_t at = ((core << 9) + reg) * 2 + spu2(c);
    st16(c, at, value >> 16);
    st16(c, at + 2, value);
    c.v0 = value >> 16;
}
} // namespace fn_libsd_00110_SetEffectRegisterPair

// ===== 0013C_SetEffectParams (was 0013C_SetEffectParams.cpp) =====
// libsd 0x013C SetEffectParams(core, params): writes the core's reverb registers from params (Sony's
// sceSdEffectAttr-style block: +0 a mask, then 32 halfwords from +4). Bit i of the mask picks halfword i; a mask of
// 0 writes all 32. Halfwords 0-1 and 10-29 are sound RAM addresses (register pairs 0x172, 0x174, 0x176...0x19C via
// SetEffectRegisterPair); 2-9 and 30-31 are the core's plain registers at +0x774...0x786 (+0x28 per core).
#include "libsd.h"
namespace fn_libsd_0013C_SetEffectParams {
using namespace libsd;

IOP_DECOMP(libsd, 0x013C, SetEffectParams)
{
    const uint32_t core = arg(c, 0), params = arg(c, 1);
    frame(c, 0x28);
    const uint32_t mask = ld32(c, params);
    const bool all = mask == 0;
    for (uint32_t i = 0; i < 32; ++i)
    {
        if (!all && (mask & (1u << i)) == 0)
            continue;
        const uint32_t value = ld16(c, params + 4 + 2 * i);
        if (i < 2)
            call(c, mod(c, fn_SetEffectRegisterPair), core, 0x172 + 2 * i, value);
        else if (i < 10)
            st16(c, spu2(c) + core * 0x28 + 0x774 + 2 * (i - 2), value);
        else if (i < 30)
            call(c, mod(c, fn_SetEffectRegisterPair), core, 0x176 + 2 * (i - 10), value);
        else
            st16(c, spu2(c) + core * 0x28 + 0x784 + 2 * (i - 30), value);
    }
    // v0 as the original leaves it: the last register address it worked out, or core * 4 when bit 31 was skipped
    c.v0 = (all || (mask & 0x80000000u)) ? spu2(c) + core * 0x28 : core << 2;
}
} // namespace fn_libsd_0013C_SetEffectParams

// ===== 00660_sceSdClearEffectWorkArea (was 00660_sceSdClearEffectWorkArea.cpp) =====
// libsd 0x0660 sceSdClearEffectWorkArea(core, channel, mode): zeroes the core's reverb work area for effect mode
// (1-9; its size is g_effectBlocks[mode] 8-byte blocks, ending at EffectAreaEnd(core)) by voice transfers of
// g_zeroBlock on DMA channel, waiting for each (at most 0x400 bytes at a time). The channel's transfer handler and
// callback are held off meanwhile and put back after. Returns 0, or: -100 mode 10 or more, -210 the channel's DMA
// is busy, -201 a voice transfer is running, -202 called from an interrupt, or a failed transfer's error. Mode 0
// returns 0 at once.
// Quirk kept: when the size isn't a multiple of 0x40, a first 0x40-byte transfer goes to the unaligned start, and
// the rest starts 0x40-aligned from the end (the same bytes partly twice).
#include "libsd.h"
namespace fn_libsd_00660_sceSdClearEffectWorkArea {
using namespace libsd;

IOP_DECOMP(libsd, 0x0660, sceSdClearEffectWorkArea)
{
    const uint32_t core = arg(c, 0), channel = arg(c, 1), mode = arg(c, 2) & 0xFF;
    const uint32_t f = frame(c, 0x40);
    saveRa(c, 0x3C);
    if (mode >= 10)
    {
        ret(c, static_cast<uint32_t>(-100));
        return;
    }
    if (mode == 0)
    {
        ret(c, 0);
        return;
    }
    if (call(c, mod(c, fn_DmaControl), (channel << 4) | 4) != 0)
    {
        ret(c, static_cast<uint32_t>(-210));
        return;
    }
    if (ld32(c, mod(c, g_dmaIdle) + 4 * channel) != 1)
    {
        ret(c, static_cast<uint32_t>(-201));
        return;
    }
    if (call(c, mod(c, stub::QueryIntrContext)) != 0)
    {
        ret(c, static_cast<uint32_t>(-202));
        return;
    }

    uint32_t bytes = ld32(c, mod(c, g_effectBlocks) + 4 * mode) << 3;
    uint32_t address = (call(c, mod(c, fn_EffectAreaEnd), core) - (bytes - 1)) >> 1; // in halfwords
    uint32_t alignedStart = 0;
    if (bytes & 0x3F)
    {
        bytes = (bytes >> 6) << 6;
        alignedStart = (call(c, mod(c, fn_EffectAreaEnd), core) - (bytes - 1)) >> 1;
    }

    const uint32_t savedHandler = f + 0x1C, savedCallback = f + 0x18;
    st32(c, savedHandler, ld32(c, mod(c, g_transIntrHandler) + 4 * channel));
    st32(c, savedCallback, ld32(c, mod(c, g_transCallback) + 4 * channel));
    st32(c, mod(c, g_transIntrHandler) + 4 * channel, 0);
    st32(c, mod(c, g_transCallback) + 4 * channel, 0);

    const uint32_t ch = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(channel)));
    int32_t result = 0;
    bool failed = false;
    if (alignedStart != 0)
    {
        result = static_cast<int32_t>(call(c, mod(c, fn_sceSdVoiceTrans), ch, 0, mod(c, g_zeroBlock), address << 1, 0x40));
        if (result >= 0)
            result = static_cast<int32_t>(call(c, mod(c, fn_sceSdVoiceTransStatus), ch, 1));
        failed = result < 0;
        address = alignedStart;
    }
    if (!failed)
    {
        bool more = true;
        do
        {
            uint32_t size = 0x400;
            if (bytes < 0x401)
            {
                size = bytes;
                more = false;
            }
            result = static_cast<int32_t>(call(c, mod(c, fn_sceSdVoiceTrans), ch, 0, mod(c, g_zeroBlock), address << 1, size));
            if (result >= 0)
                result = static_cast<int32_t>(call(c, mod(c, fn_sceSdVoiceTransStatus), ch, 1));
            if (result < 0)
            {
                failed = true;
                break;
            }
            bytes -= 0x400;
            address += 0x200;
        } while (more);
        if (!failed)
            result = 0;
    }

    st32(c, mod(c, g_transIntrHandler) + 4 * channel, ld32(c, savedHandler));
    st32(c, mod(c, g_transCallback) + 4 * channel, ld32(c, savedCallback));
    call(c, mod(c, fn_StackDelay));
    ret(c, static_cast<uint32_t>(result));
}
} // namespace fn_libsd_00660_sceSdClearEffectWorkArea

// ===== 00888_ClearChainNext (was 00888_ClearChainNext.cpp) =====
// libsd 0x0888 ClearChainNext(channel): run when one block of a chained clear (sceSdCleanEffectWorkArea) has gone:
// moves to the next block of g_chain[channel] and starts its DMA (address, then g_zeroBlock and its size), and
// unhooks itself (g_chainNext) when that is the last block. Returns 0.
#include "libsd.h"
namespace fn_libsd_00888_ClearChainNext {
using namespace libsd;

IOP_DECOMP(libsd, 0x0888, ClearChainNext)
{
    const uint32_t channel = arg(c, 0);
    frame(c, 0x20);
    const uint32_t index = mod(c, g_chainIndex) + 4 * channel;
    st32(c, index, ld32(c, index) + 1);
    if (!(static_cast<int32_t>(ld32(c, index)) < static_cast<int32_t>(ld32(c, mod(c, g_chainCount) + 4 * channel) - 1)))
        st32(c, mod(c, g_chainNext) + 4 * channel, 0);
    const uint32_t list = mod(c, g_chain) + channel * 0x308;
    call(c, mod(c, fn_DmaControl), (channel << 4) | 2, ld32(c, list + ld32(c, index) * 8));
    call(c, mod(c, fn_DmaControl), (channel << 4) | 6, mod(c, g_zeroBlock), ld32(c, list + ld32(c, index) * 8 + 4));
    ret(c, 0);
}
} // namespace fn_libsd_00888_ClearChainNext

// ===== 0097C_sceSdCleanEffectWorkArea (was 0097C_sceSdCleanEffectWorkArea.cpp) =====
// libsd 0x097C sceSdCleanEffectWorkArea(core, channel, mode): like sceSdClearEffectWorkArea but without waiting:
// the work area is cut into 0x400-byte blocks listed in g_chain[channel]; the first transfer is started here and
// ClearChainNext (hooked as g_chainNext) starts each next one from the DMA interrupt. Returns 0 once started, or:
// -100 mode 10 or more, -210 the channel's DMA is busy, -201 a voice transfer is running, or a failed transfer's
// error. Mode 0 returns 0 at once.
// Quirks kept: a size that isn't a multiple of 0x40 gets a first 0x40-byte transfer (mode 8, not waited for) to
// the unaligned start; the first chained transfer starts at the aligned start but g_chain's blocks start 0x400
// past it, and the first transfer is 0x400 bytes whatever the size.
#include "libsd.h"
namespace fn_libsd_0097C_sceSdCleanEffectWorkArea {
using namespace libsd;

IOP_DECOMP(libsd, 0x097C, sceSdCleanEffectWorkArea)
{
    const uint32_t core = arg(c, 0), channel = arg(c, 1), mode = arg(c, 2) & 0xFF;
    frame(c, 0x30);
    if (mode >= 10)
    {
        ret(c, static_cast<uint32_t>(-100));
        return;
    }
    if (mode == 0)
    {
        ret(c, 0);
        return;
    }
    if (call(c, mod(c, fn_DmaControl), (channel << 4) | 4) != 0)
    {
        ret(c, static_cast<uint32_t>(-210));
        return;
    }
    if (ld32(c, mod(c, g_dmaIdle) + 4 * channel) != 1)
    {
        ret(c, static_cast<uint32_t>(-201));
        return;
    }

    uint32_t bytes = ld32(c, mod(c, g_effectBlocks) + 4 * mode) << 3;
    uint32_t start = call(c, mod(c, fn_EffectAreaEnd), core) - (bytes - 1);
    const uint32_t ch = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(channel)));
    int32_t result;
    if (bytes & 0x3F)
    {
        bytes = (bytes >> 6) << 6;
        result = static_cast<int32_t>(call(c, mod(c, fn_sceSdVoiceTrans), ch, 8, mod(c, g_zeroBlock), start, 0x40));
        if (result < 0)
        {
            call(c, mod(c, fn_StackDelay));
            ret(c, static_cast<uint32_t>(result));
            return;
        }
        start = call(c, mod(c, fn_EffectAreaEnd), core) - (bytes - 1);
    }

    // the chain: blocks of 0x400 from start + 0x400, the last one takes what is left
    const uint32_t count = mod(c, g_chainCount) + 4 * channel;
    uint32_t entry = mod(c, g_chain) + channel * 0x308;
    uint32_t address = start + 0x400;
    int32_t left = static_cast<int32_t>(bytes - 0x400);
    st32(c, count, 0);
    while (!(left < 0x401))
    {
        st32(c, entry, address);
        st32(c, entry + 4, 0x400);
        entry += 8;
        address += 0x400;
        left -= 0x400;
        st32(c, count, ld32(c, count) + 1);
    }
    st32(c, entry, address);
    st32(c, entry + 4, static_cast<uint32_t>(left));
    st32(c, count, ld32(c, count) + 1);
    st32(c, mod(c, g_chainNext) + 4 * channel, mod(c, fn_ClearChainNext));
    st32(c, mod(c, g_chainIndex) + 4 * channel, 0);
    result = static_cast<int32_t>(call(c, mod(c, fn_sceSdVoiceTrans), ch, 0, mod(c, g_zeroBlock), start, 0x400));
    if (result >= 0)
        result = 0;
    call(c, mod(c, fn_StackDelay));
    ret(c, static_cast<uint32_t>(result));
}
} // namespace fn_libsd_0097C_sceSdCleanEffectWorkArea

// ===== 00B90_CopyBytes (was 00B90_CopyBytes.cpp) =====
// libsd 0x0B90 CopyBytes(dest, src, count): copies count bytes, one at a time. v0 is left holding the last byte
// copied (untouched when count is 0).
#include "libsd.h"
namespace fn_libsd_00B90_CopyBytes {
using namespace libsd;

IOP_DECOMP(libsd, 0x0B90, CopyBytes)
{
    uint32_t dest = arg(c, 0), src = arg(c, 1), count = arg(c, 2);
    while (count-- != 0)
    {
        c.v0 = ld8(c, src++);
        st8(c, dest++, c.v0);
    }
}
} // namespace fn_libsd_00B90_CopyBytes

// ===== 00BBC_sceSdGetEffectAttr (was 00BBC_sceSdGetEffectAttr.cpp) =====
// libsd 0x0BBC sceSdGetEffectAttr(core, attr): fills a sceSdEffectAttr {core, mode, depth_L, depth_R, delay,
// feedback} from the settings kept in g_effect and the core's effect depth registers (read straight from
// 0xBF900764/0xBF900766 + 0x28 per core, not through g_spu2). v0 is left holding depth_R.
#include "libsd.h"
namespace fn_libsd_00BBC_sceSdGetEffectAttr {
using namespace libsd;

IOP_DECOMP(libsd, 0x0BBC, sceSdGetEffectAttr)
{
    const uint32_t core = arg(c, 0), attr = arg(c, 1);
    const uint32_t state = mod(c, g_effect) + core * 0x14;
    st32(c, attr + 0x0, core);
    st32(c, attr + 0x4, ld32(c, state + effect::mode));
    st32(c, attr + 0xC, ld32(c, state + effect::delay));
    st32(c, attr + 0x10, ld32(c, state + effect::feedback));
    st16(c, attr + 0x8, ld16(c, 0xBF900764u + core * 0x28));
    c.v0 = ld16(c, 0xBF900766u + core * 0x28);
    st16(c, attr + 0xA, c.v0);
}
} // namespace fn_libsd_00BBC_sceSdGetEffectAttr

// ===== 00C2C_sceSdSetEffectAttr (was 00C2C_sceSdSetEffectAttr.cpp) =====
// libsd 0x0C2C sceSdSetEffectAttr(core, attr): sets the core's reverb from a sceSdEffectAttr {core, mode, depth_L,
// depth_R, delay, feedback}. mode's low byte is the effect mode (0-9, else returns -100); bit 0x100 also clears
// the work area (the old mode's before, the new one's after) on DMA channel 0, or 1 with bit 0x200. The mode's
// preset (g_effectPresets) is the register block; modes 7 and 8 (echo, delay) take attr's delay (and feedback)
// into it. Effects are switched off in the core's ATTR register meanwhile if they were on, and back on after.
// Sets the work area start registers (ESA) from g_effectStart. Returns 0 or the clear's error.
// Quirk kept: the code keeps a flag that is always 1 (every "if" on it is taken).
#include "libsd.h"
namespace fn_libsd_00C2C_sceSdSetEffectAttr {
using namespace libsd;

IOP_DECOMP(libsd, 0x0C2C, sceSdSetEffectAttr)
{
    const uint32_t core = arg(c, 0), attr = arg(c, 1);
    const uint32_t f = frame(c, 0x98);
    saveRa(c, 0x94);
    const uint32_t params = f + 0x10, intrState = f + 0x5C, oldMode = f + 0x60, coreRegs = f + 0x64,
                   echo = f + 0x68, readBack = f + 0x58;
    st32(c, c.sp + 4, attr); // the original keeps attr in its caller's argument slot
    const uint32_t attrReg = 0xBF90019Au + (core << 10);
    st32(c, oldMode, 0);
    st32(c, echo, 0);
    st32(c, params, 0);

    uint32_t mode = ld32(c, attr + 0x4);
    bool clear = false;
    uint32_t channel = 0;
    if (mode & 0x100)
    {
        clear = true;
        st32(c, oldMode, ld32(c, mod(c, g_effect) + core * 0x14 + effect::mode));
        channel = (mode & 0x200) != 0;
    }
    mode &= 0xFF;
    if (mode >= 10)
    {
        ret(c, static_cast<uint32_t>(-100));
        return;
    }

    const uint32_t state = mod(c, g_effect) + core * 0x14;
    st32(c, state + effect::mode, mode);
    st32(c, coreRegs, core << 9);
    const uint32_t end = call(c, mod(c, fn_EffectAreaEnd), core);
    st32(c, mod(c, g_effectStart) + 4 * core, end - ((ld32(c, mod(c, g_effectBlocks) + 4 * mode) << 3) - 1));
    call(c, mod(c, fn_CopyBytes), params, mod(c, g_effectPresets) + ld32(c, state + effect::mode) * 0x44, 0x44);

    if (mode == 7)
    {
        st32(c, state + effect::feedback, 0x80);
        st32(c, state + effect::delay, 0x80);
    }
    else if (mode == 8)
    {
        st32(c, state + effect::feedback, 0);
        st32(c, state + effect::delay, 0x80);
    }
    else
    {
        st32(c, state + effect::feedback, 0);
        st32(c, state + effect::delay, 0);
    }

    if (mode == 7 || mode == 8)
    {
        // echo and delay: the delay moves the reverb's sound RAM offsets (halfwords of the block)
        st32(c, echo, 1);
        const uint32_t hw = params + 4;
        const uint32_t delay = ld32(c, attr + 0xC);
        st32(c, state + effect::delay, delay);
        const uint32_t d = delay + 1;
        st16(c, hw + 0x14, (d << 6) - ld16(c, hw + 0x0));
        st16(c, hw + 0x16, (d << 5) - ld16(c, hw + 0x2));
        st16(c, hw + 0x20, ld16(c, hw + 0x22) + (d << 5));
        st16(c, hw + 0x18, ld16(c, hw + 0x1A) + (d << 5));
        st16(c, hw + 0x36, ld16(c, hw + 0x3A) + (d << 5));
        st16(c, hw + 0x34, ld16(c, hw + 0x38) + (d << 5));
        const uint32_t feedback = ld32(c, attr + 0x10);
        st32(c, state + effect::feedback, feedback);
        st16(c, hw + 0xE, feedback * 258);
    }

    // switch effects off while the registers change, if they are on
    const bool wasOn = ((ld16(c, attrReg) >> 7) & 1) != 0;
    if (wasOn)
    {
        call(c, mod(c, stub::CpuSuspendIntr), intrState);
        st16(c, attrReg, ld16(c, attrReg) & 0xFF7F);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
    }
    int32_t result = 0;
    bool failed = false;
    if (wasOn && clear)
    {
        result = static_cast<int32_t>(call(c, mod(c, fn_sceSdClearEffectWorkArea), core, channel, ld32(c, oldMode)));
        failed = result < 0;
    }
    if (!failed)
    {
        st16(c, 0xBF900764u + core * 0x28, ld16(c, attr + 0x8));
        st16(c, 0xBF900766u + core * 0x28, ld16(c, attr + 0xA));
        call(c, mod(c, fn_SetEffectParams), core, params);
        const uint32_t esa = 0xBF9002E0u + (ld32(c, coreRegs) << 1);
        st16(c, esa, ld32(c, mod(c, g_effectStart) + 4 * core) >> 17);
        st16(c, esa + 2, ld32(c, mod(c, g_effectStart) + 4 * core) >> 1);
        st32(c, readBack, ld16(c, esa + 2));
        result = 0;
        if (clear)
            result = static_cast<int32_t>(call(c, mod(c, fn_sceSdClearEffectWorkArea), core, channel, mode));
    }
    if (wasOn)
    {
        call(c, mod(c, stub::CpuSuspendIntr), intrState);
        st16(c, attrReg, ld16(c, attrReg) | 0x80);
        st32(c, readBack, ld16(c, attrReg));
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
    }
    call(c, mod(c, fn_StackDelay));
    ret(c, static_cast<uint32_t>(result));
}
} // namespace fn_libsd_00C2C_sceSdSetEffectAttr

// ===== 01100_EffectAreaEnd (was 01100_EffectAreaEnd.cpp) =====
// libsd 0x1100 EffectAreaEnd(core): the last byte address of the core's reverb work area: its end-address register
// (0xBF90033C + 0x400 per core, read directly) << 17 | 0x1FFFF.
#include "libsd.h"
namespace fn_libsd_01100_EffectAreaEnd {
using namespace libsd;

IOP_DECOMP(libsd, 0x1100, EffectAreaEnd)
{
    const uint32_t core = arg(c, 0);
    ret(c, static_cast<uint32_t>(ld16(c, 0xBF90033Cu + (core << 10))) << 17 | 0x1FFFF);
}
} // namespace fn_libsd_01100_EffectAreaEnd

// ===== 01128_sceSdSetEffectMode (was 01128_sceSdSetEffectMode.cpp) =====
// libsd 0x1128 sceSdSetEffectMode(core, param): sets the core's reverb to a mode's preset with delay, feedback and
// depth 0. param->mode's low byte is the mode (0-9, else returns -100); bit 0x100 also starts clearing the work area
// (sceSdCleanEffectWorkArea, not waited for) on DMA channel 0, or 1 with bit 0x200. Effects are switched off in
// ATTR meanwhile if they were on. Returns 0 or the clean's result.
#include "libsd.h"
namespace fn_libsd_01128_sceSdSetEffectMode {
using namespace libsd;

IOP_DECOMP(libsd, 0x1128, sceSdSetEffectMode)
{
    const uint32_t core = arg(c, 0), param = arg(c, 1);
    const uint32_t f = frame(c, 0x80);
    saveRa(c, 0x7C);
    const uint32_t params = f + 0x10, intrState = f + 0x5C, readBack = f + 0x58;
    const uint32_t attrReg = SPU2_ATTR + (core << 10);
    st32(c, params, 0);
    uint32_t mode = ld32(c, param + 0x4);
    const bool clean = (mode & 0x100) != 0;
    const uint32_t channel = clean ? (mode & 0x200) != 0 : 0;
    mode &= 0xFF;
    if (mode >= 10)
    {
        ret(c, static_cast<uint32_t>(-100));
        return;
    }
    const uint32_t state = mod(c, g_effect) + core * 0x14;
    st32(c, state + effect::mode, mode);
    st32(c, state + effect::delay, 0);
    st32(c, state + effect::feedback, 0);
    const uint32_t end = call(c, mod(c, fn_EffectAreaEnd), core);
    st32(c, mod(c, g_effectStart) + 4 * core, end - ((ld32(c, mod(c, g_effectBlocks) + 4 * mode) << 3) - 1));
    CopyPreset(c, params, mode);

    const bool wasOn = ((ld16(c, attrReg) >> 7) & 1) != 0;
    if (wasOn)
    {
        call(c, mod(c, stub::CpuSuspendIntr), intrState);
        st16(c, attrReg, ld16(c, attrReg) & 0xFF7F);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
    }
    st16(c, SPU2_EVOL_L + core * 0x28, 0);
    st16(c, SPU2_EVOL_R + core * 0x28, 0);
    call(c, mod(c, fn_SetEffectParams), core, params);
    st16(c, SPU2_ESA + (core << 10), ld32(c, mod(c, g_effectStart) + 4 * core) >> 17);
    st16(c, SPU2_ESA + 2 + (core << 10), ld32(c, mod(c, g_effectStart) + 4 * core) >> 1);
    if (wasOn)
    {
        call(c, mod(c, stub::CpuSuspendIntr), intrState);
        st16(c, attrReg, ld16(c, attrReg) | 0x80);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
        st32(c, readBack, ld16(c, attrReg));
    }
    ret(c, 0);
    if (clean)
        call(c, mod(c, fn_sceSdCleanEffectWorkArea), core, channel, mode);
}
} // namespace fn_libsd_01128_sceSdSetEffectMode

// ===== 01380_sceSdSetEffectModeParams (was 01380_sceSdSetEffectModeParams.cpp) =====
// libsd 0x1380 sceSdSetEffectModeParams(core, attr): changes the running reverb's depth, and for echo/delay (modes 7
// and 8) its delay and feedback, without switching it off. attr->mode's low byte must be the core's current mode
// (else returns -100). For 7/8 only the registers the delay and feedback move are rewritten (mask 0x0C011C80).
// Returns 0.
#include "libsd.h"
namespace fn_libsd_01380_sceSdSetEffectModeParams {
using namespace libsd;

IOP_DECOMP(libsd, 0x1380, sceSdSetEffectModeParams)
{
    const uint32_t core = arg(c, 0), attr = arg(c, 1);
    const uint32_t f = frame(c, 0x68);
    saveRa(c, 0x60);
    const uint32_t params = f + 0x10;
    const uint32_t wanted = ld8(c, attr + 0x4);
    const uint32_t state = mod(c, g_effect) + core * 0x14;
    if (wanted >= 10 || ld32(c, state + effect::mode) != wanted)
    {
        ret(c, static_cast<uint32_t>(-100));
        return;
    }
    const uint32_t mode = ld32(c, state + effect::mode);
    if (static_cast<int32_t>(mode) < 9 && !(static_cast<int32_t>(mode) < 7))
    {
        CopyPreset(c, params, mode);
        st32(c, params, 0x0C011C80u);
        const uint32_t hw = params + 4;
        const uint32_t first = ld16(c, hw + 0x0);
        st32(c, state + effect::delay, ld32(c, attr + 0xC));
        const uint32_t d = ld32(c, state + effect::delay) + 1;
        st32(c, state + effect::feedback, ld32(c, attr + 0x10));
        st16(c, hw + 0x14, (d << 6) - first);
        st16(c, hw + 0x16, (d << 5) - ld16(c, hw + 0x2));
        st16(c, hw + 0x18, ld16(c, hw + 0x1A) + (d << 5));
        st16(c, hw + 0x20, ld16(c, hw + 0x22) + (d << 5));
        st16(c, hw + 0x34, ld16(c, hw + 0x38) + (d << 5));
        st16(c, hw + 0x36, ld16(c, hw + 0x3A) + (d << 5));
        st16(c, hw + 0xE, ld32(c, state + effect::feedback) * 258);
        call(c, mod(c, fn_SetEffectParams), core, params);
    }
    st16(c, SPU2_EVOL_L + core * 0x28, ld16(c, attr + 0x8));
    st16(c, SPU2_EVOL_R + core * 0x28, ld16(c, attr + 0xA));
    call(c, mod(c, fn_StackDelay));
    ret(c, 0);
}
} // namespace fn_libsd_01380_sceSdSetEffectModeParams

// ===== 01550_InitHardware (was 01550_InitHardware.cpp) =====
// libsd 0x1550 InitHardware(): points the SSBUS at the SPU2 (0xBF801404 = 0xBF900000, 0xBF80140C = 0xBF900800),
// enables DMA channels 4 and 7 (DPCR bit 19, DPCR2 bit 3, with interrupts held off) and sets both SSBUS delay
// registers (0xBF801014/0xBF801414) to 0x200B31E1. v0 is left as 0xBF801414.
#include "libsd.h"
namespace fn_libsd_01550_InitHardware {
using namespace libsd;

IOP_DECOMP(libsd, 0x1550, InitHardware)
{
    const uint32_t intrState = frame(c, 0x20) + 0x10;
    saveRa(c, 0x18);
    st32(c, 0xBF801404u, 0xBF900000u);
    st32(c, 0xBF80140Cu, 0xBF900800u);
    call(c, mod(c, stub::CpuSuspendIntr), intrState);
    st32(c, 0xBF8010F0u, ld32(c, 0xBF8010F0u) | 0x80000u);
    const uint32_t dpcr2 = ld32(c, 0xBF801570u) | 0x8u;
    const uint32_t state = ld32(c, intrState);
    st32(c, 0xBF801570u, dpcr2);
    call(c, mod(c, stub::CpuResumeIntr), state);
    st32(c, 0xBF801014u, 0x200B31E1u);
    st32(c, 0xBF801414u, 0x200B31E1u);
    c.v0 = 0xBF801414u;
}
} // namespace fn_libsd_01550_InitHardware

// ===== 015E8_InitHardwareFull (was 015E8_InitHardwareFull.cpp) =====
// libsd 0x15E8 InitHardwareFull(): InitHardware, then the SPU2 registers at 0xBF9007C6/C8/CA = 0x900, 0x200, 8.
// v0 is left as 8.
#include "libsd.h"
namespace fn_libsd_015E8_InitHardwareFull {
using namespace libsd;

IOP_DECOMP(libsd, 0x15E8, InitHardwareFull)
{
    frame(c, 0x18);
    call(c, mod(c, fn_InitHardware));
    st16(c, 0xBF9007C6u, 0x900);
    st16(c, 0xBF9007C8u, 0x200);
    st16(c, 0xBF9007CAu, 8);
    c.v0 = 8;
}
} // namespace fn_libsd_015E8_InitHardwareFull

// ===== 01638_InitCoreRegisters (was 01638_InitCoreRegisters.cpp) =====
// libsd 0x1638 InitCoreRegisters(hot): puts both cores' registers to their start values: ATTR (0xC000/0xC001, or
// with effects on 0xC080/0xC081 when hot is non-zero), every voice's sound switches on (0x188-0x196: 0xFFFF/0xFF),
// the mixer settings (0x198 = 0xFF0, 0x598 = 0xFFC). A cold start (hot 0) also clears the master and effect volumes
// and sets the effect area end registers (0x33C = 0xE, 0x73C = 0xF). Always clears the external/CD input volumes
// and sets 0x790/0x792 (core 0 input volume, master volume of core 1 - Sony names) to 0x7FFF. v0 is left as 0x7FFF.
#include "libsd.h"
namespace fn_libsd_01638_InitCoreRegisters {
using namespace libsd;

IOP_DECOMP(libsd, 0x1638, InitCoreRegisters)
{
    const uint32_t hot = arg(c, 0);
    const uint32_t r = 0xBF900000u;
    frame(c, 0x18);
    st16(c, r + 0x7C0, 0xC032);
    st16(c, r + 0x19A, hot == 0 ? 0xC000 : 0xC080);
    st16(c, r + 0x59A, hot == 0 ? 0xC001 : 0xC081);
    static const uint32_t switches[] = {0x188, 0x18A, 0x190, 0x192, 0x18C, 0x18E, 0x194, 0x196,
                                        0x588, 0x58A, 0x590, 0x592, 0x58C, 0x58E, 0x594, 0x596};
    for (int i = 0; i < 16; ++i)
        st16(c, r + switches[i], (i & 1) ? 0xFF : 0xFFFF);
    st16(c, r + 0x198, 0xFF0);
    st16(c, r + 0x598, 0xFFC);
    if (hot == 0)
    {
        static const uint32_t volumes[] = {0x760, 0x762, 0x788, 0x78A, 0x764, 0x766, 0x78C, 0x78E};
        for (uint32_t v : volumes)
            st16(c, r + v, 0);
        st16(c, r + 0x33C, 0xE);
        st16(c, r + 0x73C, 0xF);
    }
    st16(c, r + 0x768, 0);
    st16(c, r + 0x76A, 0);
    st16(c, r + 0x790, 0x7FFF);
    st16(c, r + 0x792, 0x7FFF);
    st16(c, r + 0x76C, 0);
    st16(c, r + 0x76E, 0);
    st16(c, r + 0x794, 0);
    st16(c, r + 0x796, 0);
    c.v0 = 0x7FFF;
}
} // namespace fn_libsd_01638_InitCoreRegisters

// ===== 01890_sceSdVoiceTrans (was 01890_sceSdVoiceTrans.cpp) =====
// libsd 0x1890 sceSdVoiceTrans(channel, mode, iopAddr, spuAddr, size): starts a DMA transfer between IOP memory and
// sound RAM on DMA channel (its low bit). mode & 3: 0 write to sound RAM, 1 read from it; mode & 8 (write only):
// written by the CPU through the data port (PioWrite), done on return. The size is rounded up to 0x40 bytes. Returns the DMA start's result (or, for
// a PIO write, the rounded size), or: -100 size 0 or a bad mode, -210 the channel's DMA is busy, -201 a transfer is
// already running.
#include "libsd.h"
namespace fn_libsd_01890_sceSdVoiceTrans {
using namespace libsd;

IOP_DECOMP(libsd, 0x1890, sceSdVoiceTrans)
{
    const uint32_t ch = arg(c, 0) & 1, mode = arg(c, 1), iopAddr = arg(c, 2), spuAddr = arg(c, 3);
    const uint32_t size = arg(c, 4);
    frame(c, 0x38);
    if (size == 0)
    {
        ret(c, static_cast<uint32_t>(-100));
        return;
    }
    if (call(c, mod(c, fn_DmaControl), (ch << 4) | 4) != 0)
    {
        ret(c, static_cast<uint32_t>(-210));
        return;
    }
    if (ld32(c, mod(c, g_dmaIdle) + 4 * ch) != 1)
    {
        ret(c, static_cast<uint32_t>(-201));
        return;
    }
    const uint32_t direction = mode & 3;
    if (direction != 0 && direction != 1)
    {
        ret(c, static_cast<uint32_t>(-100));
        return;
    }
    const uint32_t rounded = ((size >> 6) << 6) + ((size & 0x3F) ? 0x40 : 0);
    st32(c, mod(c, g_transIntrData) + 8 * ch, ch | (direction == 0 ? 0x500 : 0x900));
    st32(c, mod(c, g_blockCallback) + 8 * ch, 0);
    st32(c, mod(c, g_blockCallback) + 8 * ch + 4, 0);
    if (direction == 1)
        st32(c, mod(c, g_pioDone) + 4 * ch, 0);
    call(c, mod(c, fn_DmaControl), (ch << 4) | 2, spuAddr);
    if (call(c, mod(c, stub::QueryIntrContext)) != 0)
        call(c, mod(c, stub::iClearEventFlag), ld32(c, mod(c, g_transEvent) + 4 * ch), 0xFFFFFFFEu);
    else
        call(c, mod(c, stub::ClearEventFlag), ld32(c, mod(c, g_transEvent) + 4 * ch), 0xFFFFFFFEu);
    st32(c, mod(c, g_dmaIdle) + 4 * ch, 0);
    if (direction == 1)
    {
        call(c, mod(c, fn_DmaControl), (ch << 4) | 5, iopAddr, rounded);
        return;
    }
    if ((mode & 8) == 0)
    {
        st32(c, mod(c, g_pioDone) + 4 * ch, 0);
        call(c, mod(c, fn_DmaControl), (ch << 4) | 6, iopAddr, rounded);
        return;
    }
    st32(c, mod(c, g_pioDone) + 4 * ch, 1);
    call(c, mod(c, fn_PioWrite), iopAddr, rounded, ch);
    ret(c, rounded);
}
} // namespace fn_libsd_01890_sceSdVoiceTrans

// ===== 01B10_sceSdVoiceTransStatus (was 01B10_sceSdVoiceTransStatus.cpp) =====
// libsd 0x1B10 sceSdVoiceTransStatus(channel, flag): whether the channel's voice transfer has ended. flag 0 (signed
// 16 bits): look (an ended transfer marks the channel idle); 1: wait for it (WaitEventFlag; -202 from an interrupt).
// Returns 1 at once for an idle channel or one whose last transfer was a PIO write, else the channel's idle flag (1 done, 0 still running).
// The channel is a signed 16-bit index here (not masked to 0/1 as sceSdVoiceTrans does).
#include "libsd.h"
namespace fn_libsd_01B10_sceSdVoiceTransStatus {
using namespace libsd;

IOP_DECOMP(libsd, 0x1B10, sceSdVoiceTransStatus)
{
    const uint32_t i = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(arg(c, 0)))) * 4;
    const int32_t flag = static_cast<int16_t>(arg(c, 1));
    const uint32_t result = frame(c, 0x28) + 0x10;
    saveRa(c, 0x24);
    if (ld32(c, mod(c, g_pioDone) + i) == 1 || ld32(c, mod(c, g_dmaIdle) + i) == 1)
    {
        ret(c, 1);
        return;
    }
    bool ended = false;
    if (flag == 0)
        ended = ld32(c, mod(c, g_transDone) + i) != 0;
    else if (flag == 1)
    {
        if (call(c, mod(c, stub::QueryIntrContext)) != 0)
        {
            ret(c, static_cast<uint32_t>(-202));
            return;
        }
        call(c, mod(c, stub::WaitEventFlag), ld32(c, mod(c, g_transEvent) + i), 1, 0, result);
        ended = true;
    }
    if (ended)
    {
        st32(c, mod(c, g_transDone) + i, 0);
        st32(c, mod(c, g_dmaIdle) + i, 1);
    }
    ret(c, ld32(c, mod(c, g_dmaIdle) + i));
}
} // namespace fn_libsd_01B10_sceSdVoiceTransStatus

// ===== 01C08_sceSdStopTrans (was 01C08_sceSdStopTrans.cpp) =====
// libsd 0x1C08 sceSdStopTrans(channel): stops the voice/block transfer on the DMA channel (its low bit): marks it
// stopped in g_transIntrData, clears its counts and runs DmaControl's stop. Returns what that returns.
#include "libsd.h"
namespace fn_libsd_01C08_sceSdStopTrans {
using namespace libsd;

IOP_DECOMP(libsd, 0x1C08, sceSdStopTrans)
{
    const uint32_t ch = arg(c, 0) & 1;
    const uint32_t local = frame(c, 0x20) + 0x10;
    st32(c, local, ch);
    st32(c, mod(c, g_transIntrData) + 8 * ch, ch);
    st32(c, mod(c, g_blockCallback) + 8 * ch, 0);
    st32(c, mod(c, g_blockCallback) + 8 * ch + 4, 0);
    st32(c, local, ld32(c, mod(c, g_blockCallback) + 8 * ch + 4));
    call(c, mod(c, fn_DmaControl), (ch << 4) | 0xA);
}
} // namespace fn_libsd_01C08_sceSdStopTrans

// ===== 01C70_sceSdBlockTrans (was 01C70_sceSdBlockTrans.cpp) =====
// libsd 0x1C70 sceSdBlockTrans(channel, mode, iopAddr, size, ...): starts (or stops) a block transfer: the
// continuous stream DMA used for PCM output/input on DMA channel (its low bit). mode & 3: 0 write (play from
// iopAddr), 3 write starting at the extra address argument, 1 read, 2 stop. Mode flags: 0x80 = two more arguments
// (a function, which must be non-zero, and its argument) that the DMA interrupt asks for each next buffer; 0x10 =
// the buffer is two halves played in turn (size is halved; when 0x80 isn't given). The transfer itself is BlockTransWrite / BlockTransRead. Returns their result (on an
// error the channel's state is reset), DmaControl's stop result, or: -100 size 0, a bad mode or a zero callback, -210 the channel's DMA is busy.
#include "libsd.h"
namespace fn_libsd_01C70_sceSdBlockTrans {
using namespace libsd;

IOP_DECOMP(libsd, 0x1C70, sceSdBlockTrans)
{
    st32(c, c.sp + 0xC, c.a[3]); // the original spills a3 to its argument slot (the varargs follow it)
    const uint32_t channel = arg(c, 0), mode = arg(c, 1), iopAddr = arg(c, 2);
    uint32_t size = arg(c, 3);
    const uint32_t f = frame(c, 0x48);
    saveRa(c, 0x40);
    const uint32_t local = f + 0x18;
    const uint32_t ch = channel & 1;
    const uint32_t data = mod(c, g_transIntrData) + 8 * ch, counts = mod(c, g_blockCallback) + 8 * ch;
    const uint32_t busy = call(c, mod(c, fn_DmaControl), (ch << 4) | 4);
    const uint32_t kind = mode & 3;

    auto reset = [&]() {
        st32(c, local, ch);
        st32(c, counts, 0);
        st32(c, counts + 4, 0);
        st32(c, data, ch);
        st32(c, local, ld32(c, counts + 4));
    };

    if (kind == 2)
    {
        reset();
        call(c, mod(c, fn_DmaControl), (ch << 4) | 0xA);
        return;
    }
    if (size == 0)
    {
        ret(c, static_cast<uint32_t>(-100));
        return;
    }
    if (busy != 0)
    {
        ret(c, static_cast<uint32_t>(-210));
        return;
    }
    int32_t result;
    if (kind == 0 || kind == 3)
    {
        st32(c, data, ch | 0x600);
        uint32_t start = 0, next = 4; // the extra arguments: [start address (mode 3)], [callback, its argument (0x80)]
        if (kind == 3)
            start = arg(c, next++);
        st32(c, counts, 0);
        st32(c, counts + 4, 0);
        if (mode & 0x80)
        {
            const uint32_t callback = arg(c, next), callbackArg = arg(c, next + 1);
            if (callback == 0)
            {
                st32(c, data, ch);
                ret(c, static_cast<uint32_t>(-100));
                return;
            }
            st32(c, counts, callback);
            st32(c, counts + 4, callbackArg);
            st32(c, data, ld32(c, data) | 0x8000);
            st32(c, local, ld32(c, counts + 4));
        }
        else if (mode & 0x10)
        {
            st32(c, data, ld32(c, data) | 0x1000);
            size >>= 1;
        }
        result = static_cast<int32_t>(call(c, mod(c, fn_BlockTransWrite), iopAddr, size,
                                           static_cast<int32_t>(static_cast<int16_t>(channel)), mode & 0xFFFF, start));
    }
    else // 1: read
    {
        st32(c, data, ch | 0xA00);
        st32(c, counts, 0);
        st32(c, counts + 4, 0);
        if (mode & 0x80)
        {
            const uint32_t callback = arg(c, 4), callbackArg = arg(c, 5);
            if (callback == 0)
            {
                st32(c, data, ch);
                ret(c, static_cast<uint32_t>(-100));
                return;
            }
            st32(c, counts, callback);
            st32(c, counts + 4, callbackArg);
            st32(c, data, ld32(c, data) | 0x8000);
            st32(c, local, ld32(c, counts + 4));
        }
        else if (mode & 0x10)
        {
            st32(c, data, ld32(c, data) | 0x1000);
            size >>= 1;
        }
        result = static_cast<int32_t>(call(c, mod(c, fn_BlockTransRead), iopAddr, size, ch, mode & 0xFFFF));
    }
    if (result < 0)
        reset();
    ret(c, static_cast<uint32_t>(result));
}
} // namespace fn_libsd_01C70_sceSdBlockTrans

// ===== 02024_sceSdBlockTransStatus (was 02024_sceSdBlockTransStatus.cpp) =====
// libsd 0x2024 sceSdBlockTransStatus(channel, flag): BlockTransStatus with the channel as a signed 16-bit number.
#include "libsd.h"
namespace fn_libsd_02024_sceSdBlockTransStatus {
using namespace libsd;

IOP_DECOMP(libsd, 0x2024, sceSdBlockTransStatus)
{
    frame(c, 0x18);
    call(c, mod(c, fn_BlockTransStatus), static_cast<int32_t>(static_cast<int16_t>(arg(c, 0))), arg(c, 1), arg(c, 2),
         arg(c, 3));
}
} // namespace fn_libsd_02024_sceSdBlockTransStatus

// ===== 02050_StackDelay (was 02050_StackDelay.cpp) =====
// libsd 0x2050 StackDelay(): a short delay: writes 0 to a stack word (a volatile local) four times. v0 untouched.
#include "libsd.h"
namespace fn_libsd_02050_StackDelay {
using namespace libsd;

IOP_DECOMP(libsd, 0x2050, StackDelay)
{
    const uint32_t local = frame(c, 0x8);
    for (int i = 0; i < 4; ++i)
        st32(c, local, 0);
}
} // namespace fn_libsd_02050_StackDelay

// ===== 0206C_ResetSpu2 (was 0206C_ResetSpu2.cpp) =====
// libsd 0x206C ResetSpu2(): resets the SPU2: control register 0x7C0 to 0, then 0x8000; volumes, ATTR and auto-DMA
// off on both cores, then ATTR 0x8000 (on) and waits (at most 0xF00 short waits) for both cores' status registers
// (0x344/0x744) to clear their low 11 bits. Then every voice's key-off switches set (0x1A4/0x1A6, 0x5A4/0x5A6) and
// the key-on/pitch-modulation switches (0x180-0x186, 0x580-0x586) cleared. Returns 0.
#include "libsd.h"
#include <initializer_list>
namespace fn_libsd_0206C_ResetSpu2 {
using namespace libsd;

IOP_DECOMP(libsd, 0x206C, ResetSpu2)
{
    const uint32_t r = 0xBF900000u;
    frame(c, 0x30);
    st16(c, r + 0x7C0, 0);
    call(c, mod(c, fn_Wait), 2);
    st16(c, r + 0x7C0, 0x8000);
    call(c, mod(c, fn_Wait), 1);
    for (uint32_t reg : {0x760u, 0x762u, 0x788u, 0x78Au, 0x1B0u, 0x5B0u, 0x19Au, 0x59Au})
        st16(c, r + reg, 0);
    call(c, mod(c, fn_Wait), 1);
    st16(c, r + 0x19A, 0x8000);
    st16(c, r + 0x59A, 0x8000);
    for (uint32_t reg : {0x760u, 0x762u, 0x788u, 0x78Au})
        st16(c, r + reg, 0);
    for (uint32_t tries = 0;;)
    {
        if ((ld16(c, r + 0x344) & 0x7FF) == 0 && (ld16(c, r + 0x744) & 0x7FF) == 0)
            break;
        if (!(++tries < 0xF01))
            break;
        call(c, mod(c, fn_Wait), 1);
    }
    st16(c, r + 0x1A4, 0xFFFF);
    st16(c, r + 0x1A6, 0xFF);
    st16(c, r + 0x5A4, 0xFFFF);
    st16(c, r + 0x5A6, 0xFF);
    for (uint32_t reg : {0x180u, 0x182u, 0x580u, 0x582u, 0x184u, 0x186u, 0x584u, 0x586u})
        st16(c, r + reg, 0);
    ret(c, 0);
}
} // namespace fn_libsd_0206C_ResetSpu2

// ===== 0225C_SpuDelayClear (was 0225C_SpuDelayClear.cpp) =====
// libsd 0x225C SpuDelayClear(core): clears bits 24-27 of the core's SSBUS delay register (0xBF801014, core 1 at
// 0xBF801414). v0 is left holding the value written.
#include "libsd.h"
namespace fn_libsd_0225C_SpuDelayClear {
using namespace libsd;

IOP_DECOMP(libsd, 0x225C, SpuDelayClear)
{
    const uint32_t reg = 0xBF801014u + (arg(c, 0) << 10);
    c.v0 = ld32(c, reg) & 0xF0FFFFFFu;
    st32(c, reg, c.v0);
}
} // namespace fn_libsd_0225C_SpuDelayClear

// ===== 02284_SpuDelaySet (was 02284_SpuDelaySet.cpp) =====
// libsd 0x2284 SpuDelaySet(core): sets bits 24-27 of the core's SSBUS delay register (0xBF801014, core 1 at
// 0xBF801414) to 2. v0 is left holding the value written.
#include "libsd.h"
namespace fn_libsd_02284_SpuDelaySet {
using namespace libsd;

IOP_DECOMP(libsd, 0x2284, SpuDelaySet)
{
    const uint32_t reg = 0xBF801014u + (arg(c, 0) << 10);
    c.v0 = (ld32(c, reg) & 0xF0FFFFFFu) | 0x02000000u;
    st32(c, reg, c.v0);
}
} // namespace fn_libsd_02284_SpuDelaySet

// ===== 022B4_BusyWait (was 022B4_BusyWait.cpp) =====
// libsd 0x22B4 BusyWait(): a fixed delay: 120 rounds of multiplying a volatile local by 13. v0 is left 0.
#include "libsd.h"
namespace fn_libsd_022B4_BusyWait {
using namespace libsd;

IOP_DECOMP(libsd, 0x22B4, BusyWait)
{
    const uint32_t local = frame(c, 0x8); // {int i; int x;}
    st32(c, local + 4, 0xD);
    st32(c, local, 0);
    while (static_cast<int32_t>(ld32(c, local)) < 0x78)
    {
        st32(c, local + 4, ld32(c, local + 4) * 13);
        st32(c, local, ld32(c, local) + 1);
    }
    c.v0 = 0;
}
} // namespace fn_libsd_022B4_BusyWait

// ===== 02310_Wait (was 02310_Wait.cpp) =====
// libsd 0x2310 Wait(n): BusyWait n times. v0 is left 0 (untouched when n <= 0).
#include "libsd.h"
namespace fn_libsd_02310_Wait {
using namespace libsd;

IOP_DECOMP(libsd, 0x2310, Wait)
{
    const int32_t n = static_cast<int32_t>(arg(c, 0));
    frame(c, 0x20);
    for (int32_t i = 0; i < n; ++i)
        call(c, mod(c, fn_BusyWait), 1);
    if (n > 0)
        c.v0 = 0;
}
} // namespace fn_libsd_02310_Wait

// ===== 02358_DmaControl (was 02358_DmaControl.cpp) =====
// libsd 0x2358 DmaControl(command, ...): the SPU2 DMA helper. command >> 4 is the channel (0 = core 0 / IOP DMA 4,
// 1 = core 1 / DMA 7); command & 0xF:
//   2 (address): set the transfer start address (TSA) to the sound RAM address given, rounded down to 16 bytes.
//   4 (busy?): -1 when the core is in a DMA mode (ATTR bits 4-5), its IOP DMA is running or auto-DMA is on; else 0.
//   6 (write to sound RAM) / 5 (read from it) (iopAddr, size): switch the core to DMA write (ATTR 0x20) / read
//      (0x30), clear / set the bus delay bits and start the IOP DMA in 64-byte blocks; returns the bytes it will move
//      (size rounded up to 64).
//   10 (stop): stop the IOP DMA and the core's DMA mode (waiting for both), clear auto-DMA, mark the channel idle
//      and set its event flag; returns the IOP address the DMA had reached (low 24 bits, plus g_blockHalf << 24 when
//      auto-DMA was on), or 0 when it wasn't running.
//   anything else: returns 0.
// The original spills its register arguments to its caller's argument slots and reads the extra ones from there.
#include "libsd.h"
namespace fn_libsd_02358_DmaControl {
using namespace libsd;

IOP_DECOMP(libsd, 0x2358, DmaControl)
{
    for (int i = 0; i < 4; ++i)
        st32(c, c.sp + 4 * i, c.a[i]);
    const uint32_t command = arg(c, 0);
    const uint32_t f = frame(c, 0x40);
    saveRa(c, 0x38);
    const uint32_t local = f + 0x10, intrState = f + 0x14;
    const uint32_t ch = static_cast<uint32_t>(static_cast<int32_t>(command) >> 4);
    const uint32_t core = ch << 10;              // the core's SPU2 register offset
    const uint32_t dma = ch * 0x440;             // the channel's IOP DMA register offset
    const uint32_t chcr = DMA_CHCR + dma;
    const uint32_t arg1 = ld32(c, c.sp + 4), arg2 = ld32(c, c.sp + 8);

    switch ((command & 0xF) - 2)
    {
    case 0: // 2: transfer start address
    {
        const uint32_t tsa = (arg1 >> 1) & ~7u;
        st16(c, SPU2_TSA + 2 + core, tsa);
        st16(c, SPU2_TSA + core, tsa >> 16);
        st16(c, local, ld16(c, SPU2_TSA + core));
        ret(c, 0);
        return;
    }
    case 2: // 4: busy?
        if ((ld16(c, SPU2_ATTR + core) & 0x30) != 0 || (ld32(c, chcr) & 0x01000000u) != 0 ||
            ld16(c, SPU2_ADMAS + core) != 0)
            ret(c, 0xFFFFFFFFu);
        else
            ret(c, 0);
        return;
    case 3: // 5: read
    case 4: // 6: write
    {
        const bool write = (command & 0xF) == 6;
        call(c, mod(c, stub::CpuSuspendIntr), intrState);
        const uint32_t attr = ld16(c, SPU2_ATTR + core);
        st16(c, SPU2_ATTR + core, write ? ((attr & 0xFFCF) | 0x20) : (attr | 0x30));
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
        call(c, mod(c, write ? fn_SpuDelayClear : fn_SpuDelaySet), ch);
        const uint32_t size = ld32(c, c.sp + 8), address = ld32(c, c.sp + 4);
        const uint32_t blocks = (size >> 6) + ((size & 0x3F) != 0);
        st32(c, DMA_MADR + dma, address);
        st16(c, DMA_BCR_SIZE + dma, 0x10);
        st16(c, DMA_BCR_COUNT + dma, blocks);
        st32(c, chcr, write ? 0x01000201u : 0x01000200u);
        st16(c, local, ld32(c, chcr));
        ret(c, blocks << 6);
        return;
    }
    case 8: // 10: stop
    {
        uint32_t tag = 0, reached = 0;
        if (ld32(c, chcr) & 0x01000000u)
        {
            const uint32_t tagA = ld32(c, mod(c, g_blockHalf) + 4 * ch);
            const uint32_t madrA = ld32(c, DMA_MADR + dma);
            tag = ld32(c, mod(c, g_blockHalf) + 4 * ch);
            reached = ld32(c, DMA_MADR + dma);
            if (tagA == tag && madrA != reached)
                reached = madrA;
            st32(c, chcr, ld32(c, chcr) & 0xFEFFFFFFu);
            if ((ld16(c, SPU2_ATTR + core) & 0x30) != 0 && (ld16(c, SPU2_STAT + core) & 0x80) == 0)
            {
                // wait (at most 0x1000000 tries) for the core's DMA to be ready
                for (uint32_t n = 1; !(0x01000000u < n); ++n)
                    if (ld16(c, SPU2_STAT + core) & 0x80)
                        break;
            }
        }
        const uint32_t attrReg = SPU2_ATTR + core;
        if (ld16(c, attrReg) & 0x30)
        {
            call(c, mod(c, stub::CpuSuspendIntr), intrState);
            const uint32_t attr = ld16(c, attrReg);
            const uint32_t state = ld32(c, intrState);
            st16(c, attrReg, attr & 0xFFCF);
            call(c, mod(c, stub::CpuResumeIntr), state);
            if (ld16(c, attrReg) & 0x30)
                for (uint32_t n = 1; n < 0xF01; ++n)
                    if ((ld16(c, attrReg) & 0x30) == 0)
                        break;
        }
        bool autoDma = false;
        if (ld16(c, SPU2_ADMAS + core) & 7)
        {
            autoDma = true;
            st16(c, SPU2_ADMAS + core, 0);
        }
        if (call(c, mod(c, stub::QueryIntrContext)) != 0)
            call(c, mod(c, stub::iSetEventFlag), ld32(c, mod(c, g_transEvent) + 4 * ch), 1);
        else
            call(c, mod(c, stub::SetEventFlag), ld32(c, mod(c, g_transEvent) + 4 * ch), 1);
        st32(c, mod(c, g_transDone) + 4 * ch, 0);
        st32(c, mod(c, g_dmaIdle) + 4 * ch, 1);
        st32(c, mod(c, g_chainNext) + 4 * ch, 0);
        st16(c, local, ld32(c, mod(c, g_dmaIdle) + 4 * ch));
        uint32_t result = 0;
        if (reached != 0)
        {
            result = reached & 0x00FFFFFFu;
            if (autoDma)
                result |= tag << 24;
        }
        ret(c, result);
        return;
    }
    default:
        ret(c, 0);
        return;
    }
}
} // namespace fn_libsd_02358_DmaControl

// ===== 0280C_PioWrite (was 0280C_PioWrite.cpp) =====
// libsd 0x280C PioWrite(iopAddr, size, channel): a voice transfer done by the CPU (sceSdVoiceTrans mode 8): copies
// size bytes to the core's data port 0x40 bytes (32 halfwords) at a time, each time switching the core to manual
// write (ATTR bits 4-5 = 1) and waiting (at most 0xF00 short waits) for its status bit 10 (busy) to clear. Then
// leaves manual mode and marks the channel idle. Returns 0.
#include "libsd.h"
namespace fn_libsd_0280C_PioWrite {
using namespace libsd;

IOP_DECOMP(libsd, 0x280C, PioWrite)
{
    uint32_t src = arg(c, 0), size = arg(c, 1);
    const uint32_t channel = arg(c, 2);
    st32(c, c.sp + 8, channel); // spilled to its argument slot, read back at the end
    const uint32_t f = frame(c, 0x40);
    saveRa(c, 0x3C);
    const uint32_t intrState = f + 0x14, local = f + 0x10;
    const uint32_t core = channel << 10;
    while (size != 0)
    {
        const uint32_t chunk = size < 0x41 ? size : 0x40;
        for (int32_t i = 0; i < static_cast<int32_t>(chunk); i += 2, src += 2)
            st16(c, SPU2_DATA + core, ld16(c, src));
        call(c, mod(c, stub::CpuSuspendIntr), intrState);
        const uint32_t attr = ld16(c, SPU2_ATTR + core);
        const uint32_t state = ld32(c, intrState);
        st16(c, SPU2_ATTR + core, (attr & 0xFFCF) | 0x10);
        call(c, mod(c, stub::CpuResumeIntr), state);
        if (ld16(c, SPU2_STAT + core) & 0x400)
            for (uint32_t tries = 1; tries < 0xF01; ++tries)
            {
                call(c, mod(c, fn_Wait), 1);
                if ((ld16(c, SPU2_STAT + core) & 0x400) == 0)
                    break;
            }
        size -= chunk;
    }
    call(c, mod(c, stub::CpuSuspendIntr), intrState);
    const uint32_t attr = ld16(c, SPU2_ATTR + (channel << 10));
    const uint32_t state = ld32(c, intrState);
    st16(c, SPU2_ATTR + (channel << 10), attr & 0xFFCF);
    call(c, mod(c, stub::CpuResumeIntr), state);
    const uint32_t idle = mod(c, g_dmaIdle) + 4 * ld32(c, c.sp + 8);
    st32(c, idle, 1);
    st32(c, local, ld32(c, idle));
    ret(c, 0);
}
} // namespace fn_libsd_0280C_PioWrite

// ===== 029A8_AutoDmaOff (was 029A8_AutoDmaOff.cpp) =====
// libsd 0x29A8 AutoDmaOff(unused, coreHalfwords): leaves the core's DMA mode (ATTR bits 4-5 cleared) and switches
// auto-DMA off (ADMAS = 0); coreHalfwords is the core's register offset in halfwords (core << 9). v0 is left as
// ADMAS read back.
#include "libsd.h"
namespace fn_libsd_029A8_AutoDmaOff {
using namespace libsd;

IOP_DECOMP(libsd, 0x29A8, AutoDmaOff)
{
    const uint32_t offset = arg(c, 1) << 1;
    st16(c, SPU2_ATTR + offset, ld16(c, SPU2_ATTR + offset) & 0xFFCF);
    st16(c, SPU2_ADMAS + offset, 0);
    c.v0 = ld16(c, SPU2_ADMAS + offset);
    st32(c, frame(c, 0x8), c.v0); // a volatile local
}
} // namespace fn_libsd_029A8_AutoDmaOff

// ===== 029EC_TransIntrHandler (was 029EC_TransIntrHandler.cpp) =====
// libsd 0x29EC TransIntrHandler(data): the IOP DMA interrupt handler of channel 4 / 7 (data = &g_transIntrData[ch]).
// data->mode says what was running: bits 0xC00 0x400 = a write to sound RAM, 0x800 = a read from it (anything else:
// nothing is done); bit 0 the channel; bits 0x300 0x100 = a voice transfer, 0x200 = a block (streaming) transfer.
//   voice: wait for the core's DMA to be ready and leave DMA mode; after a read flush the data cache. A chained
//      transfer goes on through g_chainNext(ch, 0); otherwise set the channel's event flag, then call the
//      transfer-interrupt handler (ch, data->arg) or the transfer callback (marking the channel idle), or with
//      neither just note g_transDone.
//   block, mode 0x8000 (a callback feeds the buffers): ask g_blockCallback(ch, arg, &address, &size) for the next
//      buffer and restart the DMA on it; size <= 0 (or no callback) ends the transfer (AutoDmaOff). No handler call.
//   block, mode 0x1000 (two halves): restart the DMA on the other half of the buffer; otherwise end the transfer.
//      Then flush after a read and call the handler or callback as above (without marking the channel idle).
// Always returns 1 (the interrupt was handled).
#include "libsd.h"
namespace fn_libsd_029EC_TransIntrHandler {
using namespace libsd;

namespace
{
    // the handler or callback the transfer was started with; v0 = the function, as the original's jalr leaves it
    void CallHandler(Ctx &c, uint32_t ch, uint32_t data, bool markIdle)
    {
        const uint32_t handler = ld32(c, mod(c, g_transIntrHandler) + 4 * ch);
        if (handler != 0)
        {
            if (markIdle)
                st32(c, mod(c, g_dmaIdle) + 4 * ch, 1);
            const uint32_t argument = ld32(c, data + 4);
            c.v0 = handler;
            call(c, handler, ch, argument);
            return;
        }
        const uint32_t callback = ld32(c, mod(c, g_transCallback) + 4 * ch);
        if (callback != 0)
        {
            if (markIdle)
                st32(c, mod(c, g_dmaIdle) + 4 * ch, 1);
            c.v0 = callback;
            call(c, callback);
        }
        else if (markIdle)
            st32(c, mod(c, g_transDone) + 4 * ch, 1);
    }
}

IOP_DECOMP(libsd, 0x29EC, TransIntrHandler)
{
    const uint32_t data = arg(c, 0);
    const uint32_t f = frame(c, 0x40);
    saveRa(c, 0x3C);
    const uint32_t mode = ld32(c, data);
    uint32_t write;
    if ((mode & 0xC00) == 0x400)
        write = 1;
    else if ((mode & 0xC00) == 0x800)
        write = 0;
    else
    {
        ret(c, 1);
        return;
    }
    const uint32_t ch = mode & 1;
    const uint32_t core = ch << 10, dma = ch * 0x440;

    if ((mode & 0x300) == 0x100) // voice transfer
    {
        const uint32_t stat = SPU2_STAT + core;
        if ((ld16(c, stat) & 0x80) == 0)
            for (uint32_t n = 1; !(0x01000000 < static_cast<int32_t>(n)); ++n)
                if (ld16(c, stat) & 0x80)
                    break;
        const uint32_t attr = SPU2_ATTR + core;
        st16(c, attr, ld16(c, attr) & 0xFFCF);
        if (ld16(c, attr) & 0x30)
            for (uint32_t n = 1; n < 0xF01; ++n)
                if ((ld16(c, attr) & 0x30) == 0)
                    break;
        if (!write)
            call(c, mod(c, stub::FlushDcache));
        const uint32_t next = ld32(c, mod(c, g_chainNext) + 4 * ch);
        if (next != 0)
        {
            c.v0 = next;
            call(c, next, ch, 0);
            ret(c, 1);
            return;
        }
        call(c, mod(c, stub::iSetEventFlag), ld32(c, mod(c, g_transEvent) + 4 * ch), 1);
        CallHandler(c, ch, data, true);
        ret(c, 1);
        return;
    }
    if ((mode & 0x300) != 0x200)
    {
        ret(c, 1);
        return;
    }

    // block transfer
    const uint32_t chcr = DMA_CHCR + dma;
    if (mode & 0x8000)
    {
        const uint32_t cb = mod(c, g_blockCallback) + 8 * ch;
        const uint32_t fn = ld32(c, cb);
        if (fn != 0)
        {
            const uint32_t address = f + 0x14, size = f + 0x18;
            const uint32_t argument = ld32(c, cb + 4);
            c.v0 = fn;
            call(c, fn, ch, argument, address, size);
            const int32_t bytes = static_cast<int32_t>(ld32(c, size));
            if (bytes <= 0)
            {
                call(c, mod(c, 0x29A8), ch, ch << 9);
                st32(c, cb, 0);
                st32(c, cb + 4, 0);
            }
            else
            {
                const int32_t q = bytes >> 6;
                st16(c, DMA_BCR_COUNT + dma, q + ((bytes - (q << 6)) > 0));
                st32(c, DMA_MADR + dma, ld32(c, address));
                st32(c, chcr, write | 0x01000200u);
                st32(c, f + 0x10, ld32(c, chcr));
            }
        }
        else
            call(c, mod(c, 0x29A8), ch, ch << 9);
        if (!write)
            call(c, mod(c, stub::FlushDcache));
        ret(c, 1);
        return;
    }
    if (mode & 0x1000)
    {
        const uint32_t half = 1 - ld32(c, mod(c, g_blockHalf) + 4 * ch);
        const uint32_t address =
            ld32(c, mod(c, g_blockBuffer) + 4 * ch) + half * ld32(c, mod(c, g_blockHalfSize) + 4 * ch);
        const int32_t halfSize = static_cast<int32_t>(ld32(c, mod(c, g_blockHalfSize) + 4 * ch));
        st16(c, DMA_BCR_COUNT + dma, halfSize / 64 + (halfSize % 64 > 0));
        st32(c, mod(c, g_blockHalf) + 4 * ch, half);
        st32(c, DMA_MADR + dma, address);
        st32(c, chcr, write | 0x01000200u);
        st32(c, f + 0x10, ld32(c, chcr));
    }
    else
        call(c, mod(c, 0x29A8), ch, ch << 9);
    if (!write)
        call(c, mod(c, stub::FlushDcache));
    CallHandler(c, ch, data, false);
    ret(c, 1);
}
} // namespace fn_libsd_029EC_TransIntrHandler

// ===== 02EB8_BlockTransStatus (was 02EB8_BlockTransStatus.cpp) =====
// libsd 0x2EB8 BlockTransStatus(channel, flag): where a block (streaming) transfer is: the IOP address its DMA has
// reached (low 24 bits; 0 when auto-DMA is off) with the buffer half playing in the top byte. The DMA address and
// g_blockHalf are read twice, and the first address kept when the half didn't change between the reads but the
// address did. flag is unused; the channel isn't masked.
#include "libsd.h"
namespace fn_libsd_02EB8_BlockTransStatus {
using namespace libsd;

IOP_DECOMP(libsd, 0x2EB8, BlockTransStatus)
{
    const uint32_t ch = arg(c, 0);
    const uint32_t madr = DMA_MADR + ch * 0x440;
    const uint32_t halfA = ld32(c, mod(c, g_blockHalf) + 4 * ch);
    const uint32_t madrA = ld32(c, madr);
    const uint32_t halfB = ld32(c, mod(c, g_blockHalf) + 4 * ch);
    uint32_t reached = ld32(c, madr);
    if (halfA == halfB && madrA != reached)
        reached = madrA;
    if ((ld16(c, SPU2_ADMAS + (ch << 10)) & 7) == 0)
        reached = 0;
    ret(c, (halfB << 24) | (reached & 0x00FFFFFFu));
}
} // namespace fn_libsd_02EB8_BlockTransStatus

// ===== 02F4C_BlockTransWrite (was 02F4C_BlockTransWrite.cpp) =====
// libsd 0x2F4C BlockTransWrite(iop, size, channel, mode, start): starts a block (streaming) transfer to sound RAM
// from the buffer at iop (size bytes; with mode 0x10 it is two halves of size bytes, played in turn). start, when
// not 0, is where in the buffer to begin: in the first half, or with mode 0x10 in the second (g_blockHalf = 1);
// anywhere else returns -100. A start that leaves a part that isn't a whole 1 KB is moved back to the next 1 KB
// boundary below the end of its half. Switches the core to auto-DMA, then starts the IOP DMA in 64-byte blocks.
// Returns size.
#include "libsd.h"
namespace fn_libsd_02F4C_BlockTransWrite {
using namespace libsd;

IOP_DECOMP(libsd, 0x2F4C, BlockTransWrite)
{
    const uint32_t iop = arg(c, 0), size = arg(c, 1), ch = arg(c, 2) & 1, mode = arg(c, 3);
    const uint32_t start = arg(c, 4);
    const uint32_t f = frame(c, 0x38);
    saveRa(c, 0x30);
    const uint32_t core = ch << 10, dma = ch * 0x440;
    const uint32_t halfVar = mod(c, g_blockHalf) + 4 * ch;
    st32(c, mod(c, g_blockBuffer) + 4 * ch, iop);
    st32(c, halfVar, 0);
    st32(c, mod(c, g_blockHalfSize) + 4 * ch, size);

    uint32_t from = start, bytes;
    if (start == 0)
    {
        from = iop;
        bytes = size;
    }
    else
    {
        uint32_t offset = start - iop;
        bytes = size - offset;
        if (!(offset < size))
        {
            offset -= size;
            if (!(mode & 0x10) || !(offset < size))
            {
                ret(c, static_cast<uint32_t>(-100));
                return;
            }
            st32(c, halfVar, ld32(c, halfVar) + 1);
            bytes = size - offset;
        }
        const int32_t left = static_cast<int32_t>(bytes);
        if (left % 1024 > 0)
        {
            bytes = static_cast<uint32_t>(left / 1024 + 1) << 10;
            from = iop + ld32(c, halfVar) * size + (size - bytes);
        }
    }

    const uint32_t intrState = f + 0x14;
    call(c, mod(c, stub::CpuSuspendIntr), intrState);
    st16(c, SPU2_ATTR + core, ld16(c, SPU2_ATTR + core) & 0xFFCF);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
    st16(c, SPU2_TSA + core, 0);
    st16(c, SPU2_TSA + 2 + core, 0);
    st16(c, SPU2_ADMAS + core, 1u << ch);
    call(c, mod(c, fn_SpuDelayClear), ch);
    st32(c, DMA_MADR + dma, from);
    st16(c, DMA_BCR_SIZE + dma, 0x10);
    const int32_t n = static_cast<int32_t>(bytes);
    st16(c, DMA_BCR_COUNT + dma, (n / 64) + (n % 64 > 0));
    st32(c, DMA_CHCR + dma, 0x01000201u);
    st32(c, f + 0x10, ld32(c, DMA_CHCR + dma));
    ret(c, size);
}
} // namespace fn_libsd_02F4C_BlockTransWrite

// ===== 03174_BlockTransRead (was 03174_BlockTransRead.cpp) =====
// libsd 0x3174 BlockTransRead(iop, size, channel, mode): starts a block transfer FROM the core into the buffer at
// iop: two halves of size bytes, filled in turn (the core's output, as chosen by mode: bits 8-11 pick the sound
// RAM area (TSA = 0x400 + (mode & 0xF00) * 2, in halfwords), bits 12-15 go to the core's register 0x1AE). Switches
// the core to auto-DMA read (ADMAS = 4), then starts the IOP DMA in 64-byte blocks. Returns size.
#include "libsd.h"
namespace fn_libsd_03174_BlockTransRead {
using namespace libsd;

IOP_DECOMP(libsd, 0x3174, BlockTransRead)
{
    const uint32_t iop = arg(c, 0), size = arg(c, 1), ch = arg(c, 2) & 1, mode = arg(c, 3);
    const uint32_t f = frame(c, 0x38);
    saveRa(c, 0x34);
    const uint32_t core = ch << 10, dma = ch * 0x440;
    st32(c, mod(c, g_blockBuffer) + 4 * ch, iop);
    st32(c, mod(c, g_blockHalf) + 4 * ch, 0);
    st32(c, mod(c, g_blockHalfSize) + 4 * ch, size);

    const uint32_t intrState = f + 0x14;
    call(c, mod(c, stub::CpuSuspendIntr), intrState);
    st16(c, SPU2_ATTR + core, ld16(c, SPU2_ATTR + core) & 0xFFCF);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
    st16(c, SPU2_TSA + core, 0);
    st16(c, SPU2_TSA + 2 + core, ((mode & 0xF00) << 1) + 0x400);
    st16(c, 0xBF9001AEu + core, (mode & 0xF000) >> 11);
    call(c, mod(c, fn_Wait), 3);
    st16(c, SPU2_ADMAS + core, 4);
    call(c, mod(c, fn_SpuDelaySet), ch);
    st32(c, DMA_MADR + dma, iop);
    st16(c, DMA_BCR_SIZE + dma, 0x10);
    const int32_t n = static_cast<int32_t>(ld32(c, mod(c, g_blockHalfSize) + 4 * ch));
    st16(c, DMA_BCR_COUNT + dma, n / 64 + (n % 64 > 0));
    st32(c, DMA_CHCR + dma, 0x01000200u);
    st32(c, f + 0x10, ld32(c, DMA_CHCR + dma));
    ret(c, size);
}
} // namespace fn_libsd_03174_BlockTransRead

// ===== 03340_SifSendAndWait (was 03340_SifSendAndWait.cpp) =====
// libsd 0x3340 SifSendAndWait(dest, src, size): sends size bytes from IOP src to EE dest over SIF DMA (one
// SifDmaTransfer {src, dest, size, attr 0} on the stack, queued with interrupts off) and waits for it to finish.
// Returns -1 when the DMA couldn't be queued (or, never in practice, after 2^31 polls), else 0.
#include "libsd.h"
namespace fn_libsd_03340_SifSendAndWait {
using namespace libsd;

IOP_DECOMP(libsd, 0x3340, SifSendAndWait)
{
    const uint32_t f = frame(c, 0x40);
    saveRa(c, 0x38);
    const uint32_t transfer = f + 0x10, intrState = f + 0x20;
    st32(c, transfer + 4, arg(c, 0));
    st32(c, transfer + 0, arg(c, 1));
    st32(c, transfer + 8, arg(c, 2));
    st32(c, transfer + 0xC, 0);
    call(c, mod(c, stub::CpuSuspendIntr), intrState);
    const uint32_t id = call(c, mod(c, stub::sceSifSetDma), transfer, 1);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
    if (id == 0)
    {
        ret(c, 0xFFFFFFFFu);
        return;
    }
    for (int32_t polls = 0;;)
    {
        call(c, mod(c, stub::CpuSuspendIntr), intrState);
        const int32_t status = static_cast<int32_t>(call(c, mod(c, stub::sceSifDmaStat), id));
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
        polls = static_cast<int32_t>(static_cast<uint32_t>(polls) + 1);
        if (status < 0)
            break;
        if (polls < 0)
        {
            ret(c, 0xFFFFFFFFu);
            return;
        }
    }
    ret(c, 0);
}
} // namespace fn_libsd_03340_SifSendAndWait

// ===== 033FC_sceSdProcBatch (was 033FC_sceSdProcBatch.cpp) =====
// libsd 0x33FC sceSdProcBatch(batch, results, count): runs count 8-byte commands {u16 command, u16 entry, u32 value}
// (the low halfword of value where a call takes 16 bits):
//   1 sceSdSetParam(entry, value)    2 sceSdSetSwitch(entry, value)  3 sceSdSetAddr(entry, value)
//   4 sceSdSetCoreAttr(entry, value) 5 *(u32 *)value = entry
//   6 send entry (one word, through g_batchWord) to EE address value  7 send entry bytes of results to EE address value
//   0x11 sceSdGetParam(entry)  0x12 sceSdGetSwitch(entry)  0x13 sceSdGetAddr(entry)  0x14 sceSdGetCoreAttr(entry)
// (the Get ones and 6/7 give a result; the rest 0; GetParam and GetCoreAttr are cut to 16 bits). When results isn't
// null each command's result is stored there in turn. Returns the number of commands run, or -(i + 1) at the first
// unknown command i.
#include "libsd.h"
namespace fn_libsd_033FC_sceSdProcBatch {
using namespace libsd;

IOP_DECOMP(libsd, 0x33FC, sceSdProcBatch)
{
    const uint32_t batch = arg(c, 0), results = arg(c, 1), count = arg(c, 2);
    const uint32_t f = frame(c, 0x40);
    saveRa(c, 0x38);
    uint32_t i = 0, out = results;
    for (; i < count; ++i)
    {
        const uint32_t entry = batch + 8 * i;
        const uint32_t e2 = ld16(c, entry + 2);
        uint32_t result = 0;
        switch (ld16(c, entry))
        {
        case 1: call(c, mod(c, fn_sceSdSetParam), e2, ld16(c, entry + 4)); break;
        case 2: call(c, mod(c, fn_sceSdSetSwitch), e2, ld32(c, entry + 4)); break;
        case 3: call(c, mod(c, fn_sceSdSetAddr), e2, ld32(c, entry + 4)); break;
        case 4: call(c, mod(c, fn_sceSdSetCoreAttr), e2, ld16(c, entry + 4)); break;
        case 5: st32(c, ld32(c, entry + 4), e2); break;
        case 6:
        {
            const uint32_t dest = ld32(c, entry + 4);
            st32(c, mod(c, g_batchWord), ld16(c, entry + 2));
            result = call(c, mod(c, fn_SifSendAndWait), dest, mod(c, g_batchWord), 4);
            break;
        }
        case 7:
        {
            const uint32_t dest = ld32(c, entry + 4);
            result = call(c, mod(c, fn_SifSendAndWait), dest, results, ld16(c, entry + 2));
            break;
        }
        case 0x11: result = call(c, mod(c, fn_sceSdGetParam), e2) & 0xFFFF; break;
        case 0x12: result = call(c, mod(c, fn_sceSdGetSwitch), e2); break;
        case 0x13: result = call(c, mod(c, fn_sceSdGetAddr), e2); break;
        case 0x14: result = call(c, mod(c, fn_sceSdGetCoreAttr), e2) & 0xFFFF; break;
        default:
            st32(c, f + 0x10, 0);
            st32(c, f + 0x14, ld32(c, f + 0x10));
            ret(c, static_cast<uint32_t>(-1) - i);
            return;
        }
        if (results != 0)
            st32(c, out, result);
        out += 4;
    }
    st32(c, f + 0x10, 0);
    st32(c, f + 0x14, ld32(c, f + 0x10));
    ret(c, i);
}
} // namespace fn_libsd_033FC_sceSdProcBatch

// ===== 035E8_sceSdProcBatchEx (was 035E8_sceSdProcBatchEx.cpp) =====
// libsd 0x35E8 sceSdProcBatchEx(batch, results, count, voiceMask): sceSdProcBatch with voice masks. A SetParam /
// GetParam command whose entry has all voice bits set (entry & 0x3E == 0x3E), or a SetAddr / GetAddr one with
// entry & 0x7E == 0x7E, runs for each voice 0-23 in voiceMask (the voice put in bits 1-5 of the entry):
//   SetParam / SetAddr: one call per voice; the results index moves on by one per voice called, less one.
//   GetParam: a result slot for EVERY voice 0-23, holding the last value read (0 before the first masked voice).
//   GetAddr: a result slot per masked voice.
// After each command its result (0 for the Set ones) is stored at results[index] and the index moves on.
// Returns the final index (the number of result slots), or -(i + 1) at the first unknown command i.
// The original keeps count and voiceMask in its caller's argument slots.
#include "libsd.h"
namespace fn_libsd_035E8_sceSdProcBatchEx {
using namespace libsd;

namespace
{
    uint32_t VoiceEntry(uint32_t entry, uint32_t voice) { return ((entry & 0xFFC1) | (voice << 1)) & 0xFFFF; }
}

IOP_DECOMP(libsd, 0x35E8, sceSdProcBatchEx)
{
    const uint32_t batch = arg(c, 0), results = arg(c, 1);
    st32(c, c.sp + 8, arg(c, 2));
    st32(c, c.sp + 0xC, arg(c, 3));
    const uint32_t f = frame(c, 0x40);
    saveRa(c, 0x3C);
    const auto mask = [&c]() { return ld32(c, c.sp + 0xC); };
    uint32_t i = 0, index = 0;
    if (ld32(c, c.sp + 8) != 0)
    {
        do
        {
            const uint32_t entry = batch + 8 * i;
            const uint32_t e2 = ld16(c, entry + 2);
            uint32_t result = 0;
            switch (ld16(c, entry))
            {
            case 1: // SetParam
                if ((e2 & 0x3E) != 0x3E)
                    call(c, mod(c, fn_sceSdSetParam), e2, ld16(c, entry + 4));
                else
                {
                    for (uint32_t v = 0; v < 24; ++v)
                        if (mask() & (1u << v))
                        {
                            ++index;
                            call(c, mod(c, fn_sceSdSetParam), VoiceEntry(ld16(c, entry + 2), v), ld16(c, entry + 4));
                        }
                    --index;
                }
                break;
            case 2: call(c, mod(c, fn_sceSdSetSwitch), e2, ld32(c, entry + 4)); break;
            case 3: // SetAddr
                if ((e2 & 0x7E) != 0x7E)
                    call(c, mod(c, fn_sceSdSetAddr), e2, ld32(c, entry + 4));
                else
                {
                    for (uint32_t v = 0; v < 24; ++v)
                        if (mask() & (1u << v))
                        {
                            ++index;
                            call(c, mod(c, fn_sceSdSetAddr), VoiceEntry(ld16(c, entry + 2), v), ld32(c, entry + 4));
                        }
                    --index;
                }
                break;
            case 4: call(c, mod(c, fn_sceSdSetCoreAttr), e2, ld16(c, entry + 4)); break;
            case 5: st32(c, ld32(c, entry + 4), e2); break;
            case 6:
            {
                const uint32_t dest = ld32(c, entry + 4);
                st32(c, mod(c, g_batchWord), ld16(c, entry + 2));
                result = call(c, mod(c, fn_SifSendAndWait), dest, mod(c, g_batchWord), 4);
                break;
            }
            case 7:
            {
                const uint32_t dest = ld32(c, entry + 4);
                result = call(c, mod(c, fn_SifSendAndWait), dest, results, ld16(c, entry + 2));
                break;
            }
            case 0x11: // GetParam
                if ((e2 & 0x3E) != 0x3E)
                    result = call(c, mod(c, fn_sceSdGetParam), e2) & 0xFFFF;
                else
                {
                    uint32_t out = results + 4 * index;
                    for (uint32_t v = 0; v < 24; ++v, ++index, out += 4)
                    {
                        if (mask() & (1u << v))
                            result = call(c, mod(c, fn_sceSdGetParam), VoiceEntry(ld16(c, entry + 2), v)) & 0xFFFF;
                        if (results != 0)
                            st32(c, out, result);
                    }
                    --index;
                }
                break;
            case 0x12: result = call(c, mod(c, fn_sceSdGetSwitch), e2); break;
            case 0x13: // GetAddr
                if ((e2 & 0x7E) != 0x7E)
                    result = call(c, mod(c, fn_sceSdGetAddr), e2);
                else
                {
                    uint32_t out = results + 4 * index;
                    for (uint32_t v = 0; v < 24; ++v)
                        if (mask() & (1u << v))
                        {
                            result = call(c, mod(c, fn_sceSdGetAddr), VoiceEntry(ld16(c, entry + 2), v));
                            if (results != 0)
                                st32(c, out, result);
                            out += 4;
                            ++index;
                        }
                    --index;
                }
                break;
            case 0x14: result = call(c, mod(c, fn_sceSdGetCoreAttr), e2) & 0xFFFF; break;
            default:
                st32(c, f + 0x10, 0);
                st32(c, f + 0x14, ld32(c, f + 0x10));
                ret(c, ~i);
                return;
            }
            if (results != 0)
                st32(c, results + 4 * index, result);
            ++i;
            ++index;
        } while (i < ld32(c, c.sp + 8));
    }
    st32(c, f + 0x10, 0);
    st32(c, f + 0x14, ld32(c, f + 0x10));
    ret(c, index);
}
} // namespace fn_libsd_035E8_sceSdProcBatchEx

// ===== 039A0_sceSdSetParam (was 039A0_sceSdSetParam.cpp) =====
// libsd 0x39A0 sceSdSetParam(entry, value): writes a 16-bit voice or core parameter. entry: bit 0 core, bits 1-5
// voice, bit 7 "extra core register" (cores 0x28 apart instead of 0x400), bits 8-15 which register (g_paramRegs).
// v0 is left as the register's address.
#include "libsd.h"
namespace fn_libsd_039A0_sceSdSetParam {
using namespace libsd;

IOP_DECOMP(libsd, 0x39A0, sceSdSetParam)
{
    const uint32_t entry = arg(c, 0);
    const uint32_t stride = (entry & 0x80) ? 0x28u : 0x400u;
    const uint32_t reg = ParamReg(c, entry) + (entry & 1) * stride + (entry & 0x3E) * 8;
    st16(c, reg, arg(c, 1));
    c.v0 = reg;
}
} // namespace fn_libsd_039A0_sceSdSetParam

// ===== 039FC_sceSdGetParam (was 039FC_sceSdGetParam.cpp) =====
// libsd 0x39FC sceSdGetParam(entry): reads a 16-bit voice or core parameter (entry as for sceSdSetParam).
#include "libsd.h"
namespace fn_libsd_039FC_sceSdGetParam {
using namespace libsd;

IOP_DECOMP(libsd, 0x39FC, sceSdGetParam)
{
    const uint32_t entry = arg(c, 0);
    const uint32_t stride = (entry & 0x80) ? 0x28u : 0x400u;
    ret(c, ld16(c, ParamReg(c, entry) + (entry & 1) * stride + (entry & 0x3E) * 8));
}
} // namespace fn_libsd_039FC_sceSdGetParam

// ===== 03A5C_sceSdSetSwitch (was 03A5C_sceSdSetSwitch.cpp) =====
// libsd 0x3A5C sceSdSetSwitch(entry, value): writes a 24-bit per-voice switch of core entry & 1 (key on/off, ...):
// a register pair, low 16 bits then bits 16-23. v0 is left as the high register's address.
#include "libsd.h"
namespace fn_libsd_03A5C_sceSdSetSwitch {
using namespace libsd;

IOP_DECOMP(libsd, 0x3A5C, sceSdSetSwitch)
{
    const uint32_t entry = arg(c, 0), value = arg(c, 1);
    const uint32_t reg = ParamReg(c, entry) + ((entry & 1) << 10);
    st16(c, reg, value);
    st16(c, reg + 2, (value >> 16) & 0xFF);
    c.v0 = reg + 2;
}
} // namespace fn_libsd_03A5C_sceSdSetSwitch

// ===== 03A94_sceSdGetSwitch (was 03A94_sceSdGetSwitch.cpp) =====
// libsd 0x3A94 sceSdGetSwitch(entry): reads a per-voice switch register pair (low | high << 16).
#include "libsd.h"
namespace fn_libsd_03A94_sceSdGetSwitch {
using namespace libsd;

IOP_DECOMP(libsd, 0x3A94, sceSdGetSwitch)
{
    const uint32_t entry = arg(c, 0);
    const uint32_t reg = ParamReg(c, entry) + ((entry & 1) << 10);
    const uint32_t low = ld16(c, reg);
    ret(c, low | (ld16(c, reg + 2) << 16));
}
} // namespace fn_libsd_03A94_sceSdGetSwitch

// ===== 03ACC_sceSdSetAddr (was 03ACC_sceSdSetAddr.cpp) =====
// libsd 0x3ACC sceSdSetAddr(entry, address): writes a sound RAM address register pair (voice registers 0xC bytes
// apart): address >> 17 to the high one, and (address >> 1) & ~7 to the low one, except for register 0x1D, which
// has the high half only. v0 is left as the last value written, or 0x1D00.
#include "libsd.h"
namespace fn_libsd_03ACC_sceSdSetAddr {
using namespace libsd;

IOP_DECOMP(libsd, 0x3ACC, sceSdSetAddr)
{
    const uint32_t entry = arg(c, 0), address = arg(c, 1);
    const uint32_t reg = ParamReg(c, entry) + ((entry & 1) << 10) + (entry & 0x3E) * 6;
    st16(c, reg, address >> 17);
    if ((entry & 0xFF00) == 0x1D00)
    {
        c.v0 = 0x1D00;
        return;
    }
    c.v0 = (address >> 1) & 0xFFF8;
    st16(c, reg + 2, c.v0);
}
} // namespace fn_libsd_03ACC_sceSdSetAddr

// ===== 03B30_sceSdGetAddr (was 03B30_sceSdGetAddr.cpp) =====
// libsd 0x3B30 sceSdGetAddr(entry): reads a sound RAM address register pair (high << 17 | low << 1); register 0x1D
// has the high half only (the low bits read as 0x1FFFF). For registers 0x21 and 0x22 (moving addresses) the pair is
// read again, and the second reading used when the high half changed in between.
#include "libsd.h"
namespace fn_libsd_03B30_sceSdGetAddr {
using namespace libsd;

IOP_DECOMP(libsd, 0x3B30, sceSdGetAddr)
{
    const uint32_t entry = arg(c, 0);
    const uint32_t reg = ParamReg(c, entry) + ((entry & 1) << 10) + (entry & 0x3E) * 6;
    uint32_t high = ld16(c, reg) << 17, low = 0x1FFFF;
    const uint32_t which = entry & 0xFF00;
    if (which != 0x1D00)
    {
        low = ld16(c, reg + 2) << 1;
        if (which == 0x2100 || which == 0x2200)
        {
            const uint32_t high2 = ld16(c, reg) << 17;
            const uint32_t low2 = ld16(c, reg + 2) << 1;
            if (high != high2 || low == low2)
            {
                high = high2;
                low = low2;
            }
        }
    }
    ret(c, high | low);
}
} // namespace fn_libsd_03B30_sceSdGetAddr

// ===== 03BD0_sceSdNote2Pitch (was 03BD0_sceSdNote2Pitch.cpp) =====
// libsd 0x3BD0 sceSdNote2Pitch(centerNote, centerFine, note, fine): the SPU2 pitch (0x1000 = the sample's own rate)
// that plays note (+ fine / 128 semitones) for a sample recorded at centerNote (+ centerFine / 128). A semitone
// from g_noteTable times a fine step from g_fineTable, shifted down by the octave (rounding), never shifted up.
// Negative fine parts move the semitone by the fine quotient (this is how Sony's code does it).
#include "libsd.h"
namespace fn_libsd_03BD0_sceSdNote2Pitch {
using namespace libsd;

IOP_DECOMP(libsd, 0x3BD0, sceSdNote2Pitch)
{
    const uint32_t centerNote = arg(c, 0), centerFine = arg(c, 1) & 0xFFFF, note = arg(c, 2);
    int32_t fine = static_cast<int16_t>(arg(c, 3)) + static_cast<int32_t>(centerFine);
    const int32_t fineQ = fine / 128;
    const int32_t semis = static_cast<int16_t>(note + fineQ - centerNote);
    fine -= fineQ * 128;
    const int32_t q = semis / 12;
    int32_t rem = semis - q * 12;
    int32_t octave = q - 2, index = rem;
    if (static_cast<int16_t>(rem) < 0 || (static_cast<int16_t>(rem) == 0 && fine < 0))
    {
        index = rem + 12;
        octave = q - 3;
    }
    if (fine < 0)
    {
        index = index - 1 + fineQ;
        fine += (fineQ + 1) * 128;
    }
    const uint32_t a = ld16(c, mod(c, g_noteTable) + static_cast<uint32_t>(static_cast<int16_t>(index) * 2));
    const uint32_t b = ld16(c, mod(c, g_fineTable) + static_cast<uint32_t>(fine * 2));
    uint32_t pitch = static_cast<uint32_t>(static_cast<int32_t>(a * b) >> 16);
    const int32_t oct = static_cast<int16_t>(octave);
    if (oct < 0)
    {
        const uint32_t shift = static_cast<uint32_t>(-oct);
        pitch = (pitch + (1u << ((shift - 1) & 31))) >> (shift & 31);
    }
    ret(c, pitch & 0xFFFF);
}
} // namespace fn_libsd_03BD0_sceSdNote2Pitch

// ===== 03CE4_sceSdPitch2Note (was 03CE4_sceSdPitch2Note.cpp) =====
// libsd 0x3CE4 sceSdPitch2Note(centerNote, centerFine, pitch): the reverse of sceSdNote2Pitch: the note
// (high byte) and fine part (bits 1-6) that pitch (capped at 0x3FFF) plays, for a sample at centerNote/centerFine.
// The octave comes from pitch's highest set bit, the semitone and fine step from searching the two tables down.
#include "libsd.h"
namespace fn_libsd_03CE4_sceSdPitch2Note {
using namespace libsd;

IOP_DECOMP(libsd, 0x3CE4, sceSdPitch2Note)
{
    const uint32_t centerNote = arg(c, 0), centerFine = arg(c, 1);
    uint32_t pitch = arg(c, 2);
    if ((pitch & 0xFFFF) >= 0x4000)
        pitch = 0x3FFF;
    uint32_t top = 0, semi = 0, step = 0;
    const uint32_t p = pitch & 0xFFFF;
    for (uint32_t bit = 0; bit < 14; ++bit)
        if ((static_cast<int32_t>(p) >> bit) & 1)
            top = bit;
    const uint32_t norm = p << ((15 - top) & 31);
    for (int32_t i = 11; i >= 0; --i)
        if (!((norm & 0xFFFF) < ld16(c, mod(c, g_noteTable) + 2 * i)))
        {
            semi = i;
            break;
        }
    const uint32_t divisor = ld16(c, mod(c, g_noteTable) + 2 * (semi & 0xFFFF));
    const uint32_t dividend = (norm & 0xFFFF) << 15;
    uint32_t quotient;
    if (divisor == 0)
    {
        brk(c, 7);
        quotient = 0xFFFFFFFFu;
    }
    else
        quotient = dividend / divisor;
    quotient &= 0xFFFF;
    for (int32_t i = 127; i >= 0; --i)
        if (!(quotient < ld16(c, mod(c, g_fineTable) + 2 * i)))
        {
            step = i;
            break;
        }
    const uint32_t fine = centerFine + step + 1;
    const uint32_t noteValue = centerNote + (top - 12) * 12 + semi + ((fine & 0xFFFF) >> 7);
    ret(c, ((fine & 0x7E) + (noteValue << 8)) & 0xFFFE);
}
} // namespace fn_libsd_03CE4_sceSdPitch2Note

// ===== 03E20_SetSpdifMode (was 03E20_SetSpdifMode.cpp) =====
// libsd 0x3E20 SetSpdifMode(mode): sets the S/PDIF output (registers 0x7C0, 0x7C6 and 0x7C8 of the SPU2), the
// sceSdSetCoreAttr(SD_CORE_SPDIF_MODE) case. mode & 0xF: 0 PCM (0x7C0 bit 0x20), 1 bitstream (0x7C0 bit 0x100 and
// 0x7C6 bit 2), 2 off, 3 bitstream without the 0x7C6 bit; anything else returns -100 with nothing changed.
// mode & 0x80: copy protection bit (0x7C6 bit 15). mode & 0xF00: 0x800 / 0x400 / other media (0x7C6 bits 8-13
// and 0x7C8). Keeps the mode in g_spdifMode and returns 0.
#include "libsd.h"
namespace fn_libsd_03E20_SetSpdifMode {
using namespace libsd;

IOP_DECOMP(libsd, 0x3E20, SetSpdifMode)
{
    const uint32_t mode = arg(c, 0);
    const uint32_t f = frame(c, 0x8);
    uint32_t out = ld16(c, 0xBF9007C0u) & 0xFE57;
    uint32_t media = ld16(c, 0xBF9007C6u) & 0xFFF9;
    switch (mode & 0xF)
    {
    case 0: out |= 0x20; break;
    case 1: out |= 0x100; media |= 2; break;
    case 2: break;
    case 3: out |= 0x100; break;
    default: ret(c, static_cast<uint32_t>(-100)); return;
    }
    media = (mode & 0x80) ? (media | 0x8000) : (media & 0x7FFF);
    if ((mode & 0xF00) == 0x800)
    {
        st16(c, 0xBF9007C8u, 0x200);
        media = (media & 0xC0FF) | 0x1900;
    }
    else if ((mode & 0xF00) == 0x400)
    {
        st16(c, 0xBF9007C8u, 0);
        media = (media & 0xC0FF) | 0x100;
    }
    else
    {
        st16(c, 0xBF9007C8u, 0x200);
        media = (media & 0xC0FF) | 0x900;
    }
    st16(c, 0xBF9007C0u, out);
    st16(c, 0xBF9007C6u, media);
    st32(c, mod(c, g_spdifMode), mode);
    st32(c, f, ld32(c, mod(c, g_spdifMode))); // a volatile local
    ret(c, 0);
}
} // namespace fn_libsd_03E20_SetSpdifMode

// ===== 03F50_SetAttrBit (was 03F50_SetAttrBit.cpp) =====
// libsd 0x3F50 SetAttrBit(entry, on): sets or clears one bit of core (entry & 1)'s ATTR register (sceSdSetParam
// entry 0x2300), the bit g_attrBits[(entry >> 1) & 7] names, with interrupts off. The generic sceSdSetCoreAttr case.
#include "libsd.h"
namespace fn_libsd_03F50_SetAttrBit {
using namespace libsd;

IOP_DECOMP(libsd, 0x3F50, SetAttrBit)
{
    const uint32_t entry = arg(c, 0), on = arg(c, 1);
    const uint32_t f = frame(c, 0x28);
    saveRa(c, 0x24);
    const uint32_t bit = ld16(c, mod(c, g_attrBits) + (entry & 0xE));
    call(c, mod(c, stub::CpuSuspendIntr), f + 0x10);
    const uint32_t reg = ((entry & 1) | 0x2300) & 0xFFFF;
    const uint32_t value = call(c, mod(c, fn_sceSdGetParam), reg);
    const uint32_t shift = static_cast<uint32_t>(static_cast<int16_t>(bit)) & 31;
    call(c, mod(c, fn_sceSdSetParam), reg, ((value & ~(1u << shift)) | ((on & 1) << shift)) & 0xFFFF);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x10));
}
} // namespace fn_libsd_03F50_SetAttrBit

// ===== 03FEC_sceSdSetCoreAttr (was 03FEC_sceSdSetCoreAttr.cpp) =====
// libsd 0x3FEC sceSdSetCoreAttr(entry, value): sets a core attribute. entry & ~1: 0xA = S/PDIF mode (SetSpdifMode),
// 8 = noise clock (ATTR bits 8-13 = value & 0x3F, with interrupts off), anything else one ATTR bit (SetAttrBit).
#include "libsd.h"
namespace fn_libsd_03FEC_sceSdSetCoreAttr {
using namespace libsd;

IOP_DECOMP(libsd, 0x3FEC, sceSdSetCoreAttr)
{
    const uint32_t entry = arg(c, 0), value = arg(c, 1);
    const uint32_t f = frame(c, 0x28);
    saveRa(c, 0x20);
    const uint32_t which = entry & 0xFFFE;
    if (which == 0xA)
        call(c, mod(c, fn_SetSpdifMode), value & 0xFFFF);
    else if (which == 8)
    {
        call(c, mod(c, stub::CpuSuspendIntr), f + 0x10);
        const uint32_t reg = ((entry & 1) | 0x2300) & 0xFFFF;
        const uint32_t attr = call(c, mod(c, fn_sceSdGetParam), reg);
        call(c, mod(c, fn_sceSdSetParam), reg, ((attr & 0xFFFFC0FFu) | ((value & 0x3F) << 8)) & 0xFFFF);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x10));
    }
    else
        call(c, mod(c, fn_SetAttrBit), entry & 0xFFFF, value & 0xFFFF);
}
} // namespace fn_libsd_03FEC_sceSdSetCoreAttr

// ===== 040A0_sceSdGetCoreAttr (was 040A0_sceSdGetCoreAttr.cpp) =====
// libsd 0x40A0 sceSdGetCoreAttr(entry): reads a core attribute of core entry & 1. entry & 0xE: 2 effects on
// (ATTR bit 7), 4 IRQ on (bit 6), 6 mute (bit 14), 8 noise clock (bits 8-13), 0xA the S/PDIF mode last set;
// anything else 0.
#include "libsd.h"
namespace fn_libsd_040A0_sceSdGetCoreAttr {
using namespace libsd;

IOP_DECOMP(libsd, 0x40A0, sceSdGetCoreAttr)
{
    const uint32_t entry = arg(c, 0);
    const uint32_t attr = ld16(c, SPU2_ATTR + ((entry & 1) << 10));
    uint32_t value;
    switch (entry & 0xE)
    {
    case 2: value = (attr >> 7) & 1; break;
    case 4: value = (attr >> 6) & 1; break;
    case 6: value = (attr >> 14) & 1; break;
    case 8: value = (attr >> 8) & 0x3F; break;
    case 0xA: value = ld32(c, mod(c, g_spdifMode)); break;
    default: value = 0; break;
    }
    ret(c, value & 0xFFFF);
}
} // namespace fn_libsd_040A0_sceSdGetCoreAttr

// ===== 04130_sceSdSetTransCallback (was 04130_sceSdSetTransCallback.cpp) =====
// libsd 0x4130 sceSdSetTransCallback(channel, callback): sets the function called when a transfer on the DMA
// channel (its low 16 bits) ends. Returns the one it replaces.
#include "libsd.h"
namespace fn_libsd_04130_sceSdSetTransCallback {
using namespace libsd;

IOP_DECOMP(libsd, 0x4130, sceSdSetTransCallback)
{
    const uint32_t slot = mod(c, g_transCallback) + 4 * (arg(c, 0) & 0xFFFF);
    const uint32_t old = ld32(c, slot);
    st32(c, slot, arg(c, 1));
    st32(c, frame(c, 0x8), ld32(c, slot)); // a volatile local
    ret(c, old);
}
} // namespace fn_libsd_04130_sceSdSetTransCallback

// ===== 0416C_sceSdSetTransIntrHandler (was 0416C_sceSdSetTransIntrHandler.cpp) =====
// libsd 0x416C sceSdSetTransIntrHandler(channel, handler, argument): sets the interrupt-time handler for the end
// of a transfer on the DMA channel and its argument. Returns the handler it replaces.
#include "libsd.h"
namespace fn_libsd_0416C_sceSdSetTransIntrHandler {
using namespace libsd;

IOP_DECOMP(libsd, 0x416C, sceSdSetTransIntrHandler)
{
    const uint32_t channel = arg(c, 0), handler = arg(c, 1), argument = arg(c, 2);
    const uint32_t local = frame(c, 0x8);
    const uint32_t old = ld32(c, mod(c, g_transIntrHandler) + 4 * channel);
    st32(c, mod(c, g_transIntrHandler) + 4 * channel, handler);
    st32(c, mod(c, g_transIntrData) + 8 * channel + 4, argument);
    st32(c, local, argument); // a volatile local
    ret(c, old);
}
} // namespace fn_libsd_0416C_sceSdSetTransIntrHandler

// ===== 041A8_sceSdGetTransIntrHandlerArgument (was 041A8_sceSdGetTransIntrHandlerArgument.cpp) =====
// libsd 0x41A8 sceSdGetTransIntrHandlerArgument(channel): the argument given with the channel's transfer handler.
#include "libsd.h"
namespace fn_libsd_041A8_sceSdGetTransIntrHandlerArgument {
using namespace libsd;

IOP_DECOMP(libsd, 0x41A8, sceSdGetTransIntrHandlerArgument)
{
    ret(c, ld32(c, mod(c, g_transIntrData) + 8 * arg(c, 0) + 4));
}
} // namespace fn_libsd_041A8_sceSdGetTransIntrHandlerArgument

// ===== 041C0_sceSdSetIRQCallback (was 041C0_sceSdSetIRQCallback.cpp) =====
// libsd 0x41C0 sceSdSetIRQCallback(callback): sets the (old style) SPU2 IRQ callback. Returns the one it replaces.
#include "libsd.h"
namespace fn_libsd_041C0_sceSdSetIRQCallback {
using namespace libsd;

IOP_DECOMP(libsd, 0x41C0, sceSdSetIRQCallback)
{
    const uint32_t old = ld32(c, mod(c, g_irqCallback));
    st32(c, mod(c, g_irqCallback), arg(c, 0));
    st32(c, frame(c, 0x8), arg(c, 0)); // a volatile local
    ret(c, old);
}
} // namespace fn_libsd_041C0_sceSdSetIRQCallback

// ===== 041E0_sceSdSetSpu2IntrHandler (was 041E0_sceSdSetSpu2IntrHandler.cpp) =====
// libsd 0x41E0 sceSdSetSpu2IntrHandler(handler, argument): sets the SPU2 interrupt handler and its argument.
// Returns the handler it replaces.
#include "libsd.h"
namespace fn_libsd_041E0_sceSdSetSpu2IntrHandler {
using namespace libsd;

IOP_DECOMP(libsd, 0x41E0, sceSdSetSpu2IntrHandler)
{
    const uint32_t old = ld32(c, mod(c, g_spu2IntrHandler));
    st32(c, mod(c, g_spu2IntrHandler), arg(c, 0));
    st32(c, mod(c, g_spu2IntrArg), arg(c, 1));
    st32(c, frame(c, 0x8), arg(c, 1)); // a volatile local
    ret(c, old);
}
} // namespace fn_libsd_041E0_sceSdSetSpu2IntrHandler

// ===== 04208_sceSdGetSpu2IntrHandlerArgument (was 04208_sceSdGetSpu2IntrHandlerArgument.cpp) =====
// libsd 0x4208 sceSdGetSpu2IntrHandlerArgument(): the argument given with the SPU2 interrupt handler.
#include "libsd.h"
namespace fn_libsd_04208_sceSdGetSpu2IntrHandlerArgument {
using namespace libsd;

IOP_DECOMP(libsd, 0x4208, sceSdGetSpu2IntrHandlerArgument)
{
    ret(c, ld32(c, mod(c, g_spu2IntrArg)));
}
} // namespace fn_libsd_04208_sceSdGetSpu2IntrHandlerArgument

// ===== 04220_Spu2IntrHandler (was 04220_Spu2IntrHandler.cpp) =====
// libsd 0x4220 Spu2IntrHandler(unused): the SPU2 interrupt handler. While the SPU2's IRQ info register (0x7C2) has
// core bits (bit 2 core 0, bit 3 core 1): switch those cores' IRQ off (ATTR bit 6), then call
// g_spu2IntrHandler(cores, g_spu2IntrArg), or the old style g_irqCallback(0). Nothing is done when neither is set.
// Returns 1 (handled).
#include "libsd.h"
namespace fn_libsd_04220_Spu2IntrHandler {
using namespace libsd;

IOP_DECOMP(libsd, 0x4220, Spu2IntrHandler)
{
    frame(c, 0x20);
    saveRa(c, 0x1C);
    if (ld32(c, mod(c, g_spu2IntrHandler)) == 0 && ld32(c, mod(c, g_irqCallback)) == 0)
    {
        ret(c, 1);
        return;
    }
    for (uint32_t cores = (ld16(c, 0xBF9007C2u) & 0xC) >> 2; cores != 0; cores = (ld16(c, 0xBF9007C2u) & 0xC) >> 2)
    {
        if (cores & 1)
            st16(c, SPU2_ATTR, ld16(c, SPU2_ATTR) & 0xFFBF);
        if (cores & 2)
            st16(c, SPU2_ATTR + 0x400, ld16(c, SPU2_ATTR + 0x400) & 0xFFBF);
        const uint32_t handler = ld32(c, mod(c, g_spu2IntrHandler));
        if (handler != 0)
        {
            c.v0 = handler;
            call(c, handler, cores, ld32(c, mod(c, g_spu2IntrArg)));
        }
        else
        {
            const uint32_t callback = ld32(c, mod(c, g_irqCallback));
            if (callback != 0)
            {
                c.v0 = callback;
                call(c, callback, 0);
            }
        }
    }
    ret(c, 1);
}
} // namespace fn_libsd_04220_Spu2IntrHandler

// ===== 04344_InitSpu2Registers (was 04344_InitSpu2Registers.cpp) =====
// libsd 0x4344 InitSpu2Registers(): sets the SPU2 up after a reset: writes the 8 halfwords at g_initSound to sound
// RAM 0x5000 (TSA 0x2800, through the data port), runs a manual DMA write and waits (at most 0x1000000 Waits) for
// the transfer to finish, then clears all 24 voices of both cores (volume 0, pitch 0x3FFF, envelope 0, start
// 0x5000) and sets the key-off and the voice mix registers. Each register is written on core 1 first and core 0
// given the value read back. v0 is left as the last value read.
#include "libsd.h"
namespace fn_libsd_04344_InitSpu2Registers {
using namespace libsd;

IOP_DECOMP(libsd, 0x4344, InitSpu2Registers)
{
    const uint32_t f = frame(c, 0x38);
    saveRa(c, 0x30);
    const uint32_t local = f + 0x10; // the loop counters are volatile locals
    const auto mirror = [&c](uint32_t core1, uint32_t core0, uint32_t value) {
        st16(c, core1, value);
        const uint32_t back = ld16(c, core1);
        st16(c, core0, back);
        return back;
    };

    st16(c, SPU2_ATTR, ld16(c, SPU2_ATTR) & 0xFFCF);
    st16(c, SPU2_TSA, 0);
    st16(c, SPU2_TSA + 2, 0x2800);
    uint32_t src = mod(c, g_initSound);
    for (st32(c, local, 0); static_cast<int32_t>(ld32(c, local)) < 8; st32(c, local, ld32(c, local) + 1), src += 2)
        st16(c, SPU2_DATA, ld16(c, src));
    st16(c, SPU2_ATTR, (ld16(c, SPU2_ATTR) & 0xFFCF) | 0x10);
    st32(c, local, 0);
    if (ld16(c, SPU2_STAT) & 0x400)
        do
        {
            call(c, mod(c, fn_Wait), 1);
            st32(c, local, ld32(c, local) + 1);
            if (0x01000000 < static_cast<int32_t>(ld32(c, local)))
                break;
        } while (ld16(c, SPU2_STAT) & 0x400);
    st16(c, SPU2_ATTR, ld16(c, SPU2_ATTR) & 0xFFCF);

    uint32_t voice1 = 0xBF900400u, voice0 = 0xBF900000u, addr1 = 0xBF9005C0u, addr0 = 0xBF9001C0u;
    for (st32(c, local, 0); static_cast<int32_t>(ld32(c, local)) < 0x18; st32(c, local, ld32(c, local) + 1))
    {
        mirror(voice1 + 0, voice0 + 0, 0);      // volume left
        mirror(voice1 + 2, voice0 + 2, 0);      // volume right
        mirror(voice1 + 4, voice0 + 4, 0x3FFF); // pitch
        mirror(voice1 + 6, voice0 + 6, 0);      // envelope 1
        mirror(voice1 + 8, voice0 + 8, 0);      // envelope 2
        voice1 += 0x10;
        voice0 += 0x10;
        mirror(addr1 + 0, addr0 + 0, 0); // start address high
        mirror(addr1 + 2, addr0 + 2, 0x2800); //   and low
        addr1 += 0xC;
        addr0 += 0xC;
    }
    mirror(0xBF9005A0u, 0xBF9001A0u, 0xFFFF); // key off
    mirror(0xBF9005A2u, 0xBF9001A2u, 0xFF);
    call(c, mod(c, fn_Wait), 3);
    mirror(0xBF9005A4u, 0xBF9001A4u, 0xFFFF);
    mirror(0xBF9005A6u, 0xBF9001A6u, 0xFF);
    call(c, mod(c, fn_Wait), 3);
    mirror(0xBF900342u, 0xBF900340u, 0);
    c.v0 = mirror(0xBF900742u, 0xBF900740u, 0);
}
} // namespace fn_libsd_04344_InitSpu2Registers

// ===== 04644_InitDriverState (was 04644_InitDriverState.cpp) =====
// libsd 0x4644 InitDriverState(flags): sceSdInit's reset of the driver: switches the DMA 4 / DMA 7 / SPU2
// interrupts off and releases their handlers, marks both channels idle with no transfer, handler or callback, and
// (flags & 0xF == 0, a full init) forgets the effect settings and puts both cores' reverb work areas at the top of
// sound RAM (0x1DFFF0 / 0x1FFFF0). Then makes sure each channel has an event flag (created with attr 2, initial
// bit 1; an existing one gets bit 1 set). Returns 0, or -301 when an event flag couldn't be created.
#include "libsd.h"
#include <initializer_list>
namespace fn_libsd_04644_InitDriverState {
using namespace libsd;

IOP_DECOMP(libsd, 0x4644, InitDriverState)
{
    const uint32_t flags = arg(c, 0);
    const uint32_t f = frame(c, 0x38);
    saveRa(c, 0x34);
    const uint32_t oldState = f + 0x20, param = f + 0x10;
    for (uint32_t irq : {0x24u, 0x28u, 9u})
        call(c, mod(c, stub::DisableIntr), irq, oldState);
    for (uint32_t irq : {0x24u, 0x28u, 9u})
        call(c, mod(c, stub::ReleaseIntrHandler), irq);
    for (uint32_t ch = 0; ch < 2; ++ch)
    {
        st32(c, mod(c, g_pioDone) + 4 * ch, 0);
        st32(c, mod(c, g_dmaIdle) + 4 * ch, 1);
        st32(c, mod(c, g_transDone) + 4 * ch, 0);
        st32(c, mod(c, g_transIntrHandler) + 4 * ch, 0);
        st32(c, mod(c, g_chainNext) + 4 * ch, 0);
        st32(c, mod(c, g_transIntrData) + 8 * ch, ch); // what is running: nothing, on channel ch
        st32(c, mod(c, g_transIntrData) + 8 * ch + 4, 0);
        st32(c, mod(c, g_blockCallback) + 8 * ch, 0);
        st32(c, mod(c, g_blockCallback) + 8 * ch + 4, 0);
        st32(c, mod(c, g_transCallback) + 4 * ch, 0);
    }
    st32(c, mod(c, g_spu2IntrHandler), 0);
    st32(c, mod(c, g_spu2IntrArg), 0);
    st32(c, mod(c, g_irqCallback), 0);
    if ((flags & 0xF) == 0)
    {
        call(c, mod(c, stub::bzero), mod(c, 0x55F0), 0x28); // 0x55F0-0x5617: g_effect and the word before it
        st32(c, mod(c, g_effectStart), 0x1DFFF0);
        st32(c, mod(c, g_effectStart) + 4, 0x1FFFF0);
        st16(c, SPU2_ESA, 0xE);
        st16(c, SPU2_ESA + 2, 0xFFF8);
        st16(c, SPU2_ESA + 0x400, 0xF);
        st16(c, SPU2_ESA + 0x402, 0xFFF8);
    }
    uint32_t result = 0;
    st32(c, param + 0, 2); // attr
    st32(c, param + 8, 1); // initial bits
    st32(c, param + 4, 0); // option
    for (uint32_t ch = 0; ch < 2; ++ch)
    {
        const uint32_t event = mod(c, g_transEvent) + 4 * ch;
        if (static_cast<int32_t>(ld32(c, event)) > 0)
        {
            if (call(c, mod(c, stub::QueryIntrContext)) != 0)
                call(c, mod(c, stub::iSetEventFlag), ld32(c, event), 1);
            else
                call(c, mod(c, stub::SetEventFlag), ld32(c, event), 1);
        }
        else
        {
            st32(c, event, call(c, mod(c, stub::CreateEventFlag), param));
            if (!(static_cast<int32_t>(ld32(c, event)) > 0))
                result = static_cast<uint32_t>(-301);
        }
    }
    ret(c, result);
}
} // namespace fn_libsd_04644_InitDriverState

// ===== 048C8_InitState (was 048C8_InitState.cpp) =====
// libsd 0x48C8 InitState(): marks the driver as not initialised and forgets both channels' event flags.
// v0 is left as &g_transEvent.
#include "libsd.h"
namespace fn_libsd_048C8_InitState {
using namespace libsd;

IOP_DECOMP(libsd, 0x48C8, InitState)
{
    st32(c, mod(c, g_initDone), 0);
    st32(c, mod(c, g_transEvent), 0);
    st32(c, mod(c, g_transEvent) + 4, 0);
    c.v0 = mod(c, g_transEvent);
}
} // namespace fn_libsd_048C8_InitState

// ===== 048E4_sceSdInit (was 048E4_sceSdInit.cpp) =====
// libsd 0x48E4 sceSdInit(flags): initialises the SPU2 and the driver. flags & 0xF == 0 is a full (cold) init,
// which also resets the SPU2 and its effect settings. Sets the bus timing, the driver state, the registers and the
// cores, then enables and hooks the DMA 4 / DMA 7 interrupts (TransIntrHandler, with &g_transIntrData[ch]) and the
// SPU2 interrupt (Spu2IntrHandler). Returns InitDriverState's result (0 or -301).
#include "libsd.h"
#include <initializer_list>
namespace fn_libsd_048E4_sceSdInit {
using namespace libsd;

IOP_DECOMP(libsd, 0x48E4, sceSdInit)
{
    const uint32_t flags = arg(c, 0);
    frame(c, 0x20);
    saveRa(c, 0x1C);
    call(c, mod(c, fn_InitHardwareFull));
    const uint32_t cold = flags & 0xF;
    if (cold == 0)
        call(c, mod(c, fn_ResetSpu2), 0);
    const uint32_t result = call(c, mod(c, fn_InitDriverState), flags);
    call(c, mod(c, fn_InitSpu2Registers));
    call(c, mod(c, fn_InitCoreRegisters), cold);
    for (uint32_t irq : {0x24u, 0x28u, 9u})
        call(c, mod(c, stub::EnableIntr), irq);
    call(c, mod(c, stub::RegisterIntrHandler), 0x24, 1, mod(c, fn_TransIntrHandler), mod(c, g_transIntrData));
    call(c, mod(c, stub::RegisterIntrHandler), 0x28, 1, mod(c, fn_TransIntrHandler), mod(c, g_transIntrData) + 8);
    call(c, mod(c, stub::RegisterIntrHandler), 9, 1, mod(c, fn_Spu2IntrHandler), ld32(c, mod(c, g_spu2IntrArg)));
    st32(c, mod(c, g_initDone), 1);
    call(c, mod(c, fn_StackDelay));
    ret(c, result);
}
} // namespace fn_libsd_048E4_sceSdInit

// ===== 049C4_sceSdQuit (was 049C4_sceSdQuit.cpp) =====
// libsd 0x49C4 sceSdQuit(): stops both channels' DMA (DmaControl stop), deletes their event flags, and switches
// the DMA 7 / DMA 4 / SPU2 interrupts off and releases their handlers. Returns 0.
#include "libsd.h"
#include <initializer_list>
namespace fn_libsd_049C4_sceSdQuit {
using namespace libsd;

IOP_DECOMP(libsd, 0x49C4, sceSdQuit)
{
    const uint32_t f = frame(c, 0x20);
    saveRa(c, 0x1C);
    call(c, mod(c, fn_DmaControl), 0xA);
    call(c, mod(c, fn_DmaControl), 0x1A);
    for (uint32_t ch = 0; ch < 2; ++ch)
    {
        const uint32_t event = mod(c, g_transEvent) + 4 * ch;
        if (static_cast<int32_t>(ld32(c, event)) > 0)
            call(c, mod(c, stub::DeleteEventFlag), ld32(c, event));
    }
    for (uint32_t irq : {0x28u, 0x24u, 9u})
        call(c, mod(c, stub::DisableIntr), irq, f + 0x10);
    for (uint32_t irq : {0x28u, 0x24u, 9u})
        call(c, mod(c, stub::ReleaseIntrHandler), irq);
    call(c, mod(c, fn_StackDelay));
    ret(c, 0);
}
} // namespace fn_libsd_049C4_sceSdQuit
