// 0x14A658 OnMessage_14A658(obj, msg): func_13C2F0 (0x13C2F0)(obj, msg) first; then by the message type: *0x6BEED0
// makes obj the current scene (*0x3384DC = obj, *0x3384D8 = +0x54 or func_139138 (0x139138)(0x3384D8)), sends
// *0x6BEED8
// (obj + 0x44) and, when the saved state 0x6BEEF0 is marked (+0x40), sends *0x6BEEA8 (0x6BEEF0) and clears the mark;
// *0x6BEEA0 with *msg->+4 = -1 answers with the state (the saved copy when marked, else func_13C3F8 (0x13C3F8)) to
// *0x6BEEA8; *0x6BEEE0 (only for the current scene) and +0x5C run func_14AFA8 (0x14AFA8); *0x6F8900 reloads the scene
// (ReloadScene_14A9F0); func_1FF460 (0x1FF460) sends
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14A658, OnMessage_14A658, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0xA0);
    const uint32_t buf = frame.at(0), msg2 = frame.at(0x10), state = frame.at(0x20);
    const uint32_t saved = 0x6BEEF0u, marked = saved + 0x40;
    call(rdram, ctx, runtime, 0x13C2F0u, {obj, msg});
    const uint32_t type = g.ld32(msg);
    if (type == g.ld32(0x6BEED0u))
    {
        g.st32(0x3384DCu, obj);
        if (g.ld32(obj + 0x58) != 0)
            g.st32(0x3384D8u, g.ld32(obj + 0x54));
        else
            call(rdram, ctx, runtime, 0x139138u, {0x3384D8u});
        const uint32_t loaded = g.ld32(0x6BEED8u);
        g.st32(buf + 4, obj + 0x44);
        g.st32(buf, loaded);
        if (loaded != g.ld32(0x701A70u) && g.ld32(loaded) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {buf, loaded});
        if (g.ld32(marked) == 0)
        {
            ret(ctx, 0);
            return;
        }
        const uint32_t shown = g.ld32(0x6BEEA8u);
        if (shown != g.ld32(0x701A70u) && g.ld32(shown) != 0)
        {
            g.st32(msg2, shown);
            g.st32(msg2 + 4, saved);
            call(rdram, ctx, runtime, 0x1FF460u, {msg2, saved});
        }
        g.st32(marked, 0);
        ret(ctx, saved);
        return;
    }
    if (type == g.ld32(0x6BEEA0u))
    {
        const uint32_t asked = g.ld32(msg + 4);
        if (g.ld32(asked) != 0xFFFFFFFFu)
        {
            ret(ctx, asked);
            return;
        }
        if (g.ld32(marked) != 0)
        {
            for (uint32_t i = 0; i < 0x40; i += 4)
                g.st32(state + i, g.ld32(saved + i));
            setReg64(ctx, 6, g.ld64(saved + 0x28)); // left in a2 by the 64-bit copy
            setReg(ctx, 7, saved);
            g.st32(marked, 0);
        }
        else
        {
            call(rdram, ctx, runtime, 0x13C3F8u, {obj, state});
        }
        const uint32_t shown = g.ld32(0x6BEEA8u);
        uint32_t v0 = 0x6C0000u;
        if (shown != g.ld32(0x701A70u))
        {
            v0 = g.ld32(shown);
            if (v0 != 0)
            {
                g.st32(buf, shown);
                g.st32(buf + 4, state);
                v0 = call(rdram, ctx, runtime, 0x1FF460u, {buf, shown});
            }
        }
        ret(ctx, v0);
        return;
    }
    if (type == g.ld32(0x6BEEE0u))
    {
        if (obj != g.ld32(0x3384DCu))
        {
            ret(ctx, 0x340000u);
            return;
        }
        (static_cast<void>(call(rdram, ctx, runtime, 0x14AFA8u, {obj})), retVoid(ctx));
        return;
    }
    if (type == g.ld32(obj + 0x5C))
    {
        (static_cast<void>(call(rdram, ctx, runtime, 0x14AFA8u, {obj})), retVoid(ctx));
        return;
    }
    if (type != g.ld32(0x6F8900u))
    {
        ret(ctx, 0x700000u);
        return;
    }
    (static_cast<void>(call(rdram, ctx, runtime, 0x14A9F0u, {obj})), retVoid(ctx));
}
