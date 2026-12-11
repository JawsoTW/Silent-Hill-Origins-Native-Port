// 0x1D8688 InitLists6F8978(): 0x1FE690(list, name, 0x6A18F8) for the lists at 0x6F8978 (name 0x6A18E8), 0x6F8980
// (0x6A1908) and 0x6F8998 (0x6A1928); then 0x2314C0(2, 0x6F89BC) and 0x2314C0(3, 0x6F89C0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D8688, InitLists6F8978, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1FE690u, {0x6F8978u, 0x6A18E8u, 0x6A18F8u});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6F8980u, 0x6A1908u, 0x6A18F8u});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6F8998u, 0x6A1928u, 0x6A18F8u});
    call(rdram, ctx, runtime, 0x2314C0u, {2u, 0x6F89BCu});
    call(rdram, ctx, runtime, 0x2314C0u, {3u, 0x6F89C0u});
    retVoid(ctx);
}
