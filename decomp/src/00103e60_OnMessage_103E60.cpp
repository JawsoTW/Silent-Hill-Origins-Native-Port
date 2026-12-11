// 0x103E60 OnMessage_103E60(obj, msg): after the base handler CallThenOnPart4C_13BA18 (0x13BA18) the message
// id (*msg) picks what the animated effect does (its level is +0x4C, its children +0xC4, ForEachChild_13BBC0
// (0x13BBC0)):
// the update id 0x6F8880 refreshes the bounds (UpdateBounds_107F58 (0x107F58)(+0xD8) when the sender's +0x18 is set)
// and,
// with +0x100, shows the effect again (as +0xF4 does) when the level's field 0x18 (GetField18_107C38 (0x107C38)) has
// gone
// to 0 and differs from +0x114. +0xDC (and 0x6CBCF0 naming this object, +0xFC, StrEqualNoCase_1971A0 (0x1971A0))
// hides it
// (with +0x100) and resets the level (Reset_107C40 (0x107C40)); +0xE4 (and 0x6CBCF8 naming it) starts it: with +0x10C
// the
// level's field 0x14 = 2 (SetField14_107C30 (0x107C30)) and +0x80 = 1, stopping there when +0x110 is set; otherwise
// shown
// (with +0x100) and updated (Update_107D20 (0x107D20)). +0xEC hides it. Showing and hiding go through the level's
// clump
// (GetField20_107B60 (0x107B60), func_1DE5A0 (0x1DE5A0) / func_1DE578 (0x1DE578)) and the children (flag 0 / 1).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x103E60, OnMessage_103E60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    call(rdram, ctx, runtime, 0x13BA18u, {obj, msg});
    const uint32_t id = g.ld32(msg);
    const uint32_t level = obj + 0x4C;
    // show (0) or hide (1): the clump, then the children; returns what the game leaves in v0
    auto showHide = [&](uint32_t hide) -> uint32_t {
        const uint32_t clump = call(rdram, ctx, runtime, 0x107B60u, {level});
        if (clump != 0)
            call(rdram, ctx, runtime, hide ? 0x1DE578u : 0x1DE5A0u, {clump});
        const uint32_t children = g.ld32(obj + 0xC4);
        if (children == 0)
            return 0;
        return call(rdram, ctx, runtime, 0x13BBC0u, {obj, children, hide});
    };
    auto hideAll = [&]() {
        if (g.ld32(obj + 0x100) != 0)
            showHide(1);
        return call(rdram, ctx, runtime, 0x107C40u, {level});
    };
    auto start = [&]() -> uint32_t {
        if (g.ld32(obj + 0x10C) != 0)
        {
            call(rdram, ctx, runtime, 0x107C30u, {level, 2});
            g.st32(level + 0x34, 1);
            const uint32_t held = g.ld32(obj + 0x110);
            if (held != 0)
                return held;
        }
        if (g.ld32(obj + 0x100) != 0)
            showHide(0);
        return call(rdram, ctx, runtime, 0x107D20u, {level});
    };
    // a named message: the sender's name (msg + 4, its +0) must be this object's (+0xFC)
    auto namesMe = [&](uint32_t &v0) -> bool {
        const uint32_t sender = g.ld32(msg + 4);
        if (sender == 0 || g.ld32(sender) == 0)
            return false;
        v0 = call(rdram, ctx, runtime, 0x1971A0u, {g.ld32(sender), g.ld32(obj + 0xFC)});
        return v0 != 0;
    };
    uint32_t v0 = 0;
    if (id == g.ld32(0x6F8880u))
    {
        const uint32_t mesh = g.ld32(obj + 0xD8);
        setReg(ctx, 5, g.ld32(msg + 4)); // a1: set in the branch's delay slot
        if (mesh != 0 && g.ld32(g.ld32(msg + 4) + 0x18) != 0)
            call(rdram, ctx, runtime, 0x107F58u, {mesh});
        if (g.ld32(obj + 0x100) == 0)
        {
            ret(ctx, 0);
            return;
        }
        const uint32_t now = call(rdram, ctx, runtime, 0x107C38u, {level});
        v0 = g.ld32(obj + 0x114);
        if (v0 != now && now == 0)
            v0 = showHide(0);
        ret(ctx, v0);
        return;
    }
    if (id == g.ld32(obj + 0xDC))
    {
        ret(ctx, hideAll());
        return;
    }
    if (id == g.ld32(obj + 0xE4))
    {
        ret(ctx, start());
        return;
    }
    if (id == g.ld32(obj + 0xEC))
    {
        ret(ctx, showHide(1));
        return;
    }
    if (id == g.ld32(obj + 0xF4))
    {
        ret(ctx, showHide(0));
        return;
    }
    v0 = 0x6D0000u; // the lui of the ids' address, left in v0
    if (g.ld32(obj + 0xFC) == 0)
    {
        ret(ctx, v0);
        return;
    }
    if (id == g.ld32(0x6CBCF0u))
    {
        if (namesMe(v0))
            v0 = hideAll();
        ret(ctx, v0);
        return;
    }
    if (id == g.ld32(0x6CBCF8u) && namesMe(v0))
        v0 = start();
    ret(ctx, v0);
}
