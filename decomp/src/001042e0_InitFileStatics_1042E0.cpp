// 0x1042E0 InitFileStatics_1042E0(): a static initializer (in the list at 0x688C0C; funcs2 starts it 6 words early,
// dead tails): FileStatics_104148(1, 0xFFFF).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1042E0, InitFileStatics_1042E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x104148u, {1, 0xFFFF});
    retVoid(ctx);
}
