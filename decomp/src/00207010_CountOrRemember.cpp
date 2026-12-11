// 0x207010 CountOrRemember(value, counter): when *counter is 0, value is kept in the word at 0x5C0298 and 0 is
// returned; otherwise *counter goes up by 1 and value is returned.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x207010, CountOrRemember, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t value = arg(ctx, 0), counter = arg(ctx, 1);
    const uint32_t count = ld32(rdram, counter);
    if (count == 0)
    {
        st32(rdram, 0x5C0298u, value);
        setReg(ctx, 3, 0x5C0000u);
        ret(ctx, 0);
        return;
    }
    st32(rdram, counter, count + 1u);
    setReg(ctx, 3, count + 1u);
    ret(ctx, value);
}
