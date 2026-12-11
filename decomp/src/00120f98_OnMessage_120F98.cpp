// 0x120F98 OnMessage_120F98(obj, msg): the player's message handler; msg = {id, data}. After HandleMessage_101908
// (0x101908): 0x6F8880 calls the vtable (+0x34) slot 0x228 method with data +8; 0x6F8888 (while +0xC70 is set) calls
// CallIfReady_125EB8 (0x125EB8); 0x6F86C8 / 0x6F86D0 call slots 0x1D8 / 0x1D0; 0x6BF880 steps (NextStep_1269C0
// (0x1269C0) unless +0xF54) and, with +0xE4 and without +0xC70, loads the blend tables of the records +0x218 names
// (InitPair_1FC320_1FC700 (0x1FC700), LoadBlendTable_120B98 (0x120B98) for each record with +4 = 0,
// SkipToNextChunk_1FC320
// (0x1FC320)); 0x6BF948 (while alive, +0xBDC > 0) passes data to slot 0xB0; 0x6B4610 for data 0 or obj sets +0xC94 =
// 0,
// +0xDE0 = 1; 0x6B4618 sets +0xDD4 = data. IGCStart (0x6CBCF0) plays the cutscene motion data +0 names
// (SelectByName_106820 (0x106820), FindByName_101C50 (0x101C50); slot 0xB0 with the name at 0x338330, slot 0x1C0 with
// an
// identity matrix, +0x1C0 = 1, StartMotion_101D38 (0x101D38), SetFieldCDC_126EB8 (0x126EB8)); IGCInfo (0x6CBD00) sets
// +0x144C and, when the current entry is the cutscene's (CurEntry98Plus4_1A0860 (0x1A0860), StrEqualNoCase_1971A0
// (0x1971A0)) and +0x1C8 is set, stops (SetState4B8To3If1or2_106AD8 (0x106AD8)) and either clears the motion
// (ClearFields1C8To208_1019F0 (0x1019F0)) or, with data +0xC, steps it to 0.01 before its time
// (GetCurrentFloatC_102578
// (0x102578), CallWithField198_102020 (0x102020), UpdateMotion_101008 (0x101008)) and passes the frame matrix
// (GetPart40Matrix10_13C3F8 (0x13C3F8)) moved by +0x200 to slot 0x38; IGCEnd (0x6CBCF8) clears +0x144C, sets +0x1454
// for
// the cutscene's entry (SetField1454_126EA8 (0x126EA8)) and passes the position to slot 0xA0. Leaves v0 as the
// original.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x120F98, OnMessage_120F98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0xE0);
    const uint32_t cursor = frame.at(0), matrix = frame.at(0x10), moved = frame.at(0x50);
    call(rdram, ctx, runtime, 0x101908u, {obj, msg});
    const uint32_t id = g.ld32(msg + 0);
    const uint32_t kCutsceneName = 0x338330u;
    if (id == g.ld32(0x6F8880u))
    {
        // slot 0x228 with the method left in a1
        const uint32_t vtable = g.ld32(obj + 0x34), data = g.ld32(msg + 4);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x228));
        const uint32_t method = g.ld32(vtable + 0x22C);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, data);
        setReg(ctx, 5, method);
        ctx->f[12] = g.ldf(data + 8);
        call(rdram, ctx, runtime, method, {obj + delta});
        retVoid(ctx);
        return;
    }
    if (g.ld32(obj + 0xC70) != 0 && id == g.ld32(0x6F8888u))
    {
        call(rdram, ctx, runtime, 0x125EB8u, {obj});
        retVoid(ctx);
        return;
    }
    if (g.ld32(msg + 0) == g.ld32(0x6F86C8u))
    {
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x1D8));
        const uint32_t method = g.ld32(vtable + 0x1DC);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {obj + delta});
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6F86D0u))
    {
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x1D0));
        const uint32_t method = g.ld32(vtable + 0x1D4);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {obj + delta});
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6BF880u))
    {
        if (g.ld32(obj + 0xF54) == 0)
            call(rdram, ctx, runtime, 0x1269C0u, {obj});
        if (g.ld32(obj + 0xE4) == 0)
        {
            ret(ctx, 0);
            return;
        }
        if (g.ld32(obj + 0xC70) != 0)
        {
            ret(ctx, g.ld32(obj + 0xC70));
            return;
        }
        call(rdram, ctx, runtime, 0x1FC700u, {cursor, g.ld32(obj + 0x218), g.ld32(0x701A68u)});
        uint32_t v0 = 0;
        if (g.ld32(g.ld32(cursor)) != 0)
        {
            do
            {
                const uint32_t r = g.ld32(cursor);
                if (g.ld32(r + 4) == 0)
                    call(rdram, ctx, runtime, 0x120B98u, {obj, r + 8});
                g.st32(cursor, r + g.ld32(r));
                call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
            } while (g.ld32(g.ld32(cursor)) != 0);
            v0 = g.ld32(cursor);
        }
        ret(ctx, v0);
        return;
    }
    if (id == g.ld32(0x6BF948u))
    {
        ctx->f[0] = 0.0f;
        if (!setCC(ctx, FPU_C_LT_S(ctx->f[0], g.ldf(obj + 0xBDC)))) // not alive
        {
            ret(ctx, 0x6B0000u); // v0: left from a lui
            return;
        }
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xB0));
        const uint32_t method = g.ld32(vtable + 0xB4);
        setReg(ctx, 3, vtable);
        setReg(ctx, 2, method);
        call(rdram, ctx, runtime, method, {obj + delta, g.ld32(msg + 4)});
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6B4610u))
    {
        const uint32_t who = g.ld32(msg + 4);
        if (who == 0 || who == obj)
        {
            g.st32(obj + 0xC94, 0);
            g.st32(obj + 0xDE0, 1);
        }
        ret(ctx, 1);
        return;
    }
    if (id == g.ld32(0x6B4618u))
    {
        g.st32(obj + 0xDD4, g.ld32(msg + 4));
        ret(ctx, g.ld32(msg + 4));
        return;
    }
    if (id == g.ld32(0x6CBCF0u)) // IGCStart
    {
        const uint32_t info = g.ld32(msg + 4);
        if (info == 0 || g.ld32(info) == 0)
        {
            ret(ctx, 0x6D0000u); // v0: left from a lui
            return;
        }
        call(rdram, ctx, runtime, 0x106820u, {obj + 0xF84, g.ld32(info)});
        const uint32_t motion = call(rdram, ctx, runtime, 0x101C50u, {obj, g.ld32(info)});
        if (motion == 0xFFFFFFFFu)
        {
            ret(ctx, 0x340000u); // v0: left from a lui
            return;
        }
        const uint32_t vtableName = g.ld32(obj + 0x34);
        const int32_t deltaName = static_cast<int16_t>(g.ld16(vtableName + 0xB0));
        const uint32_t methodName = g.ld32(vtableName + 0xB4);
        setReg(ctx, 3, vtableName);
        setReg(ctx, 2, methodName);
        call(rdram, ctx, runtime, methodName, {obj + deltaName, g.ld32(kCutsceneName)});
        // an identity matrix
        g.st32(matrix + 0xC, g.ld32(matrix + 0xC) | 0x20003u);
        for (uint32_t o : {0x30u, 0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
            g.stf(matrix + o, 0.0f);
        for (uint32_t o : {0x28u, 0x14u, 0x0u})
            g.stf(matrix + o, 1.0f);
        const uint32_t vtablePlace = g.ld32(obj + 0x34);
        const int32_t deltaPlace = static_cast<int16_t>(g.ld16(vtablePlace + 0x1C0));
        const uint32_t methodPlace = g.ld32(vtablePlace + 0x1C4);
        setReg(ctx, 2, vtablePlace);
        setReg(ctx, 3, methodPlace);
        call(rdram, ctx, runtime, methodPlace, {obj + deltaPlace, matrix});
        g.stf(obj + 0x1C0, 1.0f);
        call(rdram, ctx, runtime, 0x101D38u, {obj, motion, 0, 0, 1, 0, 0});
        call(rdram, ctx, runtime, 0x126EB8u, {obj, 0});
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6CBD00u)) // IGCInfo
    {
        g.st32(obj + 0x144C, 1);
        const uint32_t entry = call(rdram, ctx, runtime, 0x1A0860u, {obj + 0x320});
        if (call(rdram, ctx, runtime, 0x1971A0u, {g.ld32(kCutsceneName), entry}) == 0 || g.ld32(obj + 0x1C8) == 0)
        {
            ret(ctx, 0);
            return;
        }
        call(rdram, ctx, runtime, 0x106AD8u, {obj + 0xF84});
        const uint32_t info = g.ld32(msg + 4);
        if (info == 0 || g.ld32(info + 0xC) == 0)
        {
            call(rdram, ctx, runtime, 0x1019F0u, {obj});
            retVoid(ctx);
            return;
        }
        const float kStep = asFloat(0x3C23D70Au); // 0.01
        call(rdram, ctx, runtime, 0x102578u, {obj});
        ctx->f[12] = FPU_SUB_S(ctx->f[0], kStep);
        call(rdram, ctx, runtime, 0x102020u, {obj});
        ctx->f[12] = kStep;
        call(rdram, ctx, runtime, 0x101008u, {obj});
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(cursor + o, g.ld32(obj + 0x200 + o));
        call(rdram, ctx, runtime, 0x13C3F8u, {obj, moved});
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(moved + 0x30 + o, FPU_ADD_S(g.ldf(moved + 0x30 + o), g.ldf(cursor + o)));
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x38));
        const uint32_t method = g.ld32(vtable + 0x3C);
        setReg(ctx, 3, vtable);
        setReg(ctx, 2, method);
        call(rdram, ctx, runtime, method, {obj + delta, moved});
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6CBCF8u)) // IGCEnd
    {
        if (g.ld32(obj + 0x144C) != 0)
            g.st32(obj + 0x144C, 0);
        const uint32_t entry = call(rdram, ctx, runtime, 0x1A0860u, {obj + 0x320});
        if (call(rdram, ctx, runtime, 0x1971A0u, {g.ld32(kCutsceneName), entry}) != 0)
            call(rdram, ctx, runtime, 0x126EA8u, {obj, 1});
        const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {obj});
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(cursor + o, g.ld32(pos + o));
        setReg64(ctx, 8, g.ld64(pos)); // t0: left by the copy
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xA0));
        const uint32_t method = g.ld32(vtable + 0xA4);
        setReg(ctx, 3, vtable);
        setReg(ctx, 2, method);
        call(rdram, ctx, runtime, method, {obj + delta, cursor});
        retVoid(ctx);
        return;
    }
    ret(ctx, 0x6D0000u); // v0: left from a lui
}
