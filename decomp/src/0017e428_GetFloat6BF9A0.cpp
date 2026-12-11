// 0x17E428 GetFloat6BF9A0(i): float i of the table at 0x6BF9A0 (in f0). SetFloat6BF9A0 (0x17E440) writes it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17E428, GetFloat6BF9A0, ps2x_decomp::Leaf | ps2x_decomp::Void) // Void: the result is in f0
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    fret(ctx, g.ldf(0x6BF9A0u + arg(ctx, 0) * 4));
}
