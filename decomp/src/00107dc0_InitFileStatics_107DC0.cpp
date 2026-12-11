// 0x107DC0 InitFileStatics_107DC0(): a static initializer (in the list at 0x688C18; funcs2 starts it 2 words early, a
// dead tail): FileStatics_1079E0(1, 0xFFFF).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x107DC0, InitFileStatics_107DC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1079E0u, {1, 0xFFFF});
    retVoid(ctx);
}
