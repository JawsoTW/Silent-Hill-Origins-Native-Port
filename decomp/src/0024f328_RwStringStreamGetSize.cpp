// 0x24F328 _rwStringStreamGetSize(string) (RenderWare): the bytes a string takes in a stream: its length (with
// RwEngineInstance stringFuncs.rwstrlen; NULL counts as the empty string at gp-0x7A80) plus the terminator, rounded
// up to 4: (length + 4) & ~3.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x24F328, RwStringStreamGetSize, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10);
    const uint32_t empty = reg(ctx, 28) - 0x7A80u;
    if (reg64(ctx, 4) == 0)
        setReg(ctx, 4, empty);
    setReg(ctx, 5, empty);
    const uint32_t strlenFn = g.ld32(rw_engine::kStrlen);
    setReg(ctx, 2, strlenFn);
    const uint32_t length = call(rdram, ctx, runtime, strlenFn);
    ret(ctx, (length + 4) & ~3u);
}
