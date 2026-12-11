// 0x123820 StartAction_123820(obj, motion, noMode, keep, flag): starts obj's motion for its current action entry
// (obj+0x320, the CurEntry98 helpers at 0x1A0808..0x1A08A0). When obj's method +0x1A8 answers under 10, the entry's
// name
// (CurEntry98Sub32_1A0828 (0x1A0828)) is looked up (FindEntry60ByName_101BA0 (0x101BA0)): an entry whose +0x5C is set
// becomes the follow-up motion, else it replaces motion (when found). With a motion the entry's speed goes to +0x1C0,
// its
// flags to +0xC88 / +0xC8C, and by its mode (+0xB54, 0 when noMode is set) it starts with _100A10 (0x100A10, mode 0),
// StartMotion_101D38 (0x101D38, mode 1) or SetField1E0_101D28 (0x101D28, mode 2); a flag bit sends obj to the lock at
// 0x6B4238 (SetField1CAndNotify_108908 (0x108908) / SetField18ClearField28_1088F8 (0x1088F8) with obj's method
// +0x140's
// two floats), and the sound entry for motion (FindEntry_106690 (0x106690) in +0xF84) is started (0x106AD0, 0x106928,
// 0x106930). A follow-up motion, unless keep is set, is started too (SetField1E4_102008 (0x102008),
// PlayAnimation_100E50
// (0x100E50) or SetAnim_101F38 (0x101F38) by the mode), its speed going to +0x1C4.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x123820, StartAction_123820, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), motion = arg(ctx, 1), noMode = arg(ctx, 2), keep = arg(ctx, 3);
    const uint32_t flag = arg(ctx, 4); // t0
    const Frame frame(ctx, 0xC0);
    const uint32_t entry = obj + 0x320;
    uint32_t start = motion, next = 0xFFFFFFFFu;
    g.st32(frame.at(8), keep);
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x1A8));
    const uint32_t method = g.ld32(vtable + 0x1AC);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    call(rdram, ctx, runtime, method, {obj + delta});
    const uint32_t kind = reg(ctx, 2);
    setReg(ctx, 5, kind);
    if (kind < 10)
    {
        const uint32_t name = call(rdram, ctx, runtime, 0x1A0828u, {entry});
        if (name != 0)
        {
            const uint32_t index = call(rdram, ctx, runtime, 0x101BA0u, {obj, name});
            const uint32_t record = g.ld32(obj + 0xD8) + index * 0x60;
            const uint32_t follow = index < g.ld32(obj + 0xE4) ? g.ld32(record + 0x5C) : 0u;
            if (follow != 0)
                next = index;
            else
                start = index != 0xFFFFFFFFu ? index : motion;
        }
    }
    if (start != 0xFFFFFFFFu)
    {
        const uint32_t word = call(rdram, ctx, runtime, 0x1A08A0u, {entry});
        const float time = g.ldf(entry + 0x818);
        call(rdram, ctx, runtime, 0x1A0880u, {entry});
        const float speed = ctx->f[0];
        call(rdram, ctx, runtime, 0x1A0808u, {entry});
        const int32_t mode = noMode != 0 ? 0 : static_cast<int32_t>(g.ld32(entry + 0x834));
        const uint32_t blend = (word == 1 && flag == 0) ? 0u : 1u;
        g.stf(obj + 0x1C0, speed);
        const uint32_t loop = g.ld32(entry + 0x83C) >> 1 & 1;
        g.st32(obj + 0xC88, loop);
        const uint32_t hold = g.ld32(entry + 0x83C) >> 21 & 1;
        const uint32_t chained = next != 0xFFFFFFFFu ? 1u : 0u;
        // the registers each mode's call takes, left as the game leaves them for the others
        setReg(ctx, 5, start);
        setReg(ctx, 6, blend);
        setReg(ctx, 7, loop);
        setReg(ctx, 9, chained);
        setReg(ctx, 10, hold);
        if (mode == 1)
        {
            call(rdram, ctx, runtime, 0x101D38u, {obj, start, blend, loop, 0, chained, hold});
        }
        else if (mode == 0)
        {
            ctx->f[12] = time;
            call(rdram, ctx, runtime, 0x100A10u, {obj, start, blend, loop, 0, chained, hold});
        }
        else if (mode == 2)
        {
            call(rdram, ctx, runtime, 0x101D28u, {obj});
        }
        g.st32(obj + 0xC8C, (g.ld32(entry + 0x83C) >> 9 & 1) ^ 1);
        if (g.ld16(entry + 0x83E) & 1)
        {
            const uint32_t lock = 0x6B4238u;
            const uint32_t state = g.ld32(obj + 0x44);
            if (state == 1)
            {
                call(rdram, ctx, runtime, 0x108908u, {lock, obj});
            }
            else if (state == 2)
            {
                call(rdram, ctx, runtime, 0x1088F8u, {lock, obj});
                const uint32_t vtable2 = g.ld32(obj + 0x34);
                const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0x140));
                const uint32_t method2 = g.ld32(vtable2 + 0x144);
                setReg(ctx, 3, vtable2);
                setReg(ctx, 2, method2);
                call(rdram, ctx, runtime, method2, {obj + delta2, frame.at(0), frame.at(4)});
                ctx->f[0] = g.ldf(frame.at(4));
                g.stf(lock + 0x30, ctx->f[0]);
                g.stf(lock + 0x2C, g.ldf(frame.at(0)));
            }
        }
        const uint32_t sounds = obj + 0xF84;
        const uint32_t found = call(rdram, ctx, runtime, 0x106690u, {sounds, motion});
        ctx->f[12] = speed;
        if (found != 0)
        {
            call(rdram, ctx, runtime, 0x106AD0u, {sounds});
            call(rdram, ctx, runtime, 0x106928u, {sounds, word == 1 ? 0u : 1u});
            call(rdram, ctx, runtime, 0x106930u, {sounds});
        }
    }
    if (next == 0xFFFFFFFFu || g.ld32(frame.at(8)) != 0)
    {
        ret(ctx, g.ld32(frame.at(8)));
        return;
    }
    const uint32_t word2 = call(rdram, ctx, runtime, 0x1A08A0u, {entry});
    call(rdram, ctx, runtime, 0x1A0880u, {entry});
    g.stf(obj + 0x1C4, ctx->f[0]);
    const uint32_t blend2 = (word2 ^ 1) != 0 ? 1u : 0u;
    const uint32_t mode2 = g.ld32(entry + 0x834);
    setReg(ctx, 6, blend2);
    if (mode2 == 2)
    {
        call(rdram, ctx, runtime, 0x102008u, {obj, next, blend2});
    }
    else if (mode2 == 0)
    {
        ctx->f[12] = g.ldf(entry + 0x818);
        call(rdram, ctx, runtime, 0x100E50u, {obj, next, blend2});
    }
    else
    {
        call(rdram, ctx, runtime, 0x101F38u, {obj, next, blend2});
    }
    retVoid(ctx);
}
