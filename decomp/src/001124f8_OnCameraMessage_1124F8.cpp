// 0x1124F8 OnCameraMessage_1124F8(cam, msg): the camera manager's message handler (msg +0 = id, +4 = data).
// Until it has views (+0xC <= 0 or the current view +8 < 0) it only draws (*0x6F8978): the view's camera (data +0xC)
// is cleared to the colour +0x10 (alpha 0, or all 0 with +0x14; RwCameraClear_225070 with 7 or 6 by +0x1A0), its
// frame set to identity (RwFrameSetIdentity_226810, LinkIntoList731084_2264B8) and the world drawn between
// RwCameraBeginUpdate_224E88 / RwCameraEndUpdate_224E68 (NotifyAll_1AE420), handles *0x6F8910 / *0x6F8918 told
// before and inside (NotifyAndRelease_1FF460, unless empty: *0x701A70 or nothing behind them). With views:
// *0x6BF880 resets the shake/fade state (+0x20..+0x78; flags +0x4C |= 0x20003); *0x6B44D0 answers the view in use
// (data = the +0x40 of the first override +0x1A8, else of view +8 in the array +0xD8, else view 0 after method 0x58
// of +0xD8 with +8 = 0); *0x6B44C8 keeps 0x3C bytes of data at +0x158; *0x6F8978 updates (dt = data +8 when data
// +0x10: SumOverList338650_161948, SetGlobalFloat33E708_1E4778, CopyPartIfOverC8_113DB8, UpdateCamera_113718 for
// view +8 and each override, ShakeTargetPoint_112C70, StepFade_113EB0, StepFovBlend_112E58) and draws
// (RenderView_1132F0); *0x6B44D8 starts a zoom (method 0x50 of the view into +0xB0/+0xB4; unless +0xB0 is 0:
// +0xAC / +0x90 from data (1 / data +4) or 1, the view's fov +0x58 into +0xA4 (and +0xA8 the first time),
// +0xA0 = atan(+0xAC * 8/3 * 1.25 / +0xB0) in degrees, +0x9C = 1, +0xB4 = data +8 when over 0); *0x6B44E0 ends
// it (when +0x9C); *0x6B4510 sets a look-at point (+0xB8.. from data, the view's GetPart40_13C330 into +0xCC);
// *0x6BF8D0 moves +0x158 by data; and then *0x6F86C8 sends the view's "Msg" data (+0x60 +0x14) and its method
// 0x80 / 0x78 "Dat" block (FindOrCreate_6B4144_1F48D0, FindOrAddByName_1F4F58 in *0x338308, Call1F5080Mode7
// _1F4C58 / Mode8_1F4CA8), or with none clears "Dat" (Call1F4EE0ByName_1F4E98, its method 8 with 3).PS2RECOMP-QUIRK:
// the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1124F8, OnCameraMessage_1124F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    const uint32_t color = frame.at(0), note = frame.at(0x10);
    const uint32_t id = g.ld32(msg);
    const uint32_t views = cam + 0xD8;
    auto vcall = [&](uint32_t obj, uint32_t vtable, uint32_t slot, std::initializer_list<uint32_t> rest) {
        // a method call; `rest` goes in a1.. as the game leaves them
        int reg = 5;
        for (uint32_t v : rest)
            setReg(ctx, reg++, v);
        const uint32_t self = obj + static_cast<int16_t>(g.ld16(vtable + slot));
        return call(rdram, ctx, runtime, g.ld32(vtable + slot + 4), {self});
    };

    if (static_cast<int32_t>(g.ld32(cam + 0xC)) <= 0 || static_cast<int32_t>(g.ld32(cam + 8)) < 0)
    {
        // no views yet: only draw
        if (id != g.ld32(0x6F8978u))
        {
            setReg(ctx, 2, 0x700000u);
            retVoid(ctx);
            return;
        }
        const uint32_t view = g.ld32(msg + 4);
        for (uint32_t i = 0; i < 4; ++i)
            g.st8(color + i, g.ld8(cam + 0x10 + i));
        if (g.ld32(cam + 0x14) == 0)
            g.st8(color + 3, 0);
        else
            for (uint32_t i = 0; i < 4; ++i)
                g.st8(color + i, 0);
        call(rdram, ctx, runtime, 0x225070u, {g.ld32(view + 0xC), color, g.ld32(cam + 0x1A0) != 0 ? 7u : 6u});
        const uint32_t camFrame = g.ld32(g.ld32(view + 0xC) + 4);
        call(rdram, ctx, runtime, 0x226810u, {camFrame});
        call(rdram, ctx, runtime, 0x2264B8u, {camFrame});
        auto tell = [&](uint32_t handle, uint32_t data, int handleReg) {
            // a handle that is empty (*0x701A70) or has nothing behind it is skipped, its registers left
            if (handle == g.ld32(0x701A70u) || g.ld32(handle) == 0)
            {
                setReg(ctx, handleReg, handle);
                setReg(ctx, handleReg == 5 ? 6 : 5, data);
                return;
            }
            g.st32(note, handle);
            g.st32(note + 4, data);
            call(rdram, ctx, runtime, 0x1FF460u, {note});
        };
        tell(g.ld32(0x6F8910u), g.ld32(msg + 4), 5);
        if (call(rdram, ctx, runtime, 0x224E88u, {g.ld32(view + 0xC)}) == 0)
        {
            setReg(ctx, 2, 0x700000u);
            retVoid(ctx);
            return;
        }
        tell(g.ld32(0x6F8918u), g.ld32(msg + 4), 6);
        call(rdram, ctx, runtime, 0x1AE420u, {g.ld32(view + 0xC)});
        call(rdram, ctx, runtime, 0x224E68u, {g.ld32(view + 0xC)});
        retVoid(ctx);
        return;
    }

    auto viewAt = [&](uint32_t index) { return g.ld32(views + index * 4); };
    if (id == g.ld32(0x6BF880u))
    {
        // reset the shake / fade state
        g.st32(cam + 0x30, 0xFFFFFFFFu);
        g.st32(cam + 0x24, 0);
        g.st32(cam + 0x28, 0);
        g.st32(cam + 0x2C, 0);
        g.stf(cam + 0x20, 1.0f);
        g.stf(cam + 0x68, 1.0f);
        g.stf(cam + 0x54, 1.0f);
        g.stf(cam + 0x40, 1.0f);
        for (uint32_t o : {0x50u, 0x48u, 0x44u, 0x64u, 0x60u, 0x58u, 0x74u, 0x78u, 0x70u})
            g.st32(cam + o, 0);
        const uint32_t flags = g.ld32(cam + 0x4C) | 0x20003u;
        g.st32(cam + 0x4C, flags);
        setReg(ctx, 2, flags);
        ctx->f[0] = 1.0f;
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6B44D0u))
    {
        // which view is in use
        g.st32(msg + 4, 0);
        const uint32_t overrides = g.ld32(cam + 0x1A8);
        const uint32_t first = overrides != 0 ? g.ld32(overrides) : 0u;
        if (first != 0)
        {
            setReg(ctx, 2, g.ld32(first + 0x40));
            g.st32(msg + 4, g.ld32(first + 0x40));
            retVoid(ctx);
            return;
        }
        const uint32_t view = viewAt(g.ld32(cam + 8));
        if (view != 0)
        {
            setReg(ctx, 2, g.ld32(view + 0x40));
            g.st32(msg + 4, g.ld32(view + 0x40));
            retVoid(ctx);
            return;
        }
        // fall back to view 0
        const uint32_t view0 = g.ld32(cam + 0xD8);
        g.st32(cam + 8, 0);
        if (view0 == 0)
        {
            setReg(ctx, 2, 0);
            retVoid(ctx);
            return;
        }
        vcall(view0, g.ld32(view0 + 0x34), 0x58, {view0});
        const uint32_t index = g.ld32(cam + 8);
        g.st32(msg + 4, g.ld32(viewAt(index) + 0x40));
        setReg(ctx, 2, views + index * 4);
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6B44C8u))
    {
        // keep 0x3C bytes of data at +0x158
        const uint32_t data = g.ld32(msg + 4);
        for (uint32_t o = 0; o < 0x38; o += 8)
            g.stu64(cam + 0x158 + o, g.ldu64(data + o));
        g.st32(cam + 0x190, g.ld32(data + 0x38));
        setReg(ctx, 2, data);
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6F8978u))
    {
        // update and draw
        const uint32_t data = g.ld32(msg + 4);
        const float dt = g.ld32(data + 0x10) != 0 ? g.ldf(data + 8) : 0.0f;
        ctx->f[12] = dt;
        call(rdram, ctx, runtime, 0x161948u);
        ctx->f[12] = FPU_ADD_S(ctx->f[0], 0.0f);
        call(rdram, ctx, runtime, 0x1E4778u);
        call(rdram, ctx, runtime, 0x113DB8u, {cam});
        ctx->f[12] = dt;
        call(rdram, ctx, runtime, 0x113718u, {cam, g.ld32(cam + 8)});
        for (uint32_t fn : {0x112C70u, 0x113EB0u, 0x112E58u})
        {
            ctx->f[12] = dt;
            call(rdram, ctx, runtime, fn, {cam});
        }
        for (uint32_t node = g.ld32(cam + 0x1A8); node != 0; node = g.ld32(node + 8))
        {
            ctx->f[12] = dt;
            call(rdram, ctx, runtime, 0x113718u, {cam, g.ld32(node + 4)});
        }
        call(rdram, ctx, runtime, 0x1132F0u, {cam, msg});
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6B44D8u))
    {
        // start a zoom
        const uint32_t view = viewAt(g.ld32(cam + 8));
        vcall(view, g.ld32(view + 0x34), 0x50, {cam + 0xB0, cam + 0xB4, view});
        if (setCC(ctx, FPU_C_EQ_S(g.ldf(cam + 0xB0), 0.0f)))
        {
            ctx->f[0] = 0.0f;
            retVoid(ctx);
            return;
        }
        const uint32_t data = g.ld32(msg + 4);
        if (data != 0)
        {
            g.stf(cam + 0xAC, g.ldf(data));
            g.stf(cam + 0x90, FPU_DIV_S(1.0f, g.ldf(data + 4)));
        }
        else
        {
            g.stf(cam + 0x90, 1.0f);
            g.stf(cam + 0xAC, 1.0f);
        }
        const float fov = g.ldf(viewAt(g.ld32(cam + 8)) + 0x58);
        g.stf(cam + 0xA4, fov);
        if (g.ld32(cam + 0x9C) == 0)
            g.stf(cam + 0xA8, fov);
        const float scaled = FPU_MUL_S(FPU_MUL_S(g.ldf(cam + 0xAC), asFloat(0x402AAAABu)), 1.25f);
        ctx->f[12] = FPU_DIV_S(scaled, g.ldf(cam + 0xB0));
        call(rdram, ctx, runtime, 0x26C020u); // Atanf
        g.st32(cam + 0x98, 0);
        g.st32(cam + 0x9C, 1);
        g.st32(cam + 0x94, 0);
        g.stf(cam + 0xA0, FPU_MUL_S(ctx->f[0], asFloat(0x42652EE0u)));
        const float limit = g.ldf(data + 8);
        if (setCC(ctx, FPU_C_LT_S(g.ldf(cam + 0x98), limit)))
            g.stf(cam + 0xB4, limit);
        ctx->f[0] = limit;
        setReg(ctx, 2, 1);
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6B44E0u))
    {
        // end the zoom
        if (g.ld32(cam + 0x9C) == 0)
        {
            setReg(ctx, 2, 0);
            retVoid(ctx);
            return;
        }
        const uint32_t data = g.ld32(msg + 4);
        g.stf(cam + 0x90, data != 0 ? FPU_DIV_S(1.0f, g.ldf(data + 4)) : 1.0f);
        const uint32_t slot = cam + g.ld32(cam + 8) * 4;
        g.stf(cam + 0xA0, g.ldf(cam + 0xA8));
        const float fov = g.ldf(g.ld32(slot + 0xD8) + 0x58);
        g.stf(cam + 0xA4, fov);
        ctx->f[0] = fov;
        g.st32(cam + 0x94, 0);
        g.st32(cam + 0x98, 0);
        setReg(ctx, 2, slot);
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6B4510u))
    {
        // a point to look at
        const uint32_t data = g.ld32(msg + 4);
        const uint32_t slot = cam + g.ld32(cam + 8) * 4;
        g.stf(cam + 0xB8, g.ldf(data));
        g.stf(cam + 0xBC, g.ldf(data + 4));
        g.stf(cam + 0xC0, g.ldf(data + 8));
        g.st32(cam + 0xC8, 0);
        g.st32(cam + 0xC4, g.ld32(data + 0xC));
        const uint32_t part = call(rdram, ctx, runtime, 0x13C330u, {g.ld32(slot + 0xD8), slot});
        g.stu64(cam + 0xCC, g.ldu64(part));
        g.st32(cam + 0xD4, g.ld32(part + 8));
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6BF8D0u))
    {
        // move the kept point by data
        const uint32_t data = g.ld32(msg + 4);
        const float x = g.ldf(cam + 0x158), dx = g.ldf(data), y = g.ldf(cam + 0x15C), z = g.ldf(cam + 0x160);
        g.stf(cam + 0x158, FPU_ADD_S(x, dx));
        g.stf(cam + 0x15C, FPU_ADD_S(y, g.ldf(data + 4)));
        ctx->f[0] = g.ldf(data + 8);
        g.stf(cam + 0x160, FPU_ADD_S(z, ctx->f[0]));
    }
    if (g.ld32(msg) != g.ld32(0x6F86C8u))
    {
        setReg(ctx, 2, 0x700000u);
        retVoid(ctx);
        return;
    }

    // send the view's messages
    const uint32_t overrides = g.ld32(cam + 0x1A8);
    uint32_t view = overrides != 0 ? g.ld32(overrides) : 0u;
    if (view == 0)
        view = viewAt(g.ld32(cam + 8));
    const uint32_t msgData = g.ld32(view + 0x60) != 0 ? g.ld32(g.ld32(view + 0x60) + 0x14) : 0u;
    const uint32_t names = g.ld32(0x338308u);
    auto block = [&](uint32_t want) -> uint32_t {
        // FindOrCreate_6B4144, then FindOrAddByName in *0x338308
        const uint32_t root = call(rdram, ctx, runtime, 0x1F48D0u);
        if (root == 0)
            return 0;
        return call(rdram, ctx, runtime, 0x1F4F58u, {root, names, want});
    };
    {
        const uint32_t root = call(rdram, ctx, runtime, 0x1F48D0u);
        if (root == 0)
            setReg(ctx, 5, names);
        else if (const uint32_t node = call(rdram, ctx, runtime, 0x1F4F58u, {root, names, 1}); node == 0)
            setReg(ctx, 5, 0x68AAE0u);
        else
            call(rdram, ctx, runtime, 0x1F4C58u, {node, 0x68AAE0u, msgData});
    }
    const int32_t count = static_cast<int32_t>(vcall(view, g.ld32(view + 0x34), 0x80, {}));
    if (count > 0)
    {
        const uint32_t list = vcall(view, g.ld32(view + 0x34), 0x78, {});
        if (list == 0)
        {
            setReg(ctx, 2, 0x690000u);
            retVoid(ctx);
            return;
        }
        const uint32_t node = block(1);
        if (node != 0)
            call(rdram, ctx, runtime, 0x1F4CA8u, {node, 0x68AAE8u, list, static_cast<uint32_t>(count)});
        retVoid(ctx);
        return;
    }
    const uint32_t node = block(0);
    if (node == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t dat = call(rdram, ctx, runtime, 0x1F4E98u, {node, 0x68AAE8u, 1});
    if (dat == 0)
    {
        retVoid(ctx);
        return;
    }
    vcall(dat, g.ld32(dat + 0x24), 8, {3, dat});
    retVoid(ctx);
}
