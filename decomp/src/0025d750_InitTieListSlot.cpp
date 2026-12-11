// 0x25D750 InitTieListSlot(object): in the object's plugin data (at the offset in gp-0x7A00) clears +0 and sets +4
// to the word at +8 of the tie module (RwEngineInstance + the offset in 0x6B3FE8). Returns object.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x25D750, InitTieListSlot, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t object = reg64(ctx, 4);
    const uint32_t data = static_cast<uint32_t>(object) + g.ld32(reg(ctx, 28) - 0x7A00u);
    g.st32(data, 0);
    const uint32_t module = g.ld32(0x6B3FE8u) + rw_engine::kGlobals;
    const uint32_t value = g.ld32(module + 8u);
    g.st32(data + 4u, value);
    setReg(ctx, 4, data);
    setReg(ctx, 6, rw_engine::kGlobals);
    setReg(ctx, 3, module);
    setReg(ctx, 5, value);
    setReg64(ctx, 2, object);
    ctx->pc = reg(ctx, 31);
}
