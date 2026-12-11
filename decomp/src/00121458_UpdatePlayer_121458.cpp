// 0x121458 UpdatePlayer_121458(obj, f12 = dt): the player's update for a frame. When Link_127638 says so the
// sound handle *0x6B4600 is let go (NotifyAndRelease_1FF460, unless it is *0x701A70 or empty); +0x14B4 counts down to
// AimAtPart_1272E0; the timer +0xBC4 counts down by dt and at 0 calls method 0x2A0 (with +0xBC0). The links are
// pulled
// (StretchLinks_104738 and ApplyGroupMask_104498 on +0xC70, with the animation's +0xB58 when method 0x48 of the +0x44
// part says so). The animation values at +0x320 get the floats (GetFloatOf198_102530, GetFloat4Of19C_102540,
// GetCurrentFloatC_102578, the old ones kept 4 later), +0xB B4 = +0x1A4 is not -1, the named slots
// (GetOrAddNamedSlot1/2
// _19FF28/_19FFF0, SetEntryValueByName_1A00B8 with the names at +0xD1C .. +0xDBC and the values at +0xDD4 .. +0xDEC,
// +0xBDC, +0xD14; +0xDE0 .. +0xDE8 cleared after). Then Reset_125FA0 (with +0xC9C) or _121AF0 moves it; the facing
// +0xD00 goes through method 0x208 (with +0xC8C or +0xE64) and TakeResult_126878, which when it takes it also sets
// +0xCF0 and +0xCE0 and for each of the +0x25C sound ids at +0x21C turns a playing one (2, GetCurrentSlotByte_165730
// of
// *0x338668) to stopping (OrHalf34_165878). The facing is normalised (Dot3_1190B0 and the square root; zero stays
// zero) into GetPart30_13C3C0 and +0xD00, with its side (0, 1, 0) x facing into GetPart10_13C350. If +0x180's +0x34
// the
// frame +0x40 is turned about (0, 1, 0) by +0x2B0 (MatrixRotate24B8C8_24B8C8, LinkIntoList731084_2264B8) and its
// position copied to +0xCF0, +0xCE0 and +0xD00; else with +0x30 method 0x38 gets the +0x40 part's matrix
// (GetPart40Matrix10_13C3F8) moved by +0x200; else the frame's flags are cleared (ClearFlags20003_24B650). Last more
// named slots (+0x1C8 and +0x1CC are 0, +0x1D8, +0x1DC, +0xC80, +0xC84, +0xDDC; the animation's +0x810 and the two
// floats again), HitPart_1229B8 and the effect at +0xF84 (StepEffect_106178 with dt).PS2RECOMP-QUIRK: the compares
// follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x121458, UpdatePlayer_121458, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x170);
    const uint32_t up = frame.at(0), facing = frame.at(0x10), side = frame.at(0x20), axis = frame.at(0x30);
    const uint32_t offset = frame.at(0x40), part = frame.at(0x50);
    const uint32_t anim = obj + 0x320;
    // a method of obj's vtable at +0x34
    auto method = [&](uint32_t slot) {
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + slot));
        return call(rdram, ctx, runtime, g.ld32(vtable + slot + 4), {obj + delta});
    };
    auto copy3 = [&](uint32_t dst, uint32_t src) {
        g.stu64(dst, g.ldu64(src));
        g.st32(dst + 8, g.ld32(src + 8));
    };
    auto slot1 = [&](uint32_t name, uint32_t value) { call(rdram, ctx, runtime, 0x19FF28u, {anim, name, value}); };
    auto slot2 = [&](uint32_t name, uint32_t value) { call(rdram, ctx, runtime, 0x19FFF0u, {anim, name, value}); };
    auto setValue = [&](uint32_t name, float value) {
        ctx->f[12] = value;
        call(rdram, ctx, runtime, 0x1A00B8u, {anim, name});
    };

    // let go of the sound handle
    bool a1IsHandle = false; // a1 still holds it at method 0x2A0
    uint32_t handle = 0;
    if (call(rdram, ctx, runtime, 0x127638u, {obj}) != 0)
    {
        handle = g.ld32(0x6B4600u);
        a1IsHandle = true;
        if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        {
            g.st32(frame.at(0), handle);
            g.st32(frame.at(4), obj);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
            a1IsHandle = false;
        }
    }
    const uint32_t aimWait = g.ld32(obj + 0x14B4);
    if (aimWait != 0)
    {
        g.st32(obj + 0x14B4, aimWait - 1);
        call(rdram, ctx, runtime, 0x1272E0u, {obj});
        a1IsHandle = false;
    }
    // the timer: at 0, method 0x2A0
    const float timer = g.ldf(obj + 0xBC4);
    if (setCC(ctx, FPU_C_LT_S(0.0f, timer)))
    {
        const float left = FPU_SUB_S(timer, dt);
        g.stf(obj + 0xBC4, left);
        if (setCC(ctx, FPU_C_LE_S(left, 0.0f)))
        {
            g.stf(obj + 0xBC4, 0.0f);
            if (a1IsHandle)
                setReg(ctx, 5, handle);
            ctx->f[12] = g.ldf(obj + 0xBC0);
            method(0x2A0);
        }
    }
    g.st32(up + 0, 0);
    g.stf(up + 4, 1.0f);
    g.st32(up + 8, 0);

    // pull the links
    if (g.ld32(obj + 0xC70) != 0)
        call(rdram, ctx, runtime, 0x104738u, {g.ld32(obj + 0xC70)});
    const uint32_t sub = obj + 0x44, subVtable = g.ld32(sub + 4);
    setReg(ctx, 5, sub); // a1
    const uint32_t useMask = call(rdram, ctx, runtime, g.ld32(subVtable + 0x4C),
                                  {sub + static_cast<int16_t>(g.ld16(subVtable + 0x48))});
    const uint32_t mask = useMask != 0 ? g.ld32(anim + 0x838) : 0u;
    if (g.ld32(obj + 0xC70) != 0)
        call(rdram, ctx, runtime, 0x104498u, {g.ld32(obj + 0xC70), mask});

    // the animation's values
    call(rdram, ctx, runtime, 0x102530u, {obj});
    g.stf(anim + 0x820, g.ldf(anim + 0x81C));
    g.stf(anim + 0x81C, ctx->f[0]);
    call(rdram, ctx, runtime, 0x102540u, {obj});
    g.stf(anim + 0x82C, g.ldf(anim + 0x828));
    g.stf(anim + 0x828, ctx->f[0]);
    g.st32(anim + 0x894, g.ld32(obj + 0x1A4) != 0xFFFFFFFFu ? 1u : 0u);
    call(rdram, ctx, runtime, 0x102578u, {obj});
    g.stf(anim + 0x824, ctx->f[0]);
    slot1(obj + 0xD94, g.ld32(obj + 0xDE0));
    slot1(obj + 0xD9C, g.ld32(obj + 0xDE4));
    slot1(obj + 0xDA4, g.ld32(obj + 0xDE8));
    slot2(obj + 0xDAC, g.ld32(obj + 0xDD4));
    slot1(obj + 0xDB4, g.ld32(obj + 0xDEC));
    setValue(obj + 0xD1C, g.ldf(obj + 0xBDC));
    setValue(obj + 0xDBC, g.ldf(obj + 0xD14));
    g.st32(obj + 0xDE0, 0);
    g.st32(obj + 0xDE4, 0);
    g.st32(obj + 0xDE8, 0);

    // move
    ctx->f[12] = dt;
    call(rdram, ctx, runtime, g.ld32(obj + 0xC9C) != 0 ? 0x125FA0u : 0x121AF0u, {obj});
    copy3(facing, obj + 0xD00);
    if (g.ld32(obj + 0xC8C) != 0 || g.ld32(obj + 0xE64) != 0)
    {
        setReg(ctx, 5, facing); // a1
        method(0x208);
    }
    if (call(rdram, ctx, runtime, 0x126878u, {obj, facing}) != 0)
    {
        copy3(obj + 0xCF0, facing);
        copy3(obj + 0xCE0, facing);
        copy3(obj + 0xD00, facing);
        // its sounds that are playing start stopping
        for (uint32_t i = 0; i < g.ld32(obj + 0x25C); ++i)
        {
            const uint32_t id = g.ld32(obj + 0x21C + 4 * i);
            if (call(rdram, ctx, runtime, 0x165730u, {g.ld32(0x338668u), id}) == 2)
                call(rdram, ctx, runtime, 0x165878u, {g.ld32(0x338668u), id, 2u});
        }
    }

    // the facing, normalised (a zero one stays zero), and its side
    call(rdram, ctx, runtime, 0x1190B0u, {facing, facing});
    const float length = FPU_SQRT_S(ctx->f[0]);
    float scale = length;
    if (setCC(ctx, FPU_C_LT_S(0.0f, length)))
        scale = FPU_DIV_S(1.0f, length);
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(facing + o, FPU_MUL_S(g.ldf(facing + o), scale));
    const float ux = g.ldf(up + 0), uy = g.ldf(up + 4), uz = g.ldf(up + 8);
    const float fx = g.ldf(facing + 0), fy = g.ldf(facing + 4), fz = g.ldf(facing + 8);
    g.stf(side + 8, FPU_SUB_S(FPU_MUL_S(ux, fy), FPU_MUL_S(uy, fx)));
    g.stf(side + 4, FPU_SUB_S(FPU_MUL_S(uz, fx), FPU_MUL_S(ux, fz)));
    g.stf(side + 0, FPU_SUB_S(FPU_MUL_S(uy, fz), FPU_MUL_S(uz, fy)));
    copy3(call(rdram, ctx, runtime, 0x13C3C0u, {obj}), facing);
    copy3(call(rdram, ctx, runtime, 0x13C350u, {obj}), side);
    copy3(obj + 0xD00, facing);

    const uint32_t mode = g.ld32(obj + 0x180);
    if (g.ld32(mode + 0x34) != 0)
    {
        // turn the frame about (0, 1, 0)
        const uint32_t frameAt = g.ld32(obj + 0x40);
        g.st32(axis + 0, 0);
        g.stf(axis + 4, 1.0f);
        g.st32(axis + 8, 0);
        ctx->f[12] = g.ldf(obj + 0x2B0);
        call(rdram, ctx, runtime, 0x24B8C8u, {frameAt + 0x10, axis, 1u});
        call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(obj + 0x40)});
        copy3(obj + 0xCF0, frameAt + 0x30);
        copy3(obj + 0xCE0, frameAt + 0x30);
        copy3(obj + 0xD00, frameAt + 0x30);
    }
    else if (g.ld32(mode + 0x30) != 0)
    {
        copy3(offset, obj + 0x200);
        setReg(ctx, 6, g.ld32(obj + 0x208)); // a2, a3: left from the copies
        setReg(ctx, 7, g.ld32(side + 8));
        call(rdram, ctx, runtime, 0x13C3F8u, {obj, part});
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(part + 0x30 + o, FPU_ADD_S(g.ldf(part + 0x30 + o), g.ldf(offset + o)));
        setReg(ctx, 5, part); // a1
        method(0x38);
    }
    else
    {
        call(rdram, ctx, runtime, 0x24B650u, {g.ld32(obj + 0x40) + 0x10});
    }

    // more named slots
    slot1(obj + 0xD2C, g.ld32(obj + 0x1C8) == 0 ? 1u : 0u);
    slot1(obj + 0xD34, g.ld32(obj + 0x1CC) == 0 ? 1u : 0u);
    slot1(obj + 0xD3C, g.ld32(obj + 0x1D8));
    slot1(obj + 0xD44, g.ld32(obj + 0x1DC));
    setValue(obj + 0xD4C, g.ldf(anim + 0x810));
    call(rdram, ctx, runtime, 0x102530u, {obj});
    setValue(obj + 0xD54, ctx->f[0]);
    call(rdram, ctx, runtime, 0x102540u, {obj});
    setValue(obj + 0xD5C, ctx->f[0]);
    slot1(obj + 0xD64, g.ld32(obj + 0xC80));
    slot1(obj + 0xD6C, g.ld32(obj + 0xC84));
    slot2(obj + 0xD8C, g.ld32(obj + 0xDDC));
    call(rdram, ctx, runtime, 0x1229B8u, {obj});
    ctx->f[12] = dt;
    call(rdram, ctx, runtime, 0x106178u, {obj + 0xF84});
    retVoid(ctx);
}
