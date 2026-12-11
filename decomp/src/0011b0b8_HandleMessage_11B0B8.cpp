// 0x11B0B8 HandleMessage_11B0B8(obj, msg): the base handler func_111A68 (0x111A68)(obj, msg); only the
// message obj->+0x60 goes on: func_11A0E8 (0x11A0E8)(obj); the sound +0xA0 goes to func_1FF460 (0x1FF460)(&{sound,
// 0})
// unless it is the "none" sound *0x701A70 or its +0 is 0; with +0x94 set the message {*0x6B4548, 1} is posted
// (func_1FF098 (0x1FF098)(obj + 0x38, &m, 0, &m, 1)); func_11B380 (0x11B380)(obj, the second word of the sound
// request); with +0xF0 set the virtual call +0x34 slot 0x38 gets the matrix +0xA8->+0x40 + 0x10; the 12 bytes at that
// model + 0x40 go to +0xF8 and those at + 0x30 to +0x104; the messages {*0x6B46C8, 0x338324} and {*0x6B46C0,
// 0x338324}
// are posted while +0x8C / +0x90 are 0; last func_1D7588 (0x1D7588) with +0x114, +0x118 when +0x110 is set, else with
// 1.0f, 0.01f
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11B0B8, HandleMessage_11B0B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t req = frame.at(0), m = frame.at(0x10);
    call(rdram, ctx, runtime, 0x111A68u, {obj, msg});
    if (g.ld32(msg) != g.ld32(obj + 0x60))
    {
        ret(ctx, g.ld32(obj + 0x60));
        return;
    }
    call(rdram, ctx, runtime, 0x11A0E8u, {obj});
    const uint32_t sound = g.ld32(obj + 0xA0);
    g.st32(req, sound);
    g.st32(req + 4, 0);
    if (sound != g.ld32(0x701A70u) && g.ld32(sound) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {req});
    if (g.ld32(obj + 0x94) != 0)
    {
        g.st32(m, g.ld32(0x6B4548u));
        g.st32(m + 4, 1);
        call(rdram, ctx, runtime, 0x1FF098u, {obj + 0x38, m, 0, m, 1});
    }
    call(rdram, ctx, runtime, 0x11B380u, {obj, g.ld32(req + 4)});
    if (g.ld32(obj + 0xF0) != 0)
    {
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x38));
        const uint32_t method = g.ld32(vtable + 0x3C);
        setReg(ctx, 3, vtable);
        setReg(ctx, 6, method);
        call(rdram, ctx, runtime, method, {obj + delta, g.ld32(g.ld32(obj + 0xA8) + 0x40) + 0x10});
    }
    const uint32_t model = g.ld32(g.ld32(obj + 0xA8) + 0x40);
    g.stu64(obj + 0xF8, g.ldu64(model + 0x40));
    g.st32(obj + 0x100, g.ld32(model + 0x48));
    const uint32_t model2 = g.ld32(g.ld32(obj + 0xA8) + 0x40);
    g.stu64(obj + 0x104, g.ldu64(model2 + 0x30));
    g.st32(obj + 0x10C, g.ld32(model2 + 0x38));
    setReg(ctx, 4, g.ld32(model2 + 0x38)); // a0 still holds the last word copied
    for (const uint32_t at : {0x8Cu, 0x90u})
    {
        if (g.ld32(obj + at) != 0)
            continue;
        g.st32(m, g.ld32(at == 0x8C ? 0x6B46C8u : 0x6B46C0u));
        g.st32(m + 4, 0x338324u);
        call(rdram, ctx, runtime, 0x1FF098u, {obj + 0x38, m, 0});
    }
    if (g.ld32(obj + 0x110) != 0)
    {
        ctx->f[13] = g.ldf(obj + 0x118);
        ctx->f[12] = g.ldf(obj + 0x114);
    }
    else
    {
        ctx->f[12] = 1.0f;
        ctx->f[13] = 0.01f;
    }
    (static_cast<void>(call(rdram, ctx, runtime, 0x1D7588u)), retVoid(ctx)); // a0-a2 as the calls before left them
}
