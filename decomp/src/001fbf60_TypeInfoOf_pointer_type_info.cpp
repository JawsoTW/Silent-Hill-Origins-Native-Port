// 0x1FBF60 TypeInfoOf_pointer_type_info(): the type_info of class pointer_type_info (gcc 2 __tf function): the first call (word at 0x735560
// still 0) makes sure the base class's one exists (0x1FB210, type_info) and builds 0x735560 with 0x1FAC18(node, name
// 0x6A30E8, base info 0x6B4150). Returns 0x735560.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FBF60, TypeInfoOf_pointer_type_info, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t info = 0x735560u;
    setReg(ctx, 3, 0x730000u);
    if (ld32(rdram, info) == 0)
    {
        call(rdram, ctx, runtime, 0x1FB210u);
        call(rdram, ctx, runtime, 0x1FAC18u, {info, 0x6A30E8u, 0x6B4150u});
    }
    ret(ctx, info);
}
