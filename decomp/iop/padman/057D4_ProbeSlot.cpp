// padman 0x57D4 ProbeSlot(): asks whether a pad answers in port, slot: with the pad lock taken and both multitaps on that slot,
// sets up the type 0 command on both ports and runs it on this one. Returns 1 when it answered without error.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x57D4, ProbeSlot)
{
    const uint32_t port = arg(c, 0), slot = arg(c, 1);
    frame(c, 0x28);
    uint32_t ok = 0;
    call(c, mod(c, stub::sio2_pad_transfer_init2));
    const uint32_t m = mod(c, g_mtapSlots);
    for (int i = 0; i < 4; ++i)
        st32(c, m + i * 4, static_cast<uint32_t>(-1));
    st32(c, m + 0, slot);
    st32(c, m + 4, slot);
    call(c, mod(c, stub::sio2_mtap_change_slot), m);
    call(c, mod(c, fn::TdSetupProbe), 0, slot, call(c, mod(c, fn::TdMode), 0, slot));
    call(c, mod(c, fn::TdSetupProbe), 1, slot, call(c, mod(c, fn::TdMode), 1, slot));
    if (call(c, mod(c, fn::TransferOne), port, slot) == 1)
        ok = ld32(c, tdAt(c, port, slot) + td::result) == 0 ? 1 : 0;
    for (int i = 0; i < 4; ++i)
        st32(c, m + i * 4, static_cast<uint32_t>(-1));
    st32(c, m + 0, 0);
    st32(c, m + 4, 0);
    call(c, mod(c, stub::sio2_mtap_change_slot), m);
    call(c, mod(c, stub::sio2_transfer_reset2));
    ret(c, ok);
}
