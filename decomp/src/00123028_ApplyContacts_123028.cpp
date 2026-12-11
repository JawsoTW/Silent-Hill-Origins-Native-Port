// 0x123028 ApplyContacts_123028(obj, unused, contacts, f12 = dt): takes this frame's collision contacts (a list
// through +0x28; +0 the normal, +0x10 a value). After GetPart40Vec30_13C3D0 (0x13C3D0)(obj, stack) and +0xE50 =
// +0x145C
// = 0: a contact whose normal y is below -0.6 is ground (+0xE50 = 1, +0xE20 / +0xE58 / +0xE5C = 0, +0xEB4 = its
// value,
// GetOrAddNamedSlot1_19FF28 (0x19FF28)(obj + 0x320, obj + 0xD74, 1); steep when y is above -0.95); any other is a
// wall
// (+0x145C = 1) and, when +0x1458 is set and the normal is level (|y| < 0.1), is kept among up to 4 wall normals
// (+0x1460, 0x10 apart, values at +0x14A0, count +0x14B0): one within 0.99 (dot product) of a kept one replaces it.
// +0xE54 = steep. Unless the vtable +0x34 slot 0x120 method says otherwise (then +0xCD4 = 0 and both flags off), the
// position (GetPart40_13C330 (0x13C330)) goes back to +0xC40 after a wall or +0xCD4, else to +0xC50. With +0x1458 and
// +0xCDC (and the ground steep, or no ground) a ray 1 above to 2 below the position through the scene's world
// (GetField80_178E58 (0x178E58), QuerySegmentBsp_218558 (0x218558)) that hits ground (normal y above 0.6) puts it on
// the hit; otherwise ground puts its y back to +0xC44. Then the vtable slot 0x290 method (0, dt),
// ClearFlags20003_24B650
// (0x24B650) on the frame matrix and LinkIntoList731084_2264B8 (0x2264B8).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x123028, ApplyContacts_123028, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), contacts = arg(ctx, 2);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0xF0);
    const uint32_t normal = frame.at(0x10), hit = frame.at(0x10), from = frame.at(0x40), to = frame.at(0x50);
    call(rdram, ctx, runtime, 0x13C3D0u, {obj, frame.at(0)});
    g.st32(obj + 0xE50, 0);
    g.st32(obj + 0x145C, 0);
    bool wall = false, ground = false, steep = false, anyGround = false;
    const uint32_t kNormals = obj + 0x1460, kValues = obj + 0x14A0;
    // copies 12 bytes
    auto copy3 = [&](uint32_t to3, uint32_t from3) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(to3 + o, g.ld32(from3 + o));
    };
    for (uint32_t c = contacts; c != 0; c = g.ld32(c + 0x28))
    {
        if (setCC(ctx, FPU_C_LT_S(g.ldf(c + 4), asFloat(0xBF19999Au)))) // below -0.6: ground
        {
            ground = true;
            g.st32(obj + 0xE20, 0);
            g.st32(obj + 0xE5C, 0);
            g.st32(obj + 0xE50, 1);
            g.st32(obj + 0xE58, 0);
            g.stf(obj + 0xEB4, g.ldf(c + 0x10));
            call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0xD74, 1});
            if (setCC(ctx, FPU_C_LT_S(asFloat(0xBF733333u), g.ldf(c + 4)))) // above -0.95
                steep = true;
            anyGround = true;
            continue;
        }
        wall = true;
        g.st32(obj + 0x145C, 1);
        if (g.ld32(obj + 0x1458) == 0)
            continue;
        if (!setCC(ctx, FPU_C_LT_S(FPU_ABS_S(g.ldf(c + 4)), asFloat(0x3DCCCCCDu)))) // not level
            continue;
        const int32_t kept = static_cast<int32_t>(g.ld32(obj + 0x14B0));
        if (kept >= 4)
            continue;
        copy3(normal, c);
        setReg(ctx, 5, 0); // a1 / t0 / a3: as the original leaves them
        setReg64(ctx, 8, g.ld64(c));
        setReg(ctx, 7, 0);
        bool replaced = false;
        if (kept > 0)
        {
            setReg(ctx, 6, static_cast<uint32_t>(kept));
            const float nx = g.ldf(normal + 0), ny = g.ldf(normal + 4), nz = g.ldf(normal + 8);
            int32_t k = 0;
            for (; k < kept; ++k)
            {
                const uint32_t e = kNormals + 0x10 * k;
                const float dx = FPU_MUL_S(g.ldf(e + 0), nx), dy = FPU_MUL_S(g.ldf(e + 4), ny);
                const float dot = FPU_ADD_S(FPU_ADD_S(dx, dy), FPU_MUL_S(g.ldf(e + 8), nz));
                if (setCC(ctx, FPU_C_LT_S(asFloat(0x3F7D70A4u), dot))) // within 0.99: the same wall
                {
                    copy3(kNormals + 0x10 * k, normal);
                    g.stf(kValues + 4 * k, g.ldf(c + 0x10));
                    setReg64(ctx, 4, g.ld64(normal));
                    setReg(ctx, 5, g.ld32(normal + 8));
                    setReg(ctx, 7, 1);
                    replaced = true;
                    break;
                }
            }
            if (!replaced)
            {
                setReg(ctx, 4, kNormals + 0x10 * k);
                setReg(ctx, 5, static_cast<uint32_t>(k));
            }
        }
        if (!replaced)
        {
            const uint32_t n = g.ld32(obj + 0x14B0);
            copy3(kNormals + 0x10 * n, normal);
            setReg64(ctx, 7, g.ld64(normal));
            setReg(ctx, 8, g.ld32(normal + 8));
            g.stf(kValues + 4 * g.ld32(obj + 0x14B0), g.ldf(c + 0x10));
            g.st32(obj + 0x14B0, g.ld32(obj + 0x14B0) + 1);
        }
    }
    g.st32(obj + 0xE54, steep ? 1u : 0u);
    const uint32_t vtableCheck = g.ld32(obj + 0x34);
    const int32_t deltaCheck = static_cast<int16_t>(g.ld16(vtableCheck + 0x120));
    const uint32_t methodCheck = g.ld32(vtableCheck + 0x124);
    setReg(ctx, 3, vtableCheck);
    setReg(ctx, 2, methodCheck);
    call(rdram, ctx, runtime, methodCheck, {obj + deltaCheck});
    if (reg(ctx, 2) != 0) // the method said so
    {
        g.st32(obj + 0xCD4, 0);
        wall = false;
        ground = false;
    }
    // the position back to where it was
    if (wall || g.ld32(obj + 0xCD4) != 0)
    {
        const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {obj});
        copy3(pos, obj + 0xC40);
        if (wall)
        {
            setReg64(ctx, 5, g.ld64(obj + 0xC40)); // a1 / a2: left by the copy
            setReg(ctx, 6, g.ld32(obj + 0xC48));
        }
        else
        {
            setReg(ctx, 4, g.ld32(obj + 0xC48)); // a0: left by the copy
        }
    }
    else
    {
        const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {obj});
        copy3(pos, obj + 0xC50);
        setReg64(ctx, 7, g.ld64(obj + 0xC50)); // a3 / t0: left by the copy
        setReg(ctx, 8, g.ld32(obj + 0xC58));
    }
    bool probe = g.ld32(obj + 0x1458) != 0 && g.ld32(obj + 0xCDC) != 0;
    if (probe && anyGround && g.ld32(obj + 0xE54) == 0)
        probe = false;
    if (probe)
    {
        const uint32_t scene = g.ld32(g.ld32(0x33870Cu) + 0xC);
        const uint32_t world = scene != 0 ? call(rdram, ctx, runtime, 0x178E58u, {scene}) : 0u;
        if (world != 0)
        {
            // a ray from 1 above the position to 2 below it
            copy3(to, call(rdram, ctx, runtime, 0x13C330u, {obj}));
            copy3(from, to);
            g.stf(from + 4, FPU_ADD_S(g.ldf(from + 4), 1.0f));
            g.stf(to + 4, FPU_SUB_S(g.ldf(to + 4), 2.0f));
            if (call(rdram, ctx, runtime, 0x218558u, {world, from, to, hit}) == 1 &&
                setCC(ctx, FPU_C_LT_S(asFloat(0x3F19999Au), g.ldf(hit + 0x14)))) // ground: normal y above 0.6
            {
                const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {obj});
                ctx->f[0] = g.ldf(hit + 4);
                g.stf(pos + 4, ctx->f[0]);
            }
        }
    }
    else if (ground)
    {
        const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {obj});
        ctx->f[0] = g.ldf(obj + 0xC44);
        g.stf(pos + 4, ctx->f[0]);
    }
    ctx->f[12] = dt;
    const uint32_t vtableStep = g.ld32(obj + 0x34);
    const int32_t deltaStep = static_cast<int16_t>(g.ld16(vtableStep + 0x290));
    const uint32_t methodStep = g.ld32(vtableStep + 0x294);
    setReg(ctx, 3, vtableStep);
    setReg(ctx, 2, methodStep);
    call(rdram, ctx, runtime, methodStep, {obj + deltaStep, 0});
    call(rdram, ctx, runtime, 0x24B650u, {g.ld32(obj + 0x40) + 0x10});
    call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(obj + 0x40)});
    retVoid(ctx);
}
