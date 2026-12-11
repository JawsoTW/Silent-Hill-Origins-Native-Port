// 0x1D1018 Startup4_1D1018(...): 0x1F4920(...), 0x17E458(), 0x17F510(), then 0x1CF978(0, 0).
#include "ps2x_decomp.h"
#include <cstdlib>

// port 5544: Level Select's story switches, items and chosen area, handed over one step at a time (ps2_runtime.cpp)
bool ps2xLevelSelectStep5544(PS2Runtime *rt, uint8_t *rdram, R5900Context *ctx, uint32_t back, uint32_t args[5]);

PS2X_DECOMP(0x1D1018, Startup4_1D1018, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1F4920u);
    call(rdram, ctx, runtime, 0x17E458u);
    call(rdram, ctx, runtime, 0x17F510u);
    // port 5544: LEVEL SELECT. The recompiled code had each starting item given by sending this call to the item
    // maker with its return inside this function (0x1D1038); hand-written code has no such point, so the items are
    // asked for here, one real call each (an item may load from the disc and wait), then the area's zone and entrance
    // come back in a0 / a1 for the game's own call. Level Select off: a0 / a1 stay 0, as the game has it.
    // PS2X_5544_OFF=1: as before (0x1CF978(0, 0) only, the PC fix then can't give items).
    static const bool s_off5544 = [] { const char *e = std::getenv("PS2X_5544_OFF"); return e && e[0] == '1'; }();
    setReg(ctx, 4, 0u);
    setReg(ctx, 5, 0u);
    if (!s_off5544)
    {
        uint32_t item[5] = {};
        while (ps2xLevelSelectStep5544(runtime, rdram, ctx, 0x1D1044u, item))
        {
            call(rdram, ctx, runtime, 0x18DBA8u, {item[0], item[1], item[2], item[3], item[4]}); // GiveItem_18DBA8
            setReg(ctx, 4, 0u);
            setReg(ctx, 5, 0u);
        }
    }
    call(rdram, ctx, runtime, 0x1CF978u, {reg(ctx, 4), reg(ctx, 5)});
    retVoid(ctx);
}
