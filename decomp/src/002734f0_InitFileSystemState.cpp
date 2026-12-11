// 0x2734F0 InitFileSystemState(x): resets the state block at 0x7053C8 (+4 = x, the rest 0) and gp - 0x707C, creates
// a semaphore from the parameters at 0x7053B0 (count 1, max 1; 0x321320 CreateSema), keeps its id at gp - 0x7080 and
// marks the block ready (+0xC = 1); returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2734F0, InitFileSystemState, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kState = 0x7053C8u, kSema = 0x7053B0u;
    g.st32(kState, 0);
    g.st32(reg(ctx, 28) - 0x707Cu, 0);
    g.st32(kState + 4u, arg(ctx, 0));
    g.st32(kState + 8u, 0);
    g.st32(kState + 0x14u, 0);
    g.st32(kSema + 8u, 1);
    g.st32(kSema + 4u, 1);
    setReg(ctx, 2, kSema);
    call(rdram, ctx, runtime, 0x321320u, {kSema});
    g.st32(reg(ctx, 28) - 0x7080u, reg(ctx, 2));
    g.st32(kState + 0xCu, 1);
    return ret(ctx, 1);
}
