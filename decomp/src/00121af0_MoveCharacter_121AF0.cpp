// 0x121AF0 MoveCharacter_121AF0(character, f12 = dt): moves a character by its animation and physics. The gravity
// +0xE1C comes from
// the current animation entry's kind (CurEntry98Kind_1A0BA0: kind 1 or kind 2 without +0xE50 gives +0xE14, kind 2
// with +0xE50 gives +0xE18, others 0). The animation's motion (CurEntry98GetVec5C_1A08C0, or Entry98GetVec5C_1A09B8
// for the entry the method +0xE8 names when the animation's flag bit 19 is set) is turned into the world through the
// forward +0xCF0 (from the stick direction +0xCE0, which the method +0x208 can replace while +0xC8C, when +0x44 is 2
// or the turn rate (method +0x218) is over 0.2) and its side (up x forward), scaled by +0xE80 times +0x300 and the
// method +0x198, and falls with the gravity (+0xE20). The velocity +0xE30 times dt is +0xE40 (cleared when the
// method +0x120 says so), plus the pushes of the body (+0x1F0 times its axes +0x2C0.. or GetPart40Vec10/20/30) and
// the knock-back +0xEE0 (+0xED0 growing by +0xEC8 while +0xECC lasts). The new position +0xC50 is the body's
// position plus that move (or the target +0xCB0 once it is closer, while +0xCD0), told to the method +0xA0. With the
// world collision (GetField80_178E58), each wall contact +0x1460.. (+0x14B0 of them) is tested again by a segment
// (QuerySegmentBsp_218558) and dropped when it no longer touches; a downward segment finds the floor height (+0xC54)
// where its normal is steep enough; the move is pushed out of every wall still touching, and the velocity is written
// to the model's node. Ends by telling the animation the turn rate (SetEntryValueByName_1A00B8 with
// +0xD24).PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals
// not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x121AF0, MoveCharacter_121AF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x210);
    const uint32_t anim = self + 0x320, velocity = self + 0xE30, move = self + 0xE40, position = self + 0xC50;
    const uint32_t up = frame.at(0), motion = frame.at(0x10), stick = frame.at(0x20), forward = frame.at(0x30);
    const uint32_t side = frame.at(0x40);
    // 12 bytes as the game copies them: a doubleword into register lo, the last word into register hi
    auto copy3 = [&](uint32_t dst, uint32_t src, int lo, int hi) {
        const uint64_t first = g.ldu64(src);
        const uint32_t last = g.ld32(src + 8);
        setReg64(ctx, lo, first);
        setReg(ctx, hi, last);
        g.stu64(dst, first);
        g.st32(dst + 8, last);
    };
    auto method = [&](uint32_t slot, std::initializer_list<uint32_t> more = {}) {
        const uint32_t vtable = g.ld32(self + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + slot));
        uint32_t a = 5;
        for (const uint32_t v : more)
            setReg(ctx, a++, v);
        return call(rdram, ctx, runtime, g.ld32(vtable + slot + 4), {self + delta});
    };
    auto scale3 = [&](uint32_t v, float by) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(v + o, FPU_MUL_S(g.ldf(v + o), by));
    };
    auto add3 = [&](uint32_t dst, uint32_t a, uint32_t b) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(dst + o, FPU_ADD_S(g.ldf(a + o), g.ldf(b + o)));
    };
    auto sub3 = [&](uint32_t dst, uint32_t a, uint32_t b) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(dst + o, FPU_SUB_S(g.ldf(a + o), g.ldf(b + o)));
    };
    // v scaled to length 1 (left as it is when its length is not above 0), through Dot3_1190B0
    auto normalize = [&](uint32_t v) {
        call(rdram, ctx, runtime, 0x1190B0u, {v, v});
        const float length = FPU_SQRT_S(ctx->f[0]);
        scale3(v, setCC(ctx, FPU_C_LT_S(0.0f, length)) ? FPU_DIV_S(1.0f, length) : length);
    };
    // the side: up x forward
    auto cross = [&] {
        const float ux = g.ldf(up), uy = g.ldf(up + 4), uz = g.ldf(up + 8);
        const float dx = g.ldf(forward), dy = g.ldf(forward + 4), dz = g.ldf(forward + 8);
        g.stf(side + 8, FPU_SUB_S(FPU_MUL_S(ux, dy), FPU_MUL_S(uy, dx)));
        g.stf(side + 4, FPU_SUB_S(FPU_MUL_S(uz, dx), FPU_MUL_S(ux, dz)));
        g.stf(side, FPU_SUB_S(FPU_MUL_S(uy, dz), FPU_MUL_S(uz, dy)));
    };
    auto animFlag19 = [&] { return ((g.ld32(anim + 0x83C) >> 19) & 1) != 0; };
    const uint32_t turnName = self + 0xD24;
    // the end: the turn rate to the animation
    auto finish = [&](float turn) {
        ctx->f[12] = turn;
        call(rdram, ctx, runtime, 0x1A00B8u, {anim, turnName});
        retVoid(ctx);
    };

    g.st32(up, 0);
    g.stf(up + 4, 1.0f);
    g.st32(up + 8, 0);
    // gravity by the kind of animation
    const int32_t kind = static_cast<int32_t>(call(rdram, ctx, runtime, 0x1A0BA0u, {anim}));
    if (kind == 1 || (kind == 2 && g.ld32(self + 0xE50) == 0))
        g.stf(self + 0xE1C, g.ldf(self + 0xE14));
    else if (kind == 2)
        g.stf(self + 0xE1C, g.ldf(self + 0xE18));
    else
        g.st32(self + 0xE1C, 0);

    // the animation's motion
    const uint32_t animAt = frame.at(0x130);
    g.st32(animAt, anim);
    call(rdram, ctx, runtime, 0x1A08C0u, {anim, motion});
    if (animFlag19())
    {
        const uint32_t entry = method(0xE8);
        call(rdram, ctx, runtime, 0x1A09B8u, {g.ld32(animAt), entry, motion});
    }
    g.st32(velocity + 4, 0);
    g.st32(velocity + 8, 0);
    g.st32(velocity, 0);
    method(0x218);
    float turn = ctx->f[0];
    method(0x220);
    const bool steered = g.ld32(self + 0xC8C) != 0;
    copy3(stick, self + 0xCE0, 3, 4);
    if (steered)
        method(0x208, {stick});
    else
        copy3(stick, self + 0xCE0, 7, 8);
    copy3(self + 0xCE0, stick, 4, 5);

    // forward and side
    for (uint32_t o = 0; o < 12; o += 4)
    {
        g.st32(forward + o, 0);
        g.st32(side + o, 0);
    }
    if (g.ld32(self + 0x44) == 2 || setCC(ctx, FPU_C_LT_S(asFloat(0x3E4CCCCDu), FPU_ABS_S(turn)))) // 0.2
    {
        copy3(forward, stick, 8, 2);
        normalize(forward);
    }
    else
        copy3(forward, self + 0xCF0, 6, 7);
    cross();
    normalize(side);
    if (animFlag19())
    {
        method(0x200, {forward});
        g.st32(side + 8, 0);
        g.st32(side + 4, 0);
        g.st32(side, 0);
    }
    copy3(self + 0xCF0, forward, 4, 5);
    g.st32(frame.at(0x134), turnName);
    setReg(ctx, 8, turnName);
    if (g.ld32(self + 0xC00) == 0 || g.ld32(self + 0xCDC) == 0)
    {
        finish(turn);
        return;
    }
    ctx->f[12] = turn; // (as the game leaves it for the end)
    if (setCC(ctx, FPU_C_LT_S(FPU_ABS_S(turn), asFloat(0x3DCCCCCDu)))) // 0.1
        turn = 0.0f;

    // the velocity: the motion through forward, side and up
    const uint32_t f50 = frame.at(0x50), f60 = frame.at(0x60), f70 = frame.at(0x70);
    for (uint32_t o = 0; o < 12; o += 4)
    {
        g.stf(f50 + o, FPU_MUL_S(g.ldf(forward + o), g.ldf(motion + 8)));
        g.stf(f60 + o, FPU_MUL_S(g.ldf(side + o), g.ldf(motion)));
        g.stf(f70 + o, FPU_MUL_S(g.ldf(up + o), g.ldf(motion + 4)));
    }
    float sum[3];
    for (uint32_t i = 0; i < 3; ++i)
        sum[i] = FPU_ADD_S(FPU_ADD_S(g.ldf(f50 + i * 4), g.ldf(f60 + i * 4)), g.ldf(f70 + i * 4));
    g.stf(velocity + 4, sum[1]);
    const float speed = FPU_MUL_S(g.ldf(self + 0xE80), g.ldf(self + 0x300));
    g.stf(velocity + 8, FPU_MUL_S(sum[2], speed));
    g.stf(velocity, FPU_MUL_S(sum[0], speed));
    method(0x198);
    const float factor = ctx->f[0];
    g.stf(velocity, FPU_MUL_S(g.ldf(velocity), factor));
    const float vy = FPU_MUL_S(g.ldf(velocity + 4), factor);
    g.stf(velocity + 4, vy);
    const float gravity = g.ldf(self + 0xE1C);
    if (!setCC(ctx, FPU_C_EQ_S(gravity, 0.0f)))
    {
        const float fall = FPU_ADD_S(g.ldf(self + 0xE20), FPU_MUL_S(gravity, dt));
        g.stf(self + 0xE20, fall);
        g.stf(velocity + 4, FPU_ADD_S(vy, fall));
    }
    if (g.ld32(self + 0xE58) != 0 && setCC(ctx, FPU_C_LT_S(g.ldf(velocity + 4), 0.0f)))
    {
        g.st32(self + 0xE58, 0);
        g.st32(self + 0xE5C, 1);
    }
    copy3(move, velocity, 2, 3);
    scale3(move, dt);
    if (method(0x120) != 0)
    {
        g.st32(move + 8, 0);
        g.st32(move + 4, 0);
        g.st32(move, 0);
    }

    // the body's pushes
    const uint32_t push = frame.at(0x80), ax = frame.at(0x90), ay = frame.at(0xA0), az = frame.at(0xB0);
    const uint32_t body = g.ld32(self + 0x180);
    copy3(push, self + 0x1F0, 6, 7);
    if (g.ld32(body + 0x34) != 0)
    {
        copy3(ax, self + 0x2C0, 3, 4);
        copy3(ay, self + 0x2D0, 7, 8);
        copy3(az, self + 0x2E0, 4, 5);
    }
    else
    {
        call(rdram, ctx, runtime, 0x13C360u, {self, ax});
        call(rdram, ctx, runtime, 0x13C398u, {self, ay});
        call(rdram, ctx, runtime, 0x13C3D0u, {self, az});
    }
    scale3(ax, g.ldf(push));
    scale3(ay, g.ldf(push + 4));
    scale3(az, g.ldf(push + 8));
    add3(move, move, ax);
    add3(move, move, ay);
    add3(move, move, az);
    // the knock-back
    const uint32_t knock = frame.at(0xC0);
    if (setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(self + 0xECC))))
    {
        const float strength = g.ldf(self + 0xED0);
        copy3(knock, self + 0xEE0, 8, 2);
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(knock + o, FPU_MUL_S(FPU_MUL_S(g.ldf(knock + o), strength), dt));
        add3(move, move, knock);
        g.stf(self + 0xED0, FPU_ADD_S(g.ldf(self + 0xED0), FPU_MUL_S(g.ldf(self + 0xEC8), dt)));
        g.stf(self + 0xECC, FPU_SUB_S(g.ldf(self + 0xECC), dt));
    }

    // the new position
    call(rdram, ctx, runtime, 0x13C308u, {self, position});
    add3(position, position, move);
    const uint32_t delta = frame.at(0xD0), now = frame.at(0xE0), f100 = frame.at(0x100), fF0 = frame.at(0xF0);
    if (g.ld32(self + 0xCD0) != 0)
    {
        // stop at the target +0xCB0 once it is closer (on the ground plane) than the new position
        call(rdram, ctx, runtime, 0x13C308u, {self, now});
        sub3(f100, position, now);
        copy3(fF0, f100, 5, 6);
        copy3(knock, fF0, 3, 4);
        sub3(f100, self + 0xCB0, now);
        copy3(fF0, f100, 7, 8);
        copy3(delta, fF0, 4, 5);
        g.stf(delta + 4, 0.0f);
        const float cx = g.ldf(knock), cz = g.ldf(knock + 8), dx = g.ldf(delta), dz = g.ldf(delta + 8);
        const float there = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(cx, cx), 0.0f), FPU_MUL_S(cz, cz));
        const float target = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(dx, dx), 0.0f), FPU_MUL_S(dz, dz));
        g.stf(knock + 4, 0.0f);
        if (setCC(ctx, FPU_C_LT_S(target, there)))
        {
            copy3(position, self + 0xCB0, 8, 2);
            g.st32(self + 0xCD0, 0);
        }
    }
    method(0xA0, {position});
    const uint32_t model = g.ld32(self + 0xC00);
    const uint32_t node = g.ld32(model + 0x54);
    const uint32_t bits = g.ld32(node + 0x24);
    if (bits != 0)
        call(rdram, ctx, runtime, 0x2AD0B8u, {bits, node, 1});
    g.st32(frame.at(0x134), turnName);
    const uint32_t frameRef = g.ld32(g.ld32(g.ld32(g.ld32(self + 0xC00) + 0x54) + 0x10) + 4);
    if (frameRef == 0)
    {
        finish(turn);
        return;
    }

    // the walls (+0x14B0 contacts: normals +0x1460, heights +0x14A0) and the floor, with the world's collision
    const uint32_t contacts = self + 0x1460, heights = self + 0x14A0;
    const uint32_t from = fF0, to = f100, step = frame.at(0x110), hit = knock;
    const uint32_t worldRef = g.ld32(g.ld32(0x33870Cu) + 0xC);
    const uint32_t world = g.ld32(self + 0x1458) != 0 && g.ld32(self + 0xCDC) != 0 && worldRef != 0
                               ? call(rdram, ctx, runtime, 0x178E58u, {worldRef})
                               : 0;
    if (world != 0)
    {
        const uint32_t m = g.ld32(self + 0xC00);
        const float size = m != 0 ? g.ldf(g.ld32(g.ld32(g.ld32(m + 0x54) + 0x10)) + 0x4C) : 0.0f;
        const float reach = FPU_ADD_S(size, asFloat(0x3DA3D70Au)); // + 0.08
        g.st32(frame.at(0x138), step);
        g.st32(frame.at(0x134), turnName);
        copy3(from, self + 0xC40, 8, 3);
        // each wall still touched by a segment from the old position along its normal; the others are dropped
        // (the last one moved into the gap)
        uint32_t heightAt = heights, normalAt = contacts;
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(self + 0x14B0)); ++i, heightAt += 4, normalAt += 0x10)
        {
            const float top = FPU_SUB_S(g.ldf(heightAt), asFloat(0x3D4CCCCDu)); // - 0.05
            const float floor = g.ldf(self + 0xC44);
            g.stf(from + 4, top);
            if (setCC(ctx, FPU_C_LT_S(FPU_SUB_S(top, floor), asFloat(0x3E19999Au)))) // 0.15
                g.stf(from + 4, FPU_ADD_S(floor, asFloat(0x3E19999Au)));
            copy3(to, from, 6, 7);
            const uint32_t out = frame.at(0x120);
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(out + o, FPU_MUL_S(g.ldf(normalAt + o), reach));
            copy3(step, out, 3, 4);
            add3(to, to, step);
            if (call(rdram, ctx, runtime, 0x218558u, {world, from, to, hit}) != 0)
                continue;
            const int32_t last = static_cast<int32_t>(g.ld32(self + 0x14B0)) - 1;
            g.st32(self + 0x14B0, static_cast<uint32_t>(last));
            if (i == last)
                continue;
            copy3(normalAt, contacts + static_cast<uint32_t>(last) * 0x10, 7, 8);
            g.stf(heightAt, g.ldf(heights + static_cast<uint32_t>(last) * 4));
            --i;
            heightAt -= 4;
            normalAt -= 0x10;
        }
        // the floor: a segment from 1 above the floor height to 2 below it, at the new position
        const float above = FPU_ADD_S(g.ldf(self + 0xC44), 1.0f);
        copy3(step, position, 7, 8);
        copy3(to, step, 7, 8);
        g.stf(to + 4, above);
        g.stf(step + 4, FPU_SUB_S(above, 3.0f));
        if (call(rdram, ctx, runtime, 0x218558u, {world, to, step, hit}) == 1 &&
            setCC(ctx, FPU_C_LT_S(asFloat(0x3F19999Au), g.ldf(hit + 0x14)))) // a normal steeper than 0.6
            g.stf(self + 0xC54, g.ldf(hit + 4));
    }

    // out of every wall still touched
    copy3(hit, self + 0xC40, 4, 5);
    copy3(delta, position, 8, 2);
    sub3(delta, delta, hit);
    bool pushed = false;
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(self + 0x14B0)); ++i)
    {
        const uint32_t n = contacts + static_cast<uint32_t>(i) * 0x10;
        const float nx = g.ldf(n), ny = g.ldf(n + 4), nz = g.ldf(n + 8);
        const float into = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(delta), nx), FPU_MUL_S(g.ldf(delta + 4), ny)),
                                     FPU_MUL_S(g.ldf(delta + 8), nz));
        if (!setCC(ctx, FPU_C_LT_S(0.0f, into)))
            continue;
        const float back = FPU_NEG_S(into);
        g.stf(fF0, FPU_MUL_S(nx, back));
        g.stf(fF0 + 8, FPU_MUL_S(nz, back));
        g.stf(fF0 + 4, FPU_MUL_S(ny, back));
        copy3(now, fF0, 6, 7);
        add3(delta, delta, now);
        pushed = true;
    }
    if (pushed)
    {
        add3(fF0, hit, delta);
        copy3(now, fF0, 3, 4);
        copy3(position, now, 7, 8);
    }
    // the velocity this frame, into the model's node
    scale3(delta, FPU_DIV_S(1.0f, dt));
    if (g.ld32(self + 0xE54) != 0 && g.ld32(self + 0x145C) != 0)
        g.stf(delta + 4, FPU_MUL_S(g.ldf(0x338334u), dt));
    const uint32_t nodes = g.ld32(g.ld32(g.ld32(frameRef) + 0x10) + 8);
    copy3(nodes + g.ld32(frameRef + 4) * 32, delta, 4, 5);
    finish(turn);
}
