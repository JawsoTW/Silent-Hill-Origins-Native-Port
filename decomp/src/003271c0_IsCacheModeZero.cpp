// 0x3271C0 IsCacheModeZero (): with two words in a 0x30-byte stack frame: 0x3213D0(&a) (get), b = a with bits 13-15 set to 1, 0x3213C0(&b)
// (set), 0x3213D0(&b), 0x3213C0(&a) (put a back); returns whether bits 13-15 of b read back as 0
#include "decomp_d.h"

PS2X_DECOMP(0x3271C0, IsCacheModeZero, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t a = frame.at(0), b = frame.at(4);
    jal(rdram, ctx, runtime, 0x3213D0u, {a});
    g.st32(b, (g.ld32(a) & 0xFFFF1FFFu) | 0x2000u);
    jal(rdram, ctx, runtime, 0x3213C0u, {b});
    jal(rdram, ctx, runtime, 0x3213D0u, {b});
    jal(rdram, ctx, runtime, 0x3213C0u, {a});
    ret(ctx, ((g.ld32(b) >> 13) & 7u) == 0 ? 1u : 0u);
}
