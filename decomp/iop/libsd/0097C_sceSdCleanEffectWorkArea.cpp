// libsd 0x097C sceSdCleanEffectWorkArea(core, channel, mode): like sceSdClearEffectWorkArea but without waiting:
// the work area is cut into 0x400-byte blocks listed in g_chain[channel]; the first transfer is started here and
// ClearChainNext (hooked as g_chainNext) starts each next one from the DMA interrupt. Returns 0 once started, or:
// -100 mode 10 or more, -210 the channel's DMA is busy, -201 a voice transfer is running, or a failed transfer's
// error. Mode 0 returns 0 at once.
// Quirks kept: a size that isn't a multiple of 0x40 gets a first 0x40-byte transfer (mode 8, not waited for) to
// the unaligned start; the first chained transfer starts at the aligned start but g_chain's blocks start 0x400
// past it, and the first transfer is 0x400 bytes whatever the size.
#include "libsd.h"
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
