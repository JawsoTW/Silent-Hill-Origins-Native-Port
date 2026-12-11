// 0x1FBBE0 TypeInfo_unsigned_long_long(): __tfUx, the type_info of 'unsigned long long' (gcc 2): the first call builds the object at
// 0x5BFA70 {+0 name 0x6A2FC8 ("Ux"), +4 vtable 0x6A3028 (__builtin_type_info)}; returns 0x5BFA70.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FBBE0, TypeInfo_unsigned_long_long, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t info = 0x5BFA70u;
    setReg(ctx, 4, 0x5C0000u);
    setReg(ctx, 5, info);
    if (ld32(rdram, info) == 0)
    {
        st32(rdram, info + 4u, 0x6A3028u);
        st32(rdram, info, 0x6A2FC8u);
        setReg(ctx, 3, 0x6A2FC8u);
    }
    ret(ctx, info);
}
