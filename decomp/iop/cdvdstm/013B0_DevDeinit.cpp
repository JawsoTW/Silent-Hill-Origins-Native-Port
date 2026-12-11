// cdvdstm 0x13B0 DevDeinit(device): the device's deinit: releases and deletes devctl's semaphore. Returns 0.
#include "cdvdstm.h"
using namespace cdvdstm;

IOP_DECOMP(cdvdstm, 0x13B0, DevDeinit)
{
    frame(c, 0x18);
    saveRa(c, 0x10);
    call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_sema)));
    call(c, mod(c, stub::DeleteSema), ld32(c, mod(c, g_sema)));
    ret(c, 0);
}
