// cdvdstm 0x1374 DevInit(device): the device's init: creates devctl's semaphore (attr 1, count 1 of 1). Returns 0.
#include "cdvdstm.h"
using namespace cdvdstm;

IOP_DECOMP(cdvdstm, 0x1374, DevInit)
{
    const uint32_t f = frame(c, 0x28);
    saveRa(c, 0x20);
    const uint32_t param = f + 0x10;
    st32(c, param + 0x0, 1);   // attr
    st32(c, param + 0x8, 1);   // initial
    st32(c, param + 0xC, 1);   // max
    st32(c, param + 0x4, 0);   // option
    st32(c, mod(c, g_sema), call(c, mod(c, stub::CreateSema), param));
    ret(c, 0);
}
