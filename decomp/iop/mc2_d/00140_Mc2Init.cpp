// mc2_d 0x0140 Mc2Init(): sets up the transfer, then for both cards (ports 2 and 3, slot 0): marks it to be checked and
// new, registers its dbcman dep (0 when that fails) and its sio2d entry. Returns 1.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x0140, Mc2Init)
{
    frame(c, 0x28);
    call(c, mod(c, fn::Mc2TransferInit));
    for (uint32_t i = 0; i < 2; ++i)
    {
        const uint32_t k = mod(c, g_cards) + i * card::size;
        st32(c, k + card::port, i + 2);
        st32(c, k + card::slot, 0);
        st32(c, k + card::check, 1);
        st32(c, mod(c, g_flags) + i * 4, 1);
        if (call(c, mod(c, fn::DepRegister), ld32(c, k + card::port), ld32(c, k + card::slot)) == 0)
            return ret(c, 0);
        call(c, mod(c, fn::DevInit), ld32(c, k + card::port), ld32(c, k + card::slot), ld32(c, k + card::thread));
    }
    ret(c, 1);
}
