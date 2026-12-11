// 0x1424B0 Destruct_1424B0(obj, flags): the type words +0x3C = 0x690F60, +0x34 = 0x690F80, +0x44 = 0x690F48;
// the message 0x6F8880 and the handles +0x48, +0x50, +0x58, +0x60 are taken off the list +0x38 (func_1FEC30
// (0x1FEC30)) and the handles reset (func_1FEB08 (0x1FEB08)); the lights and frames are let go (func_25E898
// (0x25E898)(+0xF4, +0x114), func_25E488 (0x25E488)(+0xF0, +0x11C), func_17BA00 (0x17BA00)(*0x33870C, +0xE8),
// func_25E898(+0xF0, +0x118) when +0x108 is set, func_22B5A8 (0x22B5A8)(+0x114 / +0x11C, 0), func_255FC0
// (0x255FC0)(+0xE8,
// 0) and func_2554D0 (0x2554D0) when +0xE8 is set, func_226348 (0x226348)(+0x120 / +0x124), func_2577D0
// (0x2577D0)(+0x114
// / +0x118), func_225210 (0x225210)(+0x11C)); +0x11C = +0x104 = 0; obj leaves the list *0x33847C (linked by +0xEC,
// which
// is rebuilt in reverse order); the handles get func_1FEFB0 (0x1FEFB0)(h, 2) last to first and func_13C210 (0x13C210)
// (obj, flags) finishes; returns what that returns
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1424B0, Destruct_1424B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x690F60u);
    g.st32(obj + 0x34, 0x690F80u);
    g.st32(obj + 0x44, 0x690F48u);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    for (const uint32_t h : {0x48u, 0x50u, 0x58u, 0x60u})
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + h});
    for (const uint32_t h : {0x48u, 0x50u, 0x58u, 0x60u})
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + h});
    call(rdram, ctx, runtime, 0x25E898u, {g.ld32(obj + 0xF4), g.ld32(obj + 0x114)});
    call(rdram, ctx, runtime, 0x25E488u, {g.ld32(obj + 0xF0), g.ld32(obj + 0x11C)});
    call(rdram, ctx, runtime, 0x17BA00u, {g.ld32(0x33870Cu), g.ld32(obj + 0xE8)});
    if (g.ld32(obj + 0x108) != 0)
        call(rdram, ctx, runtime, 0x25E898u, {g.ld32(obj + 0xF0), g.ld32(obj + 0x118)});
    call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(obj + 0x114), 0});
    call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(obj + 0x11C), 0});
    if (g.ld32(obj + 0xE8) != 0)
    {
        call(rdram, ctx, runtime, 0x255FC0u, {g.ld32(obj + 0xE8), 0});
        call(rdram, ctx, runtime, 0x2554D0u, {g.ld32(obj + 0xE8)});
    }
    call(rdram, ctx, runtime, 0x226348u, {g.ld32(obj + 0x120)});
    call(rdram, ctx, runtime, 0x226348u, {g.ld32(obj + 0x124)});
    call(rdram, ctx, runtime, 0x2577D0u, {g.ld32(obj + 0x114)});
    call(rdram, ctx, runtime, 0x2577D0u, {g.ld32(obj + 0x118)});
    call(rdram, ctx, runtime, 0x225210u, {g.ld32(obj + 0x11C)});
    g.st32(obj + 0x11C, 0);
    g.st32(obj + 0x104, 0);
    uint32_t node = g.ld32(0x33847Cu);
    g.st32(0x33847Cu, 0);
    while (node != 0)
    {
        const uint32_t next = g.ld32(node + 0xEC);
        if (node != obj)
        {
            g.st32(node + 0xEC, g.ld32(0x33847Cu));
            g.st32(0x33847Cu, node);
        }
        node = next;
    }
    for (const uint32_t h : {0x60u, 0x58u, 0x50u, 0x48u})
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + h, 2});
    (static_cast<void>(call(rdram, ctx, runtime, 0x13C210u, {obj, flags})), retVoid(ctx));
}
