// 0x1BB4F0 Select_1BB4F0(obj): obj+0x27C's method 0xBC (vtable at +0x258) with the word at obj+0x2B0 + mode*4 (mode
// at +0x2AC); then +0x2DC = a list of the game state *0x338B2C by mode (a jump table at 0x69D5A0: +0x1C, +0x2C, a
// copy by 0x1BE128, +0x4C, unchanged, +0xC); +0x324 = the list's first word and +0x32C = whether it is 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BB4F0, Select_1BB4F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t item = g.ld32(obj + 0x27Cu);
    const uint32_t vt = g.ld32(item + 0x258u);
    const uint32_t fn = g.ld32(vt + 0xBCu);
    setReg(ctx, 6, fn);
    setReg(ctx, 7, item);
    call(rdram, ctx, runtime, fn,
         {item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0xB8u)))),
          g.ld32(obj + (g.ld32(obj + 0x2ACu) << 2) + 0x2B0u)});
    const uint32_t mode = g.ld32(obj + 0x2ACu);
    const uint32_t game = g.ld32(0x338B2Cu);
    setReg(ctx, 4, mode);
    setReg(ctx, 5, game);
    switch (mode < 6u ? mode : 4u)
    {
    case 0: g.st32(obj + 0x2DCu, game + 0x1Cu); break;
    case 1: g.st32(obj + 0x2DCu, game + 0x2Cu); break;
    case 2: call(rdram, ctx, runtime, 0x1BE128u, {obj, game}); break;
    case 3: g.st32(obj + 0x2DCu, game + 0x4Cu); break;
    case 5: g.st32(obj + 0x2DCu, game + 0xCu); break;
    default: break;
    }
    const uint32_t list = g.ld32(obj + 0x2DCu);
    const uint32_t first = g.ld32(list);
    g.st32(obj + 0x324u, first);
    g.st32(obj + 0x32Cu, first == 0 ? 1u : 0u);
    setReg(ctx, 3, first);
    setReg(ctx, 4, first == 0 ? 1u : 0u);
    ret(ctx, list);
}
