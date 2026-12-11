// 0x1F8150 ExtendFloatToDouble(f): __extendsfdf2 (gcc soft-float fp-bit): unpacks f (0x1F7FC8) into {class, sign,
// exponent, fraction} on the stack, then builds the double with 0x1F7E30(class, sign, exponent, fraction << 30)
// (the fraction as a 64-bit register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F8150, ExtendFloatToDouble, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame frame(ctx, 0x30);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t packed = frame.at(0x10), parts = frame.at(0);
    stf(rdram, packed, farg(ctx, 0));
    call(rdram, ctx, runtime, 0x1F7FC8u, {packed, parts});
    const uint32_t fraction = ld32(rdram, parts + 0xCu);
    setReg64(ctx, 7, static_cast<uint64_t>(fraction) << 30);
    call(rdram, ctx, runtime, 0x1F7E30u, {ld32(rdram, parts), ld32(rdram, parts + 4u), ld32(rdram, parts + 8u)});
    retVoid(ctx);
}
