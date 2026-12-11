// cdvdstm 0x0050 vSetEventFlag(): sets bit 3 of cdvdman's interrupt event flag (from a thread or an interrupt).
#include "cdvdstm.h"
using namespace cdvdstm;

IOP_DECOMP(cdvdstm, 0x0050, vSetEventFlag)
{
    frame(c, 0x18);
    saveRa(c, 0x10);
    const bool intr = call(c, mod(c, stub::QueryIntrContext)) != 0;
    call(c, mod(c, intr ? stub::iSetEventFlag : stub::SetEventFlag), ld32(c, mod(c, g_cdIntrEvent)), 8);
}
