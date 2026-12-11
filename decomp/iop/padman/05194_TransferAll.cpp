// padman 0x5194 TransferAll(): one vblank's SIO2 work: takes the pad lock, runs each slot that has an active exchange on either port
// (selecting slots 1-3 on the multitaps first), selects slot 0 again and gives the lock back. Returns 1.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x5194, TransferAll)
{
    frame(c, 0x20);
    call(c, mod(c, stub::sio2_pad_transfer_init2));
    st32(c, mod(c, g_transferTick), ld32(c, mod(c, g_transferTick)) + 1);
    for (int32_t slot = 0; slot < 4; ++slot)
    {
        if (ld32(c, tdAt(c, 0, slot) + td::active) != 1 && ld32(c, tdAt(c, 1, slot) + td::active) != 1)
            continue;
        if (slot > 0)
            call(c, mod(c, fn::SelectSlot), slot);
        call(c, mod(c, fn::TransferSlot), slot);
    }
    call(c, mod(c, fn::SelectSlot), 0);
    call(c, mod(c, stub::sio2_transfer_reset2));
    ret(c, 1);
}
