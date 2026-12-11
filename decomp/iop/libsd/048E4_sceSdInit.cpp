// libsd 0x48E4 sceSdInit(flags): initialises the SPU2 and the driver. flags & 0xF == 0 is a full (cold) init,
// which also resets the SPU2 and its effect settings. Sets the bus timing, the driver state, the registers and the
// cores, then enables and hooks the DMA 4 / DMA 7 interrupts (TransIntrHandler, with &g_transIntrData[ch]) and the
// SPU2 interrupt (Spu2IntrHandler). Returns InitDriverState's result (0 or -301).
#include "libsd.h"
#include <initializer_list>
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
