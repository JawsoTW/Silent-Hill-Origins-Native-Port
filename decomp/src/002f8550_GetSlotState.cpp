// 0x2F8550 GetSlotState (i): 0x321B90(0x727AC0, 0x727B40) (cache range), 0x326E90(), copies the 64 bytes at 0x727AC0 to 0x727B40, 0x326EE0()
// (with the last doubleword copied in a0); returns 1 when the word at 0x727B40 + i * 4 is 1, else 3
#include "decomp_d.h"

PS2X_DECOMP(0x2F8550, GetSlotState, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t i = arg(ctx, 0), from = 0x727AC0u, to = 0x727B40u;
    jal(rdram, ctx, runtime, 0x321B90u, {from, from + 0x80});
    jal(rdram, ctx, runtime, 0x326E90u);
    uint64_t last = 0;
    for (uint32_t k = 0; k < 0x40; k += 8)
    {
        last = g.ldu64(from + k);
        g.stu64(to + k, last);
    }
    setReg64(ctx, 4, last);
    setReg(ctx, 5, to);
    setReg(ctx, 6, from);
    jal(rdram, ctx, runtime, 0x326EE0u);
    ret(ctx, g.ld32(to + (i << 2)) == 1 ? 1u : 3u);
}
