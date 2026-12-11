// rwa 0xB1F4 SpuSetEffect(SpuDevice *d, uint32_t mode): when the device uses a core, takes the effect settings
// (mode - 1, the effect volume, delay and feedback last sent) into its sceSdEffectAttr. Unless a transfer is still
// running (the device semaphore at zero), it then mutes the effect volume and turns effects off on the cores in
// use and starts clearing the effect work area with silence (0x20000 bytes per core from 0x1C0000 or 0x1E0000,
// blocks of 0x800, 16 at a time); SpuTransferIrq applies the new effect when that is done.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t TransferStart = 0xAF60, SpuTransferIrq = 0xB1AC, s_silence = 0x1FFC0;

IOP_DECOMP(rwa, 0xB1F4, SpuSetEffect)
{
    const uint32_t d = arg(c, 0), mode = arg(c, 1);
    const uint32_t f = frame(c, 0x48);
    if ((ld32(c, d + spu::cores) & 3) == 0)
        return;
    st32(c, d + spu::effectSent, ld32(c, d + spu::effect));
    const uint32_t state = f + 0x44;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    const uint32_t attr = d + spu::effectAttr;
    st32(c, attr + 4, mode - 1);
    st16(c, attr + 8, lds16(c, d + spu::effectVolumeSent));
    st16(c, attr + 0xA, lds16(c, d + spu::effectVolumeSent + 2));
    st32(c, attr + 0xC, ld32(c, d + spu::effectDelaySent));
    st32(c, attr + 0x10, ld32(c, d + spu::effectFeedbackSent));
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    if (static_cast<int32_t>(call(c, mod(c, stub::PollSema), ld32(c, d + spu::sema))) == KE_SEMA_ZERO)
        return;
    for (uint32_t core = 0; core < 2; ++core)
        if ((ld32(c, d + spu::cores) & (1u << core)) != 0)
        {
            call(c, mod(c, stub::sceSdSetParam), (core | 0xB80) & 0xFFFF, 0); // effect volume left
            call(c, mod(c, stub::sceSdSetParam), (core | 0xC80) & 0xFFFF, 0); // and right
        }
    call(c, mod(c, stub::CpuSuspendIntr), state);
    for (uint32_t core = 0; core < 2; ++core)
        if ((ld32(c, d + spu::cores) & (1u << core)) != 0)
            call(c, mod(c, stub::sceSdSetCoreAttr), (core | 2) & 0xFFFF, 0); // SD_C_EFFECT_ENABLE off
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    const uint32_t desc = f + 0x34; // {kind 1, source, SPU2 address, block bytes}
    st32(c, desc, 1);
    st32(c, desc + 4, mod(c, s_silence));
    st32(c, desc + 8, (ld32(c, d + spu::cores) & 1) != 0 ? 0x1C0000 : 0x1E0000);
    st32(c, desc + 0xC, 0x800);
    const uint32_t done = f + 0x2C; // {SpuTransferIrq, d}
    st32(c, done, mod(c, SpuTransferIrq));
    st32(c, done + 4, d);
    const uint32_t bytes = (ld32(c, d + spu::cores) & 3) == 3 ? 0x40000 : 0x20000;
    call(c, mod(c, TransferStart), desc, bytes, d + spu::effectClear, 0x10, done);
}
