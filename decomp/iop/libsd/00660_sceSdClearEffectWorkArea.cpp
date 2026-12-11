// libsd 0x0660 sceSdClearEffectWorkArea(core, channel, mode): zeroes the core's reverb work area for effect mode
// (1-9; its size is g_effectBlocks[mode] 8-byte blocks, ending at EffectAreaEnd(core)) by voice transfers of
// g_zeroBlock on DMA channel, waiting for each (at most 0x400 bytes at a time). The channel's transfer handler and
// callback are held off meanwhile and put back after. Returns 0, or: -100 mode 10 or more, -210 the channel's DMA
// is busy, -201 a voice transfer is running, -202 called from an interrupt, or a failed transfer's error. Mode 0
// returns 0 at once.
// Quirk kept: when the size isn't a multiple of 0x40, a first 0x40-byte transfer goes to the unaligned start, and
// the rest starts 0x40-aligned from the end (the same bytes partly twice).
#include "libsd.h"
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
