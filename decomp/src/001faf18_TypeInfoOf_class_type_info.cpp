// 0x1FAF18 TypeInfoOf_class_type_info(): the type_info of class class_type_info (gcc 2 __tf function): the first call (word at 0x7354B0
// still 0) makes sure the base class's one exists (0x1FB030, user_type_info) and builds 0x7354B0 with 0x1FAC18(node, name
// 0x6A2ED8, base info 0x7354C0). Returns 0x7354B0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FAF18, TypeInfoOf_class_type_info, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t info = 0x7354B0u;
    setReg(ctx, 3, 0x730000u);
    if (ld32(rdram, info) == 0)
    {
        call(rdram, ctx, runtime, 0x1FB030u);
        call(rdram, ctx, runtime, 0x1FAC18u, {info, 0x6A2ED8u, 0x7354C0u});
    }
    ret(ctx, info);
}
