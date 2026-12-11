// 0x1FB0E8 TypeInfoOf_bad_typeid(): the type_info of class bad_typeid (gcc 2 __tf function): the first call (word at 0x7354E0
// still 0) makes sure the base class's one exists (0x1F9B08, exception) and builds 0x7354E0 with 0x1FAC18(node, name
// 0x6A2F20, base info 0x6B4148). Returns 0x7354E0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FB0E8, TypeInfoOf_bad_typeid, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t info = 0x7354E0u;
    setReg(ctx, 3, 0x730000u);
    if (ld32(rdram, info) == 0)
    {
        call(rdram, ctx, runtime, 0x1F9B08u);
        call(rdram, ctx, runtime, 0x1FAC18u, {info, 0x6A2F20u, 0x6B4148u});
    }
    ret(ctx, info);
}
