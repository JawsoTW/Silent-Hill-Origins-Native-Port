// 0x283C08 FreeRecord2C(obj): frees the buffer at obj+0x38 with RwFree when set, then clears the six words
// obj+0x2C..0x40. Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x283C08, FreeRecord2C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0), record = obj + 0x2Cu;
    const uint32_t buffer = g.ld32(record + 0xCu);
    setReg(ctx, 4, buffer);
    setReg(ctx, 3, 0x730000u);
    if (buffer != 0)
    {
        const uint32_t rwFree = g.ld32(rw_engine::kFree);
        setReg(ctx, 2, rwFree);
        call(rdram, ctx, runtime, rwFree);
    }
    g.st32(obj + 0x2Cu, 0);
    g.st32(record + 0x14u, 0);
    g.st32(record + 4u, 0);
    g.st32(record + 8u, 0);
    g.st32(record + 0xCu, 0);
    g.st32(record + 0x10u, 0);
    ret(ctx, 1);
}
