// 0x12A490 UpdatePlayer_12A490(self, f12 = dt): the player's update. The flashlight model +0xC40 (its node +0x54's
// tree:
// root float 0 through SetTreeFloat54_2A9D58, then its +4 gets 1 or 0.1 by the control +0x84's method +0x90); the
// turn on the spot (UpdateTurnOnSpot_129B70) and the body update (UpdatePlayer_121458). With a leash +0x2AA0 above 0,
// a focus (Addr6F8948_1D8030's +0x14) further away than the leash clears +0xC1C / +0xF04, sets +0x2CD8 and steps the
// body (NextStep_1269C0). +0x2C68 sets the body's flag 0x1C8. The distance moved since +0x2A80 goes to +0x2A90.
// Sixteen input flags (on where the input +0x2AA8's +0x50 values pass 0.5, only while +0xC1C is above 0; the first
// copied to the third and fourth while the counter +0x2D88, reset to 3 by the body's +0xC7C, counts down) are set
// by name into +0x360 (GetOrAddNamedSlot1_19FF28) with the other values, plus eight "pressed now" flags (on where
// the flag is off now but was 1 last time) and the control's method +0xE8, then kept at +0x2A24. While the control's
// method +0xB4 says so, the timer +0x2BE8 runs down to 0 and, when it or +0x2BEC lets go, +0xC1C becomes the body's
// +0xBD8 times +0x2BD4 (releasing the handle +0x2D50 through NotifyAndRelease_1FF460). +0x2D20 rebuilds +0x10 from
// its +0x30 scales of the body's right, up and facing. When the state +0x2850 goes from 0 / 1 to 2 / 3, +0x350
// takes the body's position (CallOnMain3_10F1F0) and the handle *0x6B4668 is told it, with the +0x27B4 entry of
// the current level (GetGlobal_1A47B0's +0x474).PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s
// does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x12A490, UpdatePlayer_12A490, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x1E0);
    const uint32_t body = self + 0x40, control = self + 0x84, entries = self + 0x360, state = self + 0x2850;
    const uint32_t flags = frame.at(0x40);
    auto none = [&] { return g.ld32(0x701A70u); }; // the empty handle
    // 12 bytes as the game copies them: a doubleword into register lo, the last word into register hi
    auto copy3 = [&](uint32_t dst, uint32_t src, int lo, int hi) {
        const uint64_t first = g.ldu64(src);
        const uint32_t last = g.ld32(src + 8);
        setReg64(ctx, lo, first);
        setReg(ctx, hi, last);
        g.stu64(dst, first);
        g.st32(dst + 8, last);
    };
    auto lengthSquared = [&](uint32_t v) {
        const float x = g.ldf(v), y = g.ldf(v + 4), z = g.ldf(v + 8);
        return FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z));
    };
    auto scale3 = [&](uint32_t v, float by) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(v + o, FPU_MUL_S(g.ldf(v + o), by));
    };
    auto add3 = [&](uint32_t dst, uint32_t a, uint32_t b) {
        const float x = FPU_ADD_S(g.ldf(a), g.ldf(b)), y = FPU_ADD_S(g.ldf(a + 4), g.ldf(b + 4));
        const float z = FPU_ADD_S(g.ldf(a + 8), g.ldf(b + 8));
        g.stf(dst, x);
        g.stf(dst + 4, y);
        g.stf(dst + 8, z);
        return z;
    };
    // a method (offset, address) at vtable + slot, called on base + offset (base also in a1 unless told not to)
    auto method = [&](uint32_t vtable, uint32_t slot, uint32_t base, bool baseInA1 = true) {
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + slot));
        const uint32_t fn = g.ld32(vtable + slot + 4);
        setReg(ctx, 3, vtable);
        setReg(ctx, 2, fn);
        if (baseInA1)
            setReg(ctx, 5, base);
        return call(rdram, ctx, runtime, fn, {base + delta});
    };
    auto setSlot = [&](uint32_t name, uint32_t value) {
        call(rdram, ctx, runtime, 0x19FF28u, {entries, name, value});
    };

    // the flashlight model
    const uint32_t model = g.ld32(self + 0xC40);
    if (model != 0)
    {
        const uint32_t node = g.ld32(model + 0x54);
        uint32_t tree = 0, root = 0;
        if (node != 0)
        {
            tree = g.ld32(node + 0x10);
            root = g.ld32(tree);
        }
        else
            tree = g.ld32(0x10); // the game reads through the missing node (address 0x10)
        const uint32_t fade = g.ld32(tree + 4);
        if (root != 0)
        {
            ctx->f[12] = 0.0f;
            call(rdram, ctx, runtime, 0x2A9D58u, {root});
        }
        if (fade != 0)
        {
            const bool lit = method(g.ld32(self + 0x88), 0x90, control) != 0;
            ctx->f[12] = lit ? 1.0f : asFloat(0x3DCCCCCDu); // 0.1
            call(rdram, ctx, runtime, 0x2AE0E0u, {fade});
        }
    }

    ctx->f[12] = dt;
    call(rdram, ctx, runtime, 0x129B70u, {self});
    ctx->f[12] = dt;
    call(rdram, ctx, runtime, 0x121458u, {body});
    const uint32_t focus = g.ld32(call(rdram, ctx, runtime, 0x1D8030u, {}) + 0x14);

    // too far from the focus: let go
    if (setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(self + 0x2AA0))) && focus != 0)
    {
        copy3(frame.at(0x10), call(rdram, ctx, runtime, 0x13C330u, {focus}), 3, 5);
        copy3(frame.at(0x20), call(rdram, ctx, runtime, 0x13C330u, {body}), 3, 4);
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(frame.at(0x30) + o, FPU_SUB_S(g.ldf(frame.at(0x10) + o), g.ldf(frame.at(0x20) + o)));
        copy3(frame.at(0), frame.at(0x30), 7, 2);
        const float leash = g.ldf(self + 0x2AA0);
        if (setCC(ctx, FPU_C_LT_S(FPU_MUL_S(leash, leash), lengthSquared(frame.at(0)))))
        {
            g.stf(self + 0xC1C, 0.0f);
            g.st32(self + 0xF04, 0);
            g.st32(self + 0x2CD8, 1);
            setReg(ctx, 2, 1);
            call(rdram, ctx, runtime, 0x1269C0u, {body});
        }
    }
    if (g.ld32(self + 0x2C68) != 0)
    {
        call(rdram, ctx, runtime, 0x1019E0u, {body});
        g.st32(self + 0x2C68, 0);
    }

    // how far the body moved since last time
    const uint32_t position = frame.at(0);
    call(rdram, ctx, runtime, 0x13C308u, {body, position});
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(frame.at(0x20) + o, FPU_SUB_S(g.ldf(position + o), g.ldf(self + 0x2A80 + o)));
    copy3(frame.at(0x10), frame.at(0x20), 5, 6);
    g.stf(self + 0x2A90, FPU_SQRT_S(lengthSquared(frame.at(0x10))));
    copy3(self + 0x2A80, position, 3, 4);

    // the input flags
    g.st32(frame.at(0xE8), control);
    call(rdram, ctx, runtime, 0x3124F4u, {flags, 0, 0x40});
    // the slot names, as the game keeps their addresses on the stack
    static const uint16_t kNameAt[][2] = {
        {0x108, 0x2904}, {0x10C, 0x290C}, {0x110, 0x2914}, {0x114, 0x291C}, {0x118, 0x2924}, {0x11C, 0x292C},
        {0x120, 0x2934}, {0xD8, 0x293C}, {0xDC, 0x2944}, {0xE0, 0x294C}, {0xE4, 0x2954}, {0xEC, 0x295C},
        {0xF0, 0x2964}, {0xF4, 0x296C}, {0xF8, 0x2974}, {0xFC, 0x297C}, {0x100, 0x2984}, {0x104, 0x298C}};
    for (const auto &n : kNameAt)
        g.st32(frame.at(n[0]), self + n[1]);
    if (setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(self + 0xC1C))))
    {
        const uint32_t values = g.ld32(self + 0x2AA8) + 0x50;
        for (uint32_t i = 0; i < 16; ++i)
            g.st32(flags + i * 4, setCC(ctx, FPU_C_LT_S(0.5f, g.ldf(values + i * 4))) ? 1 : 0);
    }
    if (g.ld32(body + 0xC7C) != 0)
        g.st32(self + 0x2D88, 3);
    const int32_t hold = static_cast<int32_t>(g.ld32(self + 0x2D88));
    if (hold > 0)
    {
        g.st32(self + 0x2D88, hold - 1);
        g.st32(flags + 8, g.ld32(flags));
        g.st32(flags + 0xC, g.ld32(flags));
    }

    // the light timer
    setReg(ctx, 6, self + 0x2974);
    setReg(ctx, 7, self + 0x297C);
    if (method(g.ld32(self + 0x88), 0xB0, control) != 0)
    {
        const uint32_t zero = frame.at(0xD0), left = frame.at(0xD4);
        const float t = FPU_SUB_S(g.ldf(self + 0x2BE8), dt);
        g.stf(zero, 0.0f);
        g.stf(left, t);
        g.stf(self + 0x2BE8, g.ldf(setCC(ctx, FPU_C_LT_S(0.0f, t)) ? left : zero));
        const uint32_t busy = focus != 0 ? method(g.ld32(focus + 0x48), 0x80, focus + 0x44) : 0;
        const bool open = g.ld32(self + 0x2BEC) != 0 ||
                          (setCC(ctx, FPU_C_EQ_S(g.ldf(self + 0x2BE8), 0.0f)) && busy == 0);
        if (open)
        {
            if (setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(self + 0xC1C))))
            {
                g.st32(self + 0x2BC4, 0);
                g.stf(self + 0xC1C, FPU_MUL_S(g.ldf(body + 0xBD8), g.ldf(self + 0x2BD4)));
                const uint32_t handle = g.ld32(self + 0x2D50);
                if (handle != none() && g.ld32(handle) != 0)
                {
                    const uint32_t note = frame.at(0x20);
                    g.st32(note, handle);
                    g.st32(note + 4, 0);
                    call(rdram, ctx, runtime, 0x1FF460u, {note});
                }
            }
            g.st32(self + 0x2BEC, 0);
        }
    }

    // everything by name into +0x360
    setSlot(self + 0x29A4, g.ld32(self + 0x2BC4));
    setSlot(self + 0x29AC, g.ld32(self + 0x2BC8));
    g.st32(self + 0x2A70, g.ld32(body + 0x1D8));
    setSlot(self + 0x28FC, g.ld32(flags + 0xC));
    static const uint8_t kHeld[] = {0x08, 0x00, 0x04, 0x28, 0x30, 0x34, 0x2C, 0x10}; // flags for 0x2904..0x293C
    for (uint32_t i = 0; i < 8; ++i)
        setSlot(g.ld32(frame.at(kNameAt[i][0])), g.ld32(flags + kHeld[i]));
    // pressed now: off this time, 1 last time (the flags kept at +0x2A24)
    static const uint8_t kPressed[] = {0x28, 0x0C, 0x08, 0x00, 0x04, 0x30, 0x34, 0x2C}; // for 0x2944..0x297C
    for (uint32_t i = 0; i < 8; ++i)
    {
        const uint32_t now = g.ld32(flags + kPressed[i]);
        setSlot(g.ld32(frame.at(kNameAt[8 + i][0])), now == 0 && g.ld32(self + 0x2A24 + kPressed[i]) == 1);
    }
    setSlot(g.ld32(frame.at(0x100)), 0);
    setReg(ctx, 6, control);
    const uint32_t extra = method(g.ld32(self + 0x88), 0xE8, control, false);
    setSlot(g.ld32(frame.at(0x104)), extra);
    // keep this time's flags (two by two, as the game copies them)
    for (uint32_t half = 0; half < 0x40; half += 0x20)
    {
        static const int kReg[] = {7, 2, 3, 4};
        for (uint32_t i = 0; i < 4; ++i)
        {
            const uint64_t pair = g.ldu64(flags + half + i * 8);
            setReg64(ctx, kReg[i], pair);
            g.stu64(self + 0x2A24 + half + i * 8, pair);
        }
    }
    call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(body + 0x40)});

    // +0x2D20: +0x10 from its scales of the body's right, up and facing
    const uint32_t scales = g.ld32(self + 0x2D20);
    if (scales != 0)
    {
        const uint32_t k = frame.at(0x20), right = frame.at(0x30), up = frame.at(0x80), facing = frame.at(0x90);
        copy3(k, scales + 0x30, 5, 6);
        copy3(right, call(rdram, ctx, runtime, 0x13C350u, {body}), 4, 5);
        scale3(right, g.ldf(k));
        copy3(up, call(rdram, ctx, runtime, 0x13C388u, {body}), 3, 4);
        scale3(up, g.ldf(k + 4));
        copy3(facing, call(rdram, ctx, runtime, 0x13C3C0u, {body}), 7, 3);
        scale3(facing, g.ldf(k + 8));
        add3(frame.at(0xC0), right, up);
        copy3(frame.at(0xB0), frame.at(0xC0), 6, 7);
        ctx->f[0] = add3(frame.at(0xC0), frame.at(0xB0), facing);
        copy3(frame.at(0xA0), frame.at(0xC0), 4, 5);
        copy3(k, frame.at(0xA0), 2, 3);
        copy3(self + 0x10, k, 6, 7);
    }

    // the state: from 0 / 1 into 2 / 3
    const uint32_t now = g.ld32(state);
    const uint32_t before = g.ld32(state + 4);
    g.st32(state + 4, now);
    if (!(before < 2 && now - 2 < 2))
    {
        ret(ctx, now);
        return;
    }
    const uint32_t where = call(rdram, ctx, runtime, 0x13C330u, {body});
    call(rdram, ctx, runtime, 0x10F1F0u, {self + 0x350, g.ld32(self + 0x2D68), where});
    copy3(frame.at(0x80), call(rdram, ctx, runtime, 0x13C330u, {body}), 4, 5);
    copy3(frame.at(0x20), frame.at(0x80), 2, 3);
    const uint32_t level = g.ld32(call(rdram, ctx, runtime, 0x1A47B0u, {}) + 0x474);
    const uint32_t handle = g.ld32(0x6B4668u);
    const float value = g.ldf(self + 0x27B4 + level * 4);
    g.stf(frame.at(0x30), value);
    ctx->f[0] = value;
    if (handle == none())
    {
        ret(ctx, handle);
        return;
    }
    if (g.ld32(handle) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t note = frame.at(0x80);
    g.st32(note, handle);
    g.st32(note + 4, frame.at(0x20));
    call(rdram, ctx, runtime, 0x1FF460u, {note});
    retVoid(ctx);
}
