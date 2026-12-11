// 0x136D78 GetKind2_136D78(): a method that answers 2 (funcs2 starts it 2 words early, a dead tail).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x136D78, GetKind2_136D78, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 2);
}
