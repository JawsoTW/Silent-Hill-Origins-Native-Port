// 0x146780 Create_146780(owner): makes a new 0x58-byte object (_2023C0 kind 2) constructed for owner
// (Construct_146A88); returns the object + 4 (its interface), or 0 when it could not. Reached through the addiu at
// 0x1466EC (funcs2 starts it 2 words early, a dead tail).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x146780, Create_146780, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const uint32_t owner = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x58, 2});
    const uint32_t obj = call(rdram, ctx, runtime, 0x146A88u, {memory, owner});
    const uint32_t result = obj != 0 ? obj + 4 : 0;
    setReg(ctx, 3, result);
    ret(ctx, result);
}
