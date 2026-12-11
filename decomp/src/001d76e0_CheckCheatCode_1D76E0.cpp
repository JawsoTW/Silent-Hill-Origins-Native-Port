// 0x1D76E0 CheckCheatCode_1D76E0(): when the pad (handle *0x6CBD10, read with 0x1FF460 into {handle, buttons}) holds
// nothing, 0x1D7550() allows it, option 9 is above 0, option 0x11 is under 1 and 0x180F90() is 0, the newly pressed
// buttons of the second pad handle (*0x6CBDA8; last state at 0x339D88) are matched against the code at 0x339D58
// (position 0x339D84; a wrong button starts over). When the code ends (a 0 entry) option 0x11 is set to 1
// (0x17E440), 0x18DBA8(*0x338B2C, 0x6A1710, 0x6A1710, 0, 0) plays, the handle *0x6B4490 is read and 0x17E668(0xD,
// 1) runs. Handles equal to *0x701A70 or holding 0 are not read. Any failed check resets the position.
// reads a pad handle into {handle, buttons} at buf (0x1FF460) unless it is the "none" handle or holds 0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1D76E0, CheckCheatCode_1D76E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t none = 0x701A70u, step = 0x339D84u, last = 0x339D88u, code = 0x339D58u;
    Frame f(ctx, 0x60);
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x50u), q[0]); g.st64(f.at(0x58u), q[1]); // s0
        g.st64(f.at(0x40u), q[2]); g.st64(f.at(0x48u), q[3]); // s1
        g.st64(f.at(0x30u), reg64(ctx, 31));
    }
    auto readPad = [&](uint32_t buf, uint32_t handle)
    {
        if (handle != g.ld32(none) && g.ld32(handle) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {buf});
    };
    auto reset = [&]()
    {
        g.st32(step, 0);
        ret(ctx, 0x340000u);
    };
    {
        const uint32_t pad = g.ld32(0x6CBD10u);
        setReg(ctx, 4, pad);
        g.st32(f.at(0), pad);
        g.st32(f.at(4u), 0);
        readPad(f.at(0), pad);
    }
    const bool held = g.ld32(f.at(4u)) != 0;
    if (call(rdram, ctx, runtime, 0x1D7550u, {}) == 0)
        return reset();
    call(rdram, ctx, runtime, 0x17E428u, {9});
    ctx->f[1] = 0.0f;
    if (!FPU_C_OLT_S(0.0f, ctx->f[0]))
        return reset();
    call(rdram, ctx, runtime, 0x17E428u, {0x11u});
    ctx->f[1] = 1.0f;
    if (!FPU_C_OLT_S(ctx->f[0], 1.0f))
        return reset();
    if (call(rdram, ctx, runtime, 0x180F90u, {}) != 0 || held)
        return reset();
    {
        const uint32_t pad = g.ld32(0x6CBDA8u);
        g.st32(f.at(0x14u), 0);
        g.st32(f.at(0x10u), pad);
        readPad(f.at(0x10u), pad);
    }
    const uint32_t buttons = g.ld32(f.at(0x14u));
    const uint32_t before = g.ld32(last);
    g.st32(last, buttons);
    const uint32_t pressed = buttons & ~before;
    setReg(ctx, 3, 0x340000u);
    setReg(ctx, 4, pressed);
    if (pressed == 0)
    {
        ret(ctx, ~before);
        return;
    }
    const uint32_t at = g.ld32(step);
    setReg(ctx, 5, at);
    setReg(ctx, 6, 0x340000u);
    setReg(ctx, 7, code);
    setReg(ctx, 3, code + at * 4u);
    if (pressed != g.ld32(code + at * 4u))
    {
        g.st32(step, 0);
        ret(ctx, g.ld32(code + at * 4u));
        return;
    }
    g.st32(step, at + 1u);
    setReg(ctx, 3, code + (at + 1u) * 4u);
    if (g.ld32(code + (at + 1u) * 4u) != 0)
    {
        ret(ctx, g.ld32(code + (at + 1u) * 4u));
        return;
    }
    ctx->f[12] = 1.0f;
    call(rdram, ctx, runtime, 0x17E440u, {0x11u});
    call(rdram, ctx, runtime, 0x18DBA8u, {g.ld32(0x338B2Cu), 0x6A1710u, 0x6A1710u, 0, 0});
    {
        const uint32_t pad = g.ld32(0x6B4490u);
        if (pad != g.ld32(none) && g.ld32(pad) != 0)
        {
            g.st32(f.at(0x20u), pad);
            g.st32(f.at(0x24u), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {f.at(0x20u)});
        }
    }
    (static_cast<void>(call(rdram, ctx, runtime, 0x17E668u, {0xDu, 1})), retVoid(ctx));
}
