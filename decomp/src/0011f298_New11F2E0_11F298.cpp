// 0x11F298 New11F2E0_11F298(owner): allocates 0x2DC0 bytes (func_2023C0 (0x2023C0)(0x2DC0, 2)),
// constructs it with func_11F2E0 (0x11F2E0)(it, owner) and returns a pointer to its base part (+0x44), or 0
// when that returned 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11F298, New11F2E0_11F298, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x2DC0, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x11F2E0u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x44u)) : 0);
    retVoid(ctx);
}
