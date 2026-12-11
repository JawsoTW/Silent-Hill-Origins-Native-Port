// 0x29B550 StreambufXsgetnUnsigned29B550(sb, data, n): 0x29CE28(sb, data, (int) n), the count it returns zero-extended
// from 32 bits (streambuf::sgetn returning an unsigned size).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29B550, StreambufXsgetnUnsigned29B550, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame frame(ctx, 0x10);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    setReg64(ctx, 6, sext(reg(ctx, 6)));
    call(rdram, ctx, runtime, 0x29CE28u);
    setReg64(ctx, 2, reg64(ctx, 2) & 0xFFFFFFFFull);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31);
}
