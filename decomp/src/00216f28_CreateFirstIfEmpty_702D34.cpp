// 0x216F28 CreateFirstIfEmpty_702D34(p): 0 when the list at 0x702D34 has a first node whose item is set; otherwise
// obj = 0x2023C0(0x29C, 2) (allocate) and 0x214A90(obj, p) (tail).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x216F28, CreateFirstIfEmpty_702D34, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t p = arg(ctx, 0);
    const uint32_t head = ld32(rdram, 0x702D34u);
    const uint32_t first = head != 0 ? ld32(rdram, head) : 0u;
    setReg(ctx, 3, first);
    if (first != 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t obj = call(rdram, ctx, runtime, 0x2023C0u, {0x29Cu, 2u});
    call(rdram, ctx, runtime, 0x214A90u, {obj, p});
    retVoid(ctx);
}
