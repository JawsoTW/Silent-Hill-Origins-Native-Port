// sio2man 0x081C shutdown (export 2, called when the IOP reboots): takes down the SIO2 interrupt and DMA channels.
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x081C, shutdown)
{
    const uint32_t state = frame(c, 0x20) + 0x10;
    saveRa(c, 0x18);
    call(c, mod(c, stub::GetThreadId)); // result unused
    call(c, mod(c, stub::CpuSuspendIntr), state);
    call(c, mod(c, stub::DisableIntr), IOP_IRQ_SIO2, 0);
    call(c, mod(c, stub::ReleaseIntrHandler), IOP_IRQ_SIO2);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    call(c, mod(c, stub::sceDisableDMAChannel), IOP_DMAC_SIO2in);
    call(c, mod(c, stub::sceDisableDMAChannel), IOP_DMAC_SIO2out);
}
