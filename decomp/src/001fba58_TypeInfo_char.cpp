// 0x1FBA58 TypeInfo_char(): __tfc, the type_info of 'char' (gcc 2): the first call builds the object at
// 0x5BFA38 {+0 name 0x6A2F90 ("c"), +4 vtable 0x6A3028 (__builtin_type_info)}; returns 0x5BFA38.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FBA58, TypeInfo_char, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t info = 0x5BFA38u;
    setReg(ctx, 4, 0x5C0000u);
    setReg(ctx, 5, info);
    if (ld32(rdram, info) == 0)
    {
        st32(rdram, info + 4u, 0x6A3028u);
        st32(rdram, info, 0x6A2F90u);
        setReg(ctx, 3, 0x6A2F90u);
    }
    ret(ctx, info);
}
