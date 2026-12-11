// rwa 0xB1AC SpuTransferIrq(a0, a1, SpuDevice *d): runs 0xB3C4 on the device and, while a transfer is being
// waited for (state 2), signals the device semaphore.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t SpuTransferStep = 0xB3C4;

IOP_DECOMP(rwa, 0xB1AC, SpuTransferIrq)
{
    const uint32_t d = arg(c, 2);
    frame(c, 0x18);
    call(c, mod(c, SpuTransferStep), d);
    if (ld32(c, mod(c, g_transferState)) == 2)
        call(c, mod(c, stub::SignalSema), ld32(c, d + spu::sema));
}
