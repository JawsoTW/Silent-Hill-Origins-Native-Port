// 0x225C98 EngineInit225C98(memoryFuncs, flags, arenaSize) (RwEngineInit): picks the free-list functions (flag
// bit 0: 0x225578 / 0x2255A0, else 0x24C458 / 0x24C638, into the engine's +0x118 / +0x11C) and sets them up
// (0x24C060(0 or 1)), keeps the arena size (+0x128) and, unless already done (+0x124), opens the engine's parts in
// order (0x24F218, 0x24CA90(memoryFuncs), 0x24E048, 0x225388, 0x2385A0), closing the ones already open in reverse
// (0x24E0E8, 0x24CB30, 0x24F320) when one fails. Gives the last result (non-zero when it all opened), 0 when it had
// been done before.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x225C98, EngineInit225C98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    const uint32_t engine = rw_engine::kGlobals, memoryFuncs = arg(ctx, 0), arena = arg(ctx, 2);
    const bool own = (arg(ctx, 1) & 1u) != 0;
    g.st32(engine + 0x11Cu, own ? 0x2255A0u : 0x24C638u);
    g.st32(engine + 0x118u, own ? 0x225578u : 0x24C458u);
    call(rdram, ctx, runtime, 0x24C060u, {own ? 0u : 1u, engine});
    g.st32(engine + 0x128u, arena);
    if (g.ld32(engine + 0x124u) != 0)
        return ret(ctx, 0);
    uint32_t result = call(rdram, ctx, runtime, 0x24F218u, {});
    if (result == 0)
        return ret(ctx, 0);
    // each part that opened is closed again (newest first) when a later one fails
    if ((result = call(rdram, ctx, runtime, 0x24CA90u, {memoryFuncs})) != 0)
    {
        if ((result = call(rdram, ctx, runtime, 0x24E048u, {})) != 0)
        {
            if ((result = call(rdram, ctx, runtime, 0x225388u, {})) != 0 &&
                (result = call(rdram, ctx, runtime, 0x2385A0u, {})) != 0)
            {
                g.st32(engine + 0x124u, 1);
                return ret(ctx, result);
            }
            call(rdram, ctx, runtime, 0x24E0E8u, {});
        }
        call(rdram, ctx, runtime, 0x24CB30u, {});
    }
    call(rdram, ctx, runtime, 0x24F320u, {});
    return ret(ctx, 0);
}
