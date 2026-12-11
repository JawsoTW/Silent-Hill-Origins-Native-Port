// 0x124420 UpdateState_124420(obj, dt): runs the state machine +0xF54 (func_1269C0 (0x1269C0) picks a first state
// when it is 0). When the next state +0xF58 differs, the old one's exit method (vtable +0x34, slots 0x240 / 0x258 /
// 0x270
// for states 1 / 2 / 3) runs, +0xF54 = +0xF58 and the new one's enter method (0x230 with 1, 0x248, 0x260) runs. Then
// the
// state's update (a switch through the jump table at 0x68BEC0: 0x238, 0x250, 0x268 with dt, 0x278 for state 4).
// func_140A28 (0x140A28)(+0xF6C, (+0x40) + 0x40, dt) when +0xF6C is set. A pending ground fix (+0xEB0 clear, +0xEAC
// set)
// places +0xEAC on the ground at the key +0x210's point (func_101A60 (0x101A60), func_24B670 (0x24B670) with (+0x40)
// +
// 0x10, func_166828 (0x166828) with dt); +0xEB0 ends 0 either way.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x124420, UpdateState_124420, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x70);
    if (g.ld32(obj + 0xF54) == 0)
        call(rdram, ctx, runtime, 0x1269C0u, {obj});
    const uint32_t old = g.ld32(obj + 0xF54);
    if (g.ld32(obj + 0xF58) != old)
    {
        if (old == 1)
        {
            const uint32_t vtableExit1 = g.ld32(obj + 0x34);
            const int32_t deltaExit1 = static_cast<int16_t>(g.ld16(vtableExit1 + 0x240));
            const uint32_t methodExit1 = g.ld32(vtableExit1 + 0x244);
            setReg(ctx, 2, vtableExit1);
            setReg(ctx, 3, methodExit1);
            call(rdram, ctx, runtime, methodExit1, {obj + deltaExit1});
        }
        else if (old == 2)
        {
            const uint32_t vtableExit2 = g.ld32(obj + 0x34);
            const int32_t deltaExit2 = static_cast<int16_t>(g.ld16(vtableExit2 + 0x258));
            const uint32_t methodExit2 = g.ld32(vtableExit2 + 0x25C);
            setReg(ctx, 2, vtableExit2);
            setReg(ctx, 3, methodExit2);
            call(rdram, ctx, runtime, methodExit2, {obj + deltaExit2});
        }
        else if (old == 3)
        {
            const uint32_t vtableExit3 = g.ld32(obj + 0x34);
            const int32_t deltaExit3 = static_cast<int16_t>(g.ld16(vtableExit3 + 0x270));
            const uint32_t methodExit3 = g.ld32(vtableExit3 + 0x274);
            setReg(ctx, 2, vtableExit3);
            setReg(ctx, 3, methodExit3);
            call(rdram, ctx, runtime, methodExit3, {obj + deltaExit3});
        }
        const uint32_t next = g.ld32(obj + 0xF58);
        g.st32(obj + 0xF54, next);
        if (next == 1)
        {
            setReg(ctx, 5, 1);
            const uint32_t vtableEnter1 = g.ld32(obj + 0x34);
            const int32_t deltaEnter1 = static_cast<int16_t>(g.ld16(vtableEnter1 + 0x230));
            const uint32_t methodEnter1 = g.ld32(vtableEnter1 + 0x234);
            setReg(ctx, 2, vtableEnter1);
            setReg(ctx, 3, methodEnter1);
            call(rdram, ctx, runtime, methodEnter1, {obj + deltaEnter1, 1});
        }
        else if (next == 2)
        {
            const uint32_t vtableEnter2 = g.ld32(obj + 0x34);
            const int32_t deltaEnter2 = static_cast<int16_t>(g.ld16(vtableEnter2 + 0x248));
            const uint32_t methodEnter2 = g.ld32(vtableEnter2 + 0x24C);
            setReg(ctx, 2, vtableEnter2);
            setReg(ctx, 3, methodEnter2);
            call(rdram, ctx, runtime, methodEnter2, {obj + deltaEnter2});
        }
        else if (next == 3)
        {
            const uint32_t vtableEnter3 = g.ld32(obj + 0x34);
            const int32_t deltaEnter3 = static_cast<int16_t>(g.ld16(vtableEnter3 + 0x260));
            const uint32_t methodEnter3 = g.ld32(vtableEnter3 + 0x264);
            setReg(ctx, 2, vtableEnter3);
            setReg(ctx, 3, methodEnter3);
            call(rdram, ctx, runtime, methodEnter3, {obj + deltaEnter3});
        }
    }
    switch (g.ld32(obj + 0xF54)) // the jump table at 0x68BEC0
    {
    case 1:
    {
        ctx->f[12] = dt;
        const uint32_t vtableUpdate1 = g.ld32(obj + 0x34);
        const int32_t deltaUpdate1 = static_cast<int16_t>(g.ld16(vtableUpdate1 + 0x238));
        const uint32_t methodUpdate1 = g.ld32(vtableUpdate1 + 0x23C);
        setReg(ctx, 2, vtableUpdate1);
        setReg(ctx, 3, methodUpdate1);
        call(rdram, ctx, runtime, methodUpdate1, {obj + deltaUpdate1});
        break;
    }
    case 2:
    {
        ctx->f[12] = dt;
        const uint32_t vtableUpdate2 = g.ld32(obj + 0x34);
        const int32_t deltaUpdate2 = static_cast<int16_t>(g.ld16(vtableUpdate2 + 0x250));
        const uint32_t methodUpdate2 = g.ld32(vtableUpdate2 + 0x254);
        setReg(ctx, 2, vtableUpdate2);
        setReg(ctx, 3, methodUpdate2);
        call(rdram, ctx, runtime, methodUpdate2, {obj + deltaUpdate2});
        break;
    }
    case 3:
    {
        ctx->f[12] = dt;
        const uint32_t vtableUpdate3 = g.ld32(obj + 0x34);
        const int32_t deltaUpdate3 = static_cast<int16_t>(g.ld16(vtableUpdate3 + 0x268));
        const uint32_t methodUpdate3 = g.ld32(vtableUpdate3 + 0x26C);
        setReg(ctx, 2, vtableUpdate3);
        setReg(ctx, 3, methodUpdate3);
        call(rdram, ctx, runtime, methodUpdate3, {obj + deltaUpdate3});
        break;
    }
    case 4:
    {
        // f12 is not set again here: the method gets what the calls before left
        const uint32_t vtableUpdate4 = g.ld32(obj + 0x34);
        const int32_t deltaUpdate4 = static_cast<int16_t>(g.ld16(vtableUpdate4 + 0x278));
        const uint32_t methodUpdate4 = g.ld32(vtableUpdate4 + 0x27C);
        setReg(ctx, 2, vtableUpdate4);
        setReg(ctx, 3, methodUpdate4);
        call(rdram, ctx, runtime, methodUpdate4, {obj + deltaUpdate4});
        break;
    }
    default:
        break;
    }
    const uint32_t glow = g.ld32(obj + 0xF6C);
    setReg(ctx, 4, glow);
    ctx->f[12] = dt;
    if (glow != 0)
        call(rdram, ctx, runtime, 0x140A28u, {glow, g.ld32(obj + 0x40) + 0x40});
    uint32_t v0 = g.ld32(obj + 0xEB0);
    if (v0 == 0)
    {
        v0 = g.ld32(obj + 0xEAC);
        if (v0 != 0)
        {
            const uint32_t point = frame.at(0);
            const uint32_t key = call(rdram, ctx, runtime, 0x101A60u, {obj, g.ld32(obj + 0x210)});
            call(rdram, ctx, runtime, 0x24B670u, {point, key, g.ld32(obj + 0x40) + 0x10});
            ctx->f[12] = dt;
            call(rdram, ctx, runtime, 0x166828u, {g.ld32(obj + 0xEAC), point});
            g.st32(obj + 0xEB0, 1);
            v0 = 1;
        }
    }
    g.st32(obj + 0xEB0, 0);
    ret(ctx, v0);
}
