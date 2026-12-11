// 0x267748 PointerArrayCreate(array, capacity): an array of 0x14-byte entries; capacity 0 means 9. array->data (+0)
// = RwMalloc(capacity * 0x14, hint 0x01040131), capacity at +8, count (+4) and +0xC cleared. No check that the
// allocation worked, as in the game. Returns array.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x267748, PointerArrayCreate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint64_t array = reg64(ctx, 4);
    const uint64_t capacity = reg64(ctx, 5) != 0 ? reg64(ctx, 5) : 9; // movn on the whole register
    const uint32_t rwMalloc = g.ld32(rw_engine::kMalloc);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, rwMalloc);
    const uint32_t data = call(rdram, ctx, runtime, rwMalloc, {static_cast<uint32_t>(capacity) * 0x14u, 0x01040131u});
    const uint32_t a = static_cast<uint32_t>(array);
    g.st32(a, data);
    g.st32(a + 8u, static_cast<uint32_t>(capacity));
    g.st32(a + 4u, 0);
    g.st32(a + 0xCu, 0);
    setReg64(ctx, 2, array);
    ctx->pc = reg(ctx, 31);
}
