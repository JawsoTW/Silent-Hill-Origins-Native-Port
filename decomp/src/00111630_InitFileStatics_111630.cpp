// 0x111630 InitFileStatics_111630(): a static initializer (in the list at 0x688C3C; funcs2 starts it 2 words early, a
// dead tail): FileStatics_1111D0(1, 0xFFFF).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x111630, InitFileStatics_111630, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1111D0u, {1, 0xFFFF});
    retVoid(ctx);
}
