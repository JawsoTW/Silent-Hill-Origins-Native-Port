// 0x1FB740 IsPointerTypeMatch(obj): 0 for no obj; otherwise, with info = word obj+4 {+0 delta (int16), +4 name}:
// 1 when 0x1FB858(word info+4, 0x1FBF60, 1, obj + delta, 0x1FB210, obj) is non-zero, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FB740, IsPointerTypeMatch, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 3, obj);
    if (obj == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t info = ld32(rdram, obj + 4u);
    const int16_t delta = static_cast<int16_t>(ld16(rdram, info));
    const uint32_t result = call(rdram, ctx, runtime, 0x1FB858u,
                                 {ld32(rdram, info + 4u), 0x1FBF60u, 1u, obj + static_cast<uint32_t>(static_cast<int32_t>(delta)),
                                  0x1FB210u, obj});
    ret(ctx, result != 0 ? 1u : 0u);
}
