// 0x1816C8 AdvanceRing_1816C8(s, n): moves a ring buffer on by n. While s->+0 (full) is 0, the first ones go to the
// fill count s->+0x2C (up to 0x28; reaching it sets +0 = 1) and only the rest move the positions. The positions:
// +0x34 = (+0x34 + n) % +0x3C, +0x38 += n, +0x40 += n. Returns the new +0x38.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1816C8, AdvanceRing_1816C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t s = arg(ctx, 0);
    uint64_t n = reg64(ctx, 5);
    if (ld32(rdram, s + 0) == 0)
    {
        const int32_t filled = static_cast<int32_t>(ld32(rdram, s + 0x2C));
        int64_t room = static_cast<int32_t>(0x28 - filled);
        if (static_cast<int64_t>(n) < room)
            room = static_cast<int64_t>(n); // the whole register, as movn copies it
        const int32_t nowFilled = static_cast<int32_t>(static_cast<uint32_t>(filled) + static_cast<uint32_t>(room));
        st32(rdram, s + 0x2C, static_cast<uint32_t>(nowFilled));
        if (nowFilled >= 0x28)
            st32(rdram, s + 0, 1);
        setReg64(ctx, 7, static_cast<uint64_t>(room));
        n = sext(static_cast<uint32_t>(n) - static_cast<uint32_t>(room));
    }
    const int32_t pos = static_cast<int32_t>(ld32(rdram, s + 0x34) + static_cast<uint32_t>(n));
    const int32_t size = static_cast<int32_t>(ld32(rdram, s + 0x3C));
    int32_t wrapped;
    if (size == 0)
    {
        runtime->handleBreak(rdram, ctx); // break 0, 7: divide by zero
        wrapped = pos;                     // hi = the dividend
    }
    else if (size == -1 && pos == INT32_MIN)
        wrapped = 0;
    else
        wrapped = pos % size;
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(wrapped));
    const uint32_t read = ld32(rdram, s + 0x38) + static_cast<uint32_t>(n);
    const uint32_t write = ld32(rdram, s + 0x40) + static_cast<uint32_t>(n);
    st32(rdram, s + 0x38, read);
    st32(rdram, s + 0x40, write);
    st32(rdram, s + 0x34, static_cast<uint32_t>(wrapped));
    setReg(ctx, 6, s);
    ret(ctx, read);
}
