// Hand-written game functions 0x1F0B88 to 0x1F4D48 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x1F0B88 Nop_1F0B88
//   0x1F0B90 HandlerCall1F0158_1F0B90
//   0x1F0BD0 Create33E850
//   0x1F0C28 CloseMovie33E850
//   0x1F0CD0 CreateLightView_1F0CD0
//   0x1F0E88 UpdateLights_1F0E88
//   0x1F0F90 Destroy33E950
//   0x1F1078 SetCameraFov
//   0x1F1158 NewImage80x40
//   0x1F11D8 ClipSegment_1F11D8
//   0x1F1350 CloseEdgeGaps
//   0x1F1478 SplitPolygonEdges
//   0x1F1768 Sweep_1F1768
//   0x1F18B8 BuildMesh_1F18B8
//   0x1F1A90 SplitByPlane_1F1A90
//   0x1F1C98 CutByPlane
//   0x1F2280 AddUnique_1F2558
//   0x1F2330 ResetBuffers
//   0x1F2360 DtorKeepMaxima_33E954
//   0x1F23D0 CountKeyInBlocks2718
//   0x1F2420 CountKeyInList271C
//   0x1F2460 FindNearOr1F24F8
//   0x1F24F8 AllocEntry32
//   0x1F2558 FindOrAddPair271C
//   0x1F2608 TakeBlock1D10
//   0x1F2680 BeginMaterialPass
//   0x1F3018 SetGlobal33E970_1F3018
//   0x1F3028 SetGlobals33E974
//   0x1F3040 FindFile_1F3040
//   0x1F31D0 LoadAreaTable_1F31D0
//   0x1F3310 LoadDebugConfig
//   0x1F3560 SetIfUnlocked_33EAC4
//   0x1F3580 GetWord_33EAC4
//   0x1F35A0 CurEntry14_33EA30
//   0x1F35C0 InitOnce33EACC
//   0x1F3638 IsGlobal33EABCSet
//   0x1F3648 HashNameNoCase_1F36B8
//   0x1F36B8 LookupName33EABC
//   0x1F3750 Global33EAD0
//   0x1F3760 SetMode33EAEC
//   0x1F37C0 Get33EAEC
//   0x1F37D0 DtorFontSet6A27C8
//   0x1F38D8 Resolve_1F38D8
//   0x1F39E0 DrawNodeTree
//   0x1F3BC8 HandleMenuInput_1F3BC8
//   0x1F3FA0 FindNodeByName
//   0x1F4058 StartScene_1F4058
//   0x1F4178 DestroyRefOwner_1F4178
//   0x1F4210 DeleteObject_33EAF8
//   0x1F4258 ForwardIfKind_6F8918
//   0x1F4298 CallWithStates6And8Cleared
//   0x1F4358 PickBuffer
//   0x1F4388 SetRange15To34
//   0x1F43A8 DestroyNode_1F43A8
//   0x1F4510 SaveNode_1F4510
//   0x1F46D8 LoadNode_1F46D8
//   0x1F48D0 FindOrCreate_6B4144
//   0x1F4920 Find1F4E98ThenMethodC
//   0x1F4970 Init6B4144_1F4998
//   0x1F4998 NewAndInit1F4A90
//   0x1F49E0 Dtor_6A2820
//   0x1F4A90 InitEntry_6A2808
//   0x1F4B28 DeleteListItems
//   0x1F4B88 Call1F5080Mode0
//   0x1F4BB8 Call1F5080Mode1Ref
//   0x1F4BE0 Call1F5080Mode2Ref
//   0x1F4C08 Call1F5080Mode3Ref
//   0x1F4C30 Call1F5080Mode5Float
//   0x1F4C58 Call1F5080Mode7_1F4C58
//   0x1F4C80 Call1F5080Mode7_1F4C80
//   0x1F4CA8 Call1F5080Mode8
//   0x1F4CD0 Call1F50E8Mode7
//   0x1F4CF8 Call1F50E8Mode8
//   0x1F4D20 Call1F5340Kind1
//   0x1F4D48 Call1F5340Kind2

// ===== 0x1F0B88 Nop_1F0B88 (was 001f0b88_Nop_1F0B88.cpp) =====
// 0x1F0B88 Nop_1F0B88(): does nothing (an empty function).
#include "ps2x_decomp.h"
namespace fn_001f0b88 {
PS2X_DECOMP(0x1F0B88, Nop_1F0B88, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001f0b88

// ===== 0x1F0B90 HandlerCall1F0158_1F0B90 (was 001f0b90_HandlerCall1F0158_1F0B90.cpp) =====
// 0x1F0B90 HandlerCall1F0158_1F0B90(): an interrupt handler: 0x1F0158(the word at 0x33E850); then sync; ei; returns -1.
// 0x10-byte frame: ra +0.
// Tested in the kit with the hardware model (HWMODEL=1, decomp-0900/JUMPOUT.md): register reads and writes and
// ei are compared, 4,000 cases match, mutants caught. Not yet run in the game.
#include "ps2x_decomp.h"
namespace fn_001f0b90 {
PS2X_DECOMP(0x1F0B90, HandlerCall1F0158_1F0B90, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    setReg(ctx, 2, 0x340000u);
    setReg(ctx, 4, g.ld32(0x33E850u));
    call(rdram, ctx, runtime, 0x1F0158u);
    ctx->cop0_status |= 0x10000u; // ei
    setReg64(ctx, 31, g.ld64(sp));
    setReg64(ctx, 2, 0xFFFFFFFFFFFFFFFFull);
    retVoid(ctx);
}
} // namespace fn_001f0b90

// ===== 0x1F0BD0 Create33E850 (was 001f0bd0_Create33E850.cpp) =====
// 0x1F0BD0 Create33E850(x): if there is already an object at 0x33E850 returns 0; else it becomes
// 0x1F0668(0x202160(0x282C), x) (allocates 0x282C bytes and builds it) and returns 1.
#include "ps2x_decomp.h"
namespace fn_001f0bd0 {
PS2X_DECOMP(0x1F0BD0, Create33E850, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 4);
    if (g.ld32(0x33E850u) != 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x202160u, {0x282Cu});
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg64(ctx, 5, x);
    const uint32_t obj = call(rdram, ctx, runtime, 0x1F0668u);
    g.st32(0x33E850u, obj);
    ret(ctx, 1);
}
} // namespace fn_001f0bd0

// ===== 0x1F0C28 CloseMovie33E850 (was 001f0c28_CloseMovie33E850.cpp) =====
// 0x1F0C28 CloseMovie33E850(): with m = the object at 0x33E850 (nothing to do without one): waits until the word at
// 0x33E854 is set (by an interrupt handler), then 0x321D58(2); 0x294DC0(0, 0) with 0x33E850 = 0; 0x321020(2, m+0xC
// word); the function in the word at 0x7310D4 (RwEngineInstance) with m+0x10 word; 0x1D8810(1); 0x247860(m+0x1C
// word); 0x2022E0(m) (frees it); 0x33E850 = 0.
#include "ps2x_decomp.h"
namespace fn_001f0c28 {
PS2X_DECOMP(0x1F0C28, CloseMovie33E850, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = g.ld32(0x33E850u);
    if (m == 0)
    {
        setReg(ctx, 2, 0x340000u);
        retVoid(ctx);
        return;
    }
    setReg(ctx, 3, 0x340000u);
    while (g.ld32(0x33E854u) == 0)
    {
        pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
    }
    call(rdram, ctx, runtime, 0x321D58u, {2u});
    g.st32(0x33E850u, 0);
    call(rdram, ctx, runtime, 0x294DC0u, {0u, 0u});
    call(rdram, ctx, runtime, 0x321020u, {2u, g.ld32(m + 0xCu)});
    const uint32_t fn = g.ld32(0x7310D4u);
    setReg(ctx, 3, 0x730FC8u);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {g.ld32(m + 0x10u)});
    call(rdram, ctx, runtime, 0x1D8810u, {1u});
    call(rdram, ctx, runtime, 0x247860u, {g.ld32(m + 0x1Cu)});
    call(rdram, ctx, runtime, 0x2022E0u, {m});
    g.st32(0x33E850u, 0);
    retVoid(ctx);
}
} // namespace fn_001f0c28

// ===== 0x1F0CD0 CreateLightView_1F0CD0 (was 001f0cd0_CreateLightView_1F0CD0.cpp) =====
// 0x1F0CD0 CreateLightView_1F0CD0(view, def): builds a view from def: its texture (0x22AD40) at +8, 0x247148(def,
// 1), def's +0xC / +0x10 at +0x5C / +0x60, a box of +-100 (0x25C808) at +0x6C, two frames (0x226248) at +0x78 and
// +0x7C, a material (0x225270) at +0x74 that takes the player's (0x1D8030()->+0xC) +0x60 / +0x64 and a light
// (0x257830(0x80)) at +0x70. The frames are linked and placed (0x226810, 0x22B5A8, 0x226760 at a zero position,
// 0x2265D0), the light gets 50 (0x2570E8) and the material 0.1 / 250 / {1, 1} (0x224EF0, 0x224F30, 0x225158); both
// go into the box (0x25E440, 0x25E7F8). The view is pushed on the list at 0x33E950 (next at +4). Returns the view.
#include "ps2x_decomp.h"
namespace fn_001f0cd0 {
PS2X_DECOMP(0x1F0CD0, CreateLightView_1F0CD0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t view = arg(ctx, 0), def = arg(ctx, 1);
    Frame f(ctx, 0x70);
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x60u), q[0]); g.st64(f.at(0x68u), q[1]); // s0
        g.st64(f.at(0x50u), q[2]); g.st64(f.at(0x58u), q[3]); // s1
        g.st64(f.at(0x40u), reg64(ctx, 31));
    }
    g.st32(view + 0xCu, def);
    g.st32(view + 8u, call(rdram, ctx, runtime, 0x22AD40u, {def}));
    call(rdram, ctx, runtime, 0x247148u, {g.ld32(view + 0xCu), 1});
    g.st32(view + 0x5Cu, g.ld32(def + 0xCu));
    g.st32(view + 0x60u, g.ld32(def + 0x10u));
    g.st32(view, 0);
    g.st32(view + 0x84u, 0);
    const float box[6] = {100.0f, 100.0f, 100.0f, -100.0f, -100.0f, -100.0f};
    for (uint32_t k = 0; k < 6; ++k)
        g.stf(f.at(k * 4u), box[k]);
    ctx->f[0] = -100.0f;
    ctx->f[1] = 100.0f;
    g.st32(view + 0x6Cu, call(rdram, ctx, runtime, 0x25C808u, {f.at(0)}));
    g.st32(view + 0x78u, call(rdram, ctx, runtime, 0x226248u, {}));
    g.st32(view + 0x7Cu, call(rdram, ctx, runtime, 0x226248u, {}));
    g.st32(view + 0x74u, call(rdram, ctx, runtime, 0x225270u, {}));
    g.st32(view + 0x70u, call(rdram, ctx, runtime, 0x257830u, {0x80u}));
    const uint32_t player = g.ld32(call(rdram, ctx, runtime, 0x1D8030u, {}) + 0xCu);
    g.st32(g.ld32(view + 0x74u) + 0x60u, g.ld32(player + 0x60u));
    g.st32(g.ld32(view + 0x74u) + 0x64u, g.ld32(player + 0x64u));
    setReg(ctx, 5, player);
    call(rdram, ctx, runtime, 0x226810u, {g.ld32(view + 0x78u)});
    call(rdram, ctx, runtime, 0x226810u, {g.ld32(view + 0x7Cu)});
    call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(view + 0x74u), g.ld32(view + 0x78u)});
    call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(view + 0x70u), g.ld32(view + 0x7Cu)});
    call(rdram, ctx, runtime, 0x3124F4u, {f.at(0x20u), 0, 0xCu});
    call(rdram, ctx, runtime, 0x226760u, {g.ld32(view + 0x7Cu), f.at(0x20u), 0});
    ctx->f[12] = 50.0f;
    call(rdram, ctx, runtime, 0x2570E8u, {g.ld32(view + 0x70u)});
    call(rdram, ctx, runtime, 0x2265D0u, {g.ld32(view + 0x78u), g.ld32(view + 0x7Cu)});
    call(rdram, ctx, runtime, 0x226810u, {g.ld32(view + 0x7Cu)});
    ctx->f[12] = asFloat(0x3DCCCCCDu);
    call(rdram, ctx, runtime, 0x224EF0u, {g.ld32(view + 0x74u)});
    ctx->f[12] = 250.0f;
    call(rdram, ctx, runtime, 0x224F30u, {g.ld32(view + 0x74u)});
    ctx->f[0] = 1.0f;
    g.stf(f.at(0x34u), 1.0f);
    g.stf(f.at(0x30u), 1.0f);
    call(rdram, ctx, runtime, 0x225158u, {g.ld32(view + 0x74u), f.at(0x30u)});
    call(rdram, ctx, runtime, 0x25E440u, {g.ld32(view + 0x6Cu), g.ld32(view + 0x74u)});
    call(rdram, ctx, runtime, 0x25E7F8u, {g.ld32(view + 0x6Cu), g.ld32(view + 0x70u)});
    g.st32(view + 0x80u, 0);
    g.st32(view + 4u, g.ld32(0x33E950u));
    g.st32(0x33E950u, view);
    setReg(ctx, 4, 0x340000u);
    ret(ctx, view);
}
} // namespace fn_001f0cd0

// ===== 0x1F0E88 UpdateLights_1F0E88 (was 001f0e88_UpdateLights_1F0E88.cpp) =====
// 0x1F0E88 UpdateLights_1F0E88(): unless (*0x33870C)+0x28 is set, each light in the list at *0x33E950 (next at +4):
// a pending one (+0x80) is rebuilt (0x225070(+0x74, {0, 0, 0}, 7), 0x25E578(+0x6C, +0x50), when 0x224E88(+0x74):
// 0x1D8340(), 0x2550E0(+0x50) twice, 0x224E68(+0x74) and 0x1E45A8(+0xC); then 0x25E668(+0x6C, +0x50)), gets a
// countdown +0x84 = 2 and +0x80 = 0; otherwise the countdown drops and on reaching 0 0x190318(*0x338B2C, +0)
// runs and +0 = 0.
#include "ps2x_decomp.h"
namespace fn_001f0e88 {
PS2X_DECOMP(0x1F0E88, UpdateLights_1F0E88, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x50);
    uint64_t q[6];
    std::memcpy(q, &ctx->r[16], 48);
    g.st64(f.at(0x40u), q[0]); // the prologue's saves, which 0x225070 sees next to {0, 0, 0}
    g.st64(f.at(0x48u), q[1]);
    g.st64(f.at(0x30u), q[2]);
    g.st64(f.at(0x38u), q[3]);
    g.st64(f.at(0x20u), q[4]);
    g.st64(f.at(0x28u), q[5]);
    g.st64(f.at(0x10u), reg64(ctx, 31));
    const uint32_t view = g.ld32(0x33870Cu);
    setReg(ctx, 2, 0x340000u);
    setReg(ctx, 3, view);
    setReg(ctx, 4, g.ld32(view + 0x28u));
    if (g.ld32(view + 0x28u) != 0)
    {
        retVoid(ctx);
        return;
    }
    for (uint32_t light = g.ld32(0x33E950u); light != 0; light = g.ld32(light + 4u))
    {
        setReg(ctx, 5, f.at(0));
        if (g.ld32(light + 0x80u) != 0)
        {
            g.st8(f.at(0), 0);
            g.st8(f.at(2u), 0);
            g.st8(f.at(1u), 0);
            call(rdram, ctx, runtime, 0x225070u, {g.ld32(light + 0x74u), f.at(0), 7});
            call(rdram, ctx, runtime, 0x25E578u, {g.ld32(light + 0x6Cu), g.ld32(light + 0x50u)});
            if (call(rdram, ctx, runtime, 0x224E88u, {g.ld32(light + 0x74u)}) != 0)
            {
                call(rdram, ctx, runtime, 0x1D8340u, {});
                call(rdram, ctx, runtime, 0x2550E0u, {g.ld32(light + 0x50u)});
                call(rdram, ctx, runtime, 0x2550E0u, {g.ld32(light + 0x50u)});
                call(rdram, ctx, runtime, 0x224E68u, {g.ld32(light + 0x74u)});
                call(rdram, ctx, runtime, 0x1E45A8u, {g.ld32(light + 0xCu)});
            }
            call(rdram, ctx, runtime, 0x25E668u, {g.ld32(light + 0x6Cu), g.ld32(light + 0x50u)});
            g.st32(light + 0x84u, 2);
            g.st32(light + 0x80u, 0);
            continue;
        }
        const uint32_t count = g.ld32(light + 0x84u);
        setReg(ctx, 2, count - 1u);
        if (count == 0)
            continue;
        g.st32(light + 0x84u, count - 1u);
        if (count - 1u != 0)
            continue;
        call(rdram, ctx, runtime, 0x190318u, {g.ld32(0x338B2Cu), g.ld32(light)});
        g.st32(light, 0);
    }
    retVoid(ctx);
}
} // namespace fn_001f0e88

// ===== 0x1F0F90 Destroy33E950 (was 001f0f90_Destroy33E950.cpp) =====
// 0x1F0F90 Destroy33E950(obj, flags): frees obj's parts: 0x247148(+0xC, 0), 0x228388(+0xC), 0x25E898(+0x6C, +0x70),
// 0x25E488(+0x6C, +0x74), 0x22B5A8(+0x74, 0), 0x22B5A8(+0x70, 0), 0x25C730(+0x6C), 0x226348(+0x78), 0x225210(+0x74),
// 0x2577D0(+0x70); takes obj out of the list whose head is the word at 0x33E950 (next at +4; the others are pushed
// back on in reverse order); then frees obj itself (0x2022E0) when flags bit 0 is set. 0x30-byte frame: return
// address at +0, s1 at +0x10, s0 at +0x20.
#include "ps2x_decomp.h"
namespace fn_001f0f90 {
PS2X_DECOMP(0x1F0F90, Destroy33E950, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    Frame f(ctx, 0x30);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0x20), s[0]);
    g.st64(f.at(0x28), s[1]);
    g.st64(f.at(0x10), s[2]);
    g.st64(f.at(0x18), s[3]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg64(ctx, 16, obj64);
    setReg64(ctx, 17, flags);
    const auto part = [&](uint32_t off) { return g.ld32(obj + off); };
    call(rdram, ctx, runtime, 0x247148u, {part(0xCu), 0u});
    call(rdram, ctx, runtime, 0x228388u, {part(0xCu)});
    call(rdram, ctx, runtime, 0x25E898u, {part(0x6Cu), part(0x70u)});
    call(rdram, ctx, runtime, 0x25E488u, {part(0x6Cu), part(0x74u)});
    call(rdram, ctx, runtime, 0x22B5A8u, {part(0x74u), 0u});
    call(rdram, ctx, runtime, 0x22B5A8u, {part(0x70u), 0u});
    call(rdram, ctx, runtime, 0x25C730u, {part(0x6Cu)});
    call(rdram, ctx, runtime, 0x226348u, {part(0x78u)});
    call(rdram, ctx, runtime, 0x225210u, {part(0x74u)});
    call(rdram, ctx, runtime, 0x2577D0u, {part(0x70u)});
    setReg(ctx, 2, 0x340000u);
    uint32_t node = g.ld32(0x33E950u);
    g.st32(0x33E950u, 0);
    setReg(ctx, 4, node);
    if (node != 0)
    {
        setReg(ctx, 5, 0x340000u);
        do
        {
            const uint32_t next = g.ld32(node + 4u);
            if (sext(node) != obj64)
            {
                const uint32_t head = g.ld32(0x33E950u);
                setReg(ctx, 2, head);
                g.st32(node + 4u, head);
                g.st32(0x33E950u, node);
            }
            setReg(ctx, 3, node);
            setReg(ctx, 4, next);
            node = next;
        } while (node != 0);
        setReg(ctx, 3, 0);
    }
    setReg(ctx, 2, static_cast<uint32_t>(flags & 1u));
    if ((flags & 1u) != 0)
    {
        setReg64(ctx, 4, obj64);
        call(rdram, ctx, runtime, 0x2022E0u);
    }
    std::memcpy(&ctx->r[16], s, 32);
    retVoid(ctx);
}
} // namespace fn_001f0f90

// ===== 0x1F1078 SetCameraFov (was 001f1078_SetCameraFov.cpp) =====
// 0x1F1078 SetCameraFov(obj, id, fov in f12, aspect in f13): drops the old entry (+0, when set: 0x190318(list, it) with
// the list in the word at 0x338B2C, then +0 = 0), +0 = id, +0x50 = 0x18C9A0(0x1902E0(list, id)), +0x58 = aspect; then
// h = 0x26C680(fov / 57.29578, degrees to radians) * 0.5 and 0x225158(+0x74, &{h, h / aspect}) (on the stack: 0x60-byte
// frame, return address at +0x10, s2..s0 at +0x20..+0x40, f20 at +0x50, f21 at +0x58), 0x2264B8(+0x78), +0x80 = 1.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_001f1078 {
PS2X_DECOMP(0x1F1078, SetCameraFov, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), id = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    const float fov = ctx->f[12], aspect = ctx->f[13];
    Frame f(ctx, 0x60);
    uint64_t s[6];
    std::memcpy(s, &ctx->r[16], 48);
    g.st64(f.at(0x40), s[0]);
    g.st64(f.at(0x48), s[1]);
    g.st64(f.at(0x30), s[2]);
    g.st64(f.at(0x38), s[3]);
    g.st64(f.at(0x20), s[4]);
    g.st64(f.at(0x28), s[5]);
    const float f20 = ctx->f[20], f21 = ctx->f[21];
    g.stf(f.at(0x58), f21);
    g.stf(f.at(0x50), f20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    setReg64(ctx, 16, obj64);
    setReg(ctx, 17, 0x340000u);
    setReg64(ctx, 18, id);
    ctx->f[21] = fov;
    ctx->f[20] = aspect;
    const uint32_t old = g.ld32(obj);
    setReg(ctx, 5, old);
    if (old != 0)
    {
        setReg(ctx, 4, g.ld32(0x338B2Cu));
        call(rdram, ctx, runtime, 0x190318u);
        g.st32(obj, 0);
    }
    g.st32(obj, static_cast<uint32_t>(id));
    setReg64(ctx, 5, id);
    setReg(ctx, 4, g.ld32(0x338B2Cu));
    call(rdram, ctx, runtime, 0x1902E0u);
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x18C9A0u);
    g.stf(obj + 0x58u, aspect);
    ctx->f[12] = div_s(fov, fbits(0x42652EEDu));
    g.st32(obj + 0x50u, reg(ctx, 2));
    setReg(ctx, 1, 0x42652EEDu);
    call(rdram, ctx, runtime, 0x26C680u);
    const float half = mul_s(ctx->f[0], 0.5f);
    const float h = div_s(half, g.ldf(obj + 0x58u));
    ctx->f[0] = half;
    ctx->f[1] = h;
    ctx->f[2] = 0.5f;
    setReg(ctx, 1, 0x3F000000u);
    g.stf(f.at(0), half);
    g.stf(f.at(4), h);
    setReg(ctx, 4, g.ld32(obj + 0x74u));
    setReg(ctx, 5, f.at(0));
    call(rdram, ctx, runtime, 0x225158u);
    call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(obj + 0x78u)});
    setReg(ctx, 3, 1);
    g.st32(obj + 0x80u, 1);
    std::memcpy(&ctx->r[16], s, 48);
    ctx->f[20] = f20;
    ctx->f[21] = f21;
    retVoid(ctx);
}
} // namespace fn_001f1078

// ===== 0x1F1158 NewImage80x40 (was 001f1158_NewImage80x40.cpp) =====
// 0x1F1158 NewImage80x40(): img = 0x2286C0(0x80, 0x40, 0x10, 0x104) (a 128x64 image); fills its pixels (0x2287C8(img,
// 0, 1)) with 0x80 bytes, 0x4000 of them (0x3124F4); 0x2282C0(img); then if img is set returns
// 0x1F0CD0(0x202160(0x90), img) (a new object around it), else 0.
#include "ps2x_decomp.h"
namespace fn_001f1158 {
PS2X_DECOMP(0x1F1158, NewImage80x40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x2286C0u, {0x80u, 0x40u, 0x10u, 0x104u});
    const uint64_t img = reg64(ctx, 2);
    setReg64(ctx, 4, img);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x2287C8u);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, 0x80u);
    setReg(ctx, 6, 0x4000u);
    call(rdram, ctx, runtime, 0x3124F4u);
    setReg64(ctx, 4, img);
    call(rdram, ctx, runtime, 0x2282C0u);
    if (img == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x202160u, {0x90u});
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg64(ctx, 5, img);
    call(rdram, ctx, runtime, 0x1F0CD0u);
    retVoid(ctx);
}
} // namespace fn_001f1158

// ===== 0x1F11D8 ClipSegment_1F11D8 (was 001f11d8_ClipSegment_1F11D8.cpp) =====
// 0x1F11D8 ClipSegment_1F11D8(seg, plane): by the side +0xC: 0 = +0xC = 0 and +0x14 = seg; 1 = +0x14 = seg; -1 =
// +0x14 = 0 (both return -1 except side 0). Otherwise the point where the segment +4 -> +8 crosses the plane
// (nx, ny, nz, d) is added with 0x1F24F8(list +0x18, &point, end, start) (+0x10/+0x14 cleared), and the part on the
// plane's front, 0x1F2558(list, start, cut) or 0x1F2558(list, cut, end), becomes +0x14 with its +0xC = 1. Returns
// that part.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001f11d8 {
PS2X_DECOMP(0x1F11D8, ClipSegment_1F11D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t seg = arg(ctx, 0), plane = arg(ctx, 1);
    const int32_t side = static_cast<int32_t>(g.ld32(seg + 0xCu));
    setReg(ctx, 3, static_cast<uint32_t>(side));
    if (side == 0)
    {
        g.st32(seg + 0xCu, 0);
        g.st32(seg + 0x14u, seg);
        retVoid(ctx);
        return;
    }
    if (side == 1 || side == -1)
    {
        g.st32(seg + 0x14u, side == 1 ? seg : 0u);
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    Frame f(ctx, 0x50);
    g.st64(f.at(0x10u), reg64(ctx, 31)); // the prologue's saves, which 0x1F24F8 sees next to the point
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x30u), q[0]);
        g.st64(f.at(0x38u), q[1]);
        g.st64(f.at(0x20u), q[2]);
        g.st64(f.at(0x28u), q[3]);
    }
    g.stf(f.at(0x40u), ctx->f[20]);
    const uint32_t start = g.ld32(seg + 4u), end = g.ld32(seg + 8u);
    const float nx = g.ldf(plane), ny = g.ldf(plane + 4u), nz = g.ldf(plane + 8u), d = g.ldf(plane + 0xCu);
    const float ax = g.ldf(start + 4u), ay = g.ldf(start + 8u), az = g.ldf(start + 0xCu);
    const float bx = g.ldf(end + 4u), by = g.ldf(end + 8u), bz = g.ldf(end + 0xCu);
    const float distA = FPU_ADD_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(ax, nx), FPU_MUL_S(ay, ny)), FPU_MUL_S(az, nz)), d);
    const float distB = FPU_ADD_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(bx, nx), FPU_MUL_S(by, ny)), FPU_MUL_S(bz, nz)), d);
    const float t = FPU_DIV_S(FPU_NEG_S(distA), FPU_SUB_S(distB, distA));
    g.stf(f.at(0), FPU_ADD_S(FPU_MUL_S(FPU_SUB_S(bx, ax), t), ax));
    g.stf(f.at(4u), FPU_ADD_S(FPU_MUL_S(FPU_SUB_S(g.ldf(end + 8u), g.ldf(start + 8u)), t), g.ldf(start + 8u)));
    g.stf(f.at(8u), FPU_ADD_S(FPU_MUL_S(FPU_SUB_S(g.ldf(end + 0xCu), g.ldf(start + 0xCu)), t), g.ldf(start + 0xCu)));
    const uint32_t cut = call(rdram, ctx, runtime, 0x1F24F8u, {g.ld32(seg + 0x18u), f.at(0), end, start});
    g.st32(cut + 0x14u, 0);
    g.st32(cut + 0x10u, 0);
    ctx->f[0] = g.ldf(cut + 0x14u);
    const uint32_t part = FPU_C_OLE_S(ctx->f[0], distA)
        ? call(rdram, ctx, runtime, 0x1F2558u, {g.ld32(seg + 0x18u), g.ld32(seg + 4u), cut})
        : call(rdram, ctx, runtime, 0x1F2558u, {g.ld32(seg + 0x18u), cut, g.ld32(seg + 8u)});
    g.st32(seg + 0x14u, part);
    g.st32(part + 0xCu, 1);
    ret(ctx, part);
}
} // namespace fn_001f11d8

// ===== 0x1F1350 CloseEdgeGaps (was 001f1350_CloseEdgeGaps.cpp) =====
// 0x1F1350 CloseEdgeGaps(poly): walks the polygon's edge ids (+4 count, list at +0xC) as a ring; wherever an edge's
// end (+8) is not the next edge's start (+4), a new edge 0x1F2558(owner +0x4C, end, start) is inserted after it (the
// rest of the list moves up one, the count grows; the new edge's +0xC = 0). Returns how many were inserted.
// 0x50-byte frame: ra at +0, s3..s0 at +0x10..+0x40.
#include "ps2x_decomp.h"
namespace fn_001f1350 {
PS2X_DECOMP(0x1F1350, CloseEdgeGaps, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t poly = arg(ctx, 0);
    Frame f(ctx, 0x50);
    uint64_t s[8];
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 4; ++i)
    {
        g.st64(f.at(0x40u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x48u - 0x10u * i), s[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0), ra);
    setReg(ctx, 17, poly);
    setReg(ctx, 8, 0);
    int32_t count = static_cast<int32_t>(g.ld32(poly + 4u));
    setReg(ctx, 6, static_cast<uint32_t>(count));
    uint32_t added = 0;
    if (count > 0)
    {
        const uint32_t list = poly + 0xCu;
        setReg(ctx, 16, list);
        int32_t i = 0;
        do
        {
            const int32_t next = i + 1;
            const int32_t j = next % count;
            const uint32_t edge = g.ld32(list + static_cast<uint32_t>(i) * 4u);
            const uint32_t end = g.ld32(edge + 8u);
            const uint32_t nextEdge = g.ld32(list + static_cast<uint32_t>(j) * 4u);
            const uint32_t start = g.ld32(nextEdge + 4u);
            setReg(ctx, 18, static_cast<uint32_t>(next));
            setReg(ctx, 9, static_cast<uint32_t>(j));
            setReg(ctx, 10, static_cast<uint32_t>(i) * 4u);
            int32_t top = count - 1;
            if (end != start)
            {
                ++added;
                setReg(ctx, 19, added);
                // make room after i: entries top..i+1 move up one
                uint32_t p = list + static_cast<uint32_t>(top) * 4u;
                bool more = i < top;
                setReg(ctx, 2, more ? 1u : 0u);
                while (more)
                {
                    const uint32_t v = g.ld32(p);
                    --top;
                    more = i < top;
                    g.st32(p + 4u, v);
                    setReg(ctx, 2, v);
                    p -= 4u;
                    setReg(ctx, 4, p);
                }
                setReg(ctx, 3, more ? 1u : 0u);
                const uint32_t jNow = i < j ? static_cast<uint32_t>(j) + 1u : static_cast<uint32_t>(j);
                setReg(ctx, 7, i < j ? 1u : 0u);
                g.st32(poly + 4u, g.ld32(poly + 4u) + 1u);
                const uint32_t a = g.ld32(list + static_cast<uint32_t>(i) * 4u);
                const uint32_t b = g.ld32(list + jNow * 4u);
                setReg(ctx, 3, b);
                setReg(ctx, 2, a);
                setReg(ctx, 6, g.ld32(b + 4u));
                setReg(ctx, 5, g.ld32(a + 8u));
                setReg(ctx, 4, g.ld32(poly + 0x4Cu));
                call(rdram, ctx, runtime, 0x1F2558u);
                const uint32_t made = reg(ctx, 2);
                setReg(ctx, 3, list + static_cast<uint32_t>(next) * 4u);
                g.st32(list + static_cast<uint32_t>(next) * 4u, made);
                g.st32(made + 0xCu, 0);
            }
            else
            {
                setReg(ctx, 2, nextEdge + 0u); // overwritten below
                setReg(ctx, 3, nextEdge);
                setReg(ctx, 4, start);
                setReg(ctx, 5, end);
                setReg(ctx, 7, static_cast<uint32_t>(j));
                setReg(ctx, 6, static_cast<uint32_t>(top));
            }
            count = static_cast<int32_t>(g.ld32(poly + 4u));
            setReg(ctx, 6, static_cast<uint32_t>(count));
            i = next;
            setReg(ctx, 8, static_cast<uint32_t>(i));
            setReg(ctx, 2, static_cast<uint32_t>(i + 1));
        } while (i < count);
    }
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, ra);
    ret(ctx, added);
}
} // namespace fn_001f1350

// ===== 0x1F1478 SplitPolygonEdges (was 001f1478_SplitPolygonEdges.cpp) =====
// 0x1F1478 SplitPolygonEdges(poly): tidies a polygon after a plane cut. Its edges (+4 count, ids at +0xC) carry a
// side flag at +0xC (1, 2 or -1). Under 3 edges, or no edge flagged 1 or 2: the polygon is unlinked from its owner's
// list (+0x4C owner, list at owner+0x2718, next +0) and pushed on the owner's free list (+0x1D10): -1. Edges flagged 1
// but none 2 or -1: 0. Otherwise each edge whose end (+8) meets neither end of the next edge is turned round (+4 / +8
// swapped); each edge is replaced by its cut twin (+0x14: none -> dropped; a twin whose start differs from the edge's
// start and whose end differs too is turned round as well); the list is compacted. Under 2 edges left: released as
// above (-1), else 0x1F1350(poly) closes the gaps: 0.
// The original keeps everything in registers (no frame but ra); the values it leaves are mirrored.
#include "ps2x_decomp.h"
namespace fn_001f1478 {
PS2X_DECOMP(0x1F1478, SplitPolygonEdges, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const uint64_t poly64 = reg64(ctx, 4);
    const uint32_t poly = static_cast<uint32_t>(poly64);
    Frame f(ctx, 0x10);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0), ra);
    // the registers the original works in, from their values on entry
    uint64_t v0 = reg64(ctx, 2), v1 = reg64(ctx, 3), a0 = poly64, a1 = reg64(ctx, 5), a2 = reg64(ctx, 6),
             a3 = reg64(ctx, 7), t1 = reg64(ctx, 9), t2 = reg64(ctx, 10);
    uint64_t t3 = 0, t4 = 0, t5 = 0; // edges flagged 2, -1, 1
    const auto leave = [&](uint64_t result) {
        setReg64(ctx, 3, v1);
        setReg64(ctx, 4, a0);
        setReg64(ctx, 5, a1);
        setReg64(ctx, 6, a2);
        setReg64(ctx, 7, a3);
        setReg64(ctx, 8, poly64);
        setReg64(ctx, 9, t1);
        setReg64(ctx, 10, t2);
        setReg64(ctx, 11, t3);
        setReg64(ctx, 12, t4);
        setReg64(ctx, 13, t5);
        setReg64(ctx, 2, result);
        setReg64(ctx, 31, ra);
        retVoid(ctx);
    };
    // unlink from the owner's list, push on its free list; -1
    const auto release = [&]() {
        const uint32_t owner = g.ld32(poly + 0x4Cu);
        const uint32_t head = g.ld32(owner + 0x2718u);
        if (head == poly)
            g.st32(owner + 0x2718u, g.ld32(poly));
        else
        {
            uint32_t p = head;
            while (g.ld32(p) != poly)
                p = g.ld32(p);
            g.st32(p, g.ld32(poly));
        }
        const uint32_t own = g.ld32(poly + 0x4Cu);
        const uint32_t freeHead = g.ld32(own + 0x1D10u);
        g.st32(poly, freeHead);
        g.st32(own + 0x1D10u, poly);
        v1 = sx(freeHead);
        a0 = sx(own);
        leave(~0ull);
    };
    const uint32_t list = poly + 0xCu;
    // count the side flags
    int64_t n = static_cast<int64_t>(sx(g.ld32(poly + 4u)));
    if (n > 0)
    {
        t2 = static_cast<uint64_t>(n);
        t1 = sx(list);
        do
        {
            const uint64_t flag = sx(g.ld32(g.ld32(static_cast<uint32_t>(t1)) + 0xCu));
            a1 = sx(static_cast<uint32_t>(t3) + 1u);
            a2 = sx(static_cast<uint32_t>(t4) + 1u);
            a3 = sx(static_cast<uint32_t>(t5) + 1u);
            t1 = sx(static_cast<uint32_t>(t1) + 4u);
            t2 = sx(static_cast<uint32_t>(t2) - 1u);
            a0 = flag ^ 1u;
            v1 = flag ^ 2u;
            v0 = ~flag;
            if (v1 == 0)
                t3 = a1;
            if (v0 == 0)
                t4 = a2;
            if (a0 == 0)
                t5 = a3;
        } while (t2 != 0);
    }
    const int32_t count = static_cast<int32_t>(g.ld32(poly + 4u));
    v1 = sx(static_cast<uint32_t>(count));
    if (count < 3 || (t5 == 0 && t3 == 0))
    {
        release();
        return;
    }
    if (t5 != 0 && t4 == 0 && t3 == 0)
    {
        leave(0);
        return;
    }
    // turn round each edge that does not meet the next one
    a1 = v1;
    if (count > 0)
    {
        a0 = 0;
        t1 = sx(list);
        do
        {
            const uint32_t i = static_cast<uint32_t>(a0), next = i + 1u;
            const uint32_t j = static_cast<uint32_t>(static_cast<int32_t>(next) % static_cast<int32_t>(a1));
            a0 = sx(list + i * 4u);
            a3 = sx(next);
            const uint32_t edge = g.ld32(static_cast<uint32_t>(a0));
            const uint32_t end = g.ld32(edge + 8u);
            a1 = sx(edge);
            a2 = sx(end);
            const uint32_t nextEdge = g.ld32(list + j * 4u);
            v1 = sx(nextEdge);
            v0 = sx(g.ld32(nextEdge + 4u));
            if (end != static_cast<uint32_t>(v0))
            {
                v0 = sx(g.ld32(nextEdge + 8u));
                if (end != static_cast<uint32_t>(v0))
                {
                    v0 = sx(g.ld32(edge + 4u));
                    g.st32(edge + 8u, static_cast<uint32_t>(v0));
                    v1 = sx(g.ld32(static_cast<uint32_t>(a0)));
                    g.st32(static_cast<uint32_t>(v1) + 4u, end);
                }
            }
            a1 = sx(g.ld32(poly + 4u));
            a0 = a3;
            v0 = static_cast<int32_t>(a0) < static_cast<int32_t>(a1) ? 1u : 0u;
            v1 = a1;
        } while (v0 != 0);
    }
    // each edge becomes its cut twin (+0x14), or is dropped
    t2 = 0;
    if (static_cast<int64_t>(v1) > 0)
    {
        a3 = sx(list);
        do
        {
            a0 = sx(g.ld32(static_cast<uint32_t>(a3)));
            const uint32_t edge = static_cast<uint32_t>(a0);
            v1 = sx(g.ld32(edge + 0x14u));
            const uint32_t twin = static_cast<uint32_t>(v1);
            v0 = 0;
            if (v1 != 0)
            {
                if (v1 == a0)
                    v0 = a0;
                else
                {
                    v0 = sx(g.ld32(edge + 4u));
                    a2 = sx(g.ld32(twin + 4u));
                    if (v0 == a2)
                        v0 = v1;
                    else
                    {
                        v0 = sx(g.ld32(edge + 8u));
                        a1 = sx(g.ld32(twin + 8u));
                        if (v0 == a1)
                            v0 = v1;
                        else
                        {
                            g.st32(twin + 4u, static_cast<uint32_t>(a1));
                            g.st32(g.ld32(edge + 0x14u) + 8u, static_cast<uint32_t>(a2));
                            v0 = sx(g.ld32(edge + 0x14u));
                        }
                    }
                }
            }
            g.st32(static_cast<uint32_t>(a3), static_cast<uint32_t>(v0));
            t2 = sx(static_cast<uint32_t>(t2) + 1u);
            v0 = static_cast<int32_t>(t2) < static_cast<int32_t>(g.ld32(poly + 4u)) ? 1u : 0u;
            a3 = sx(static_cast<uint32_t>(a3) + 4u);
        } while (v0 != 0);
    }
    // compact the list (drop the zeros)
    a3 = 0;
    a1 = 0;
    if (static_cast<int32_t>(g.ld32(poly + 4u)) > 0)
    {
        a2 = sx(list);
        t1 = a2;
        do
        {
            a0 = sx(g.ld32(static_cast<uint32_t>(a2)));
            g.st32(list + static_cast<uint32_t>(a1) * 4u, static_cast<uint32_t>(a0));
            v1 = sx(static_cast<uint32_t>(a1) + 1u);
            a3 = sx(static_cast<uint32_t>(a3) + 1u);
            if (a0 != 0)
                a1 = v1;
            a2 = sx(static_cast<uint32_t>(a2) + 4u);
        } while (static_cast<int32_t>(a3) < static_cast<int32_t>(g.ld32(poly + 4u)));
    }
    g.st32(poly + 4u, static_cast<uint32_t>(a1));
    if (static_cast<int64_t>(a1) < 2)
    {
        release();
        return;
    }
    // the callee sees what the loops left in the registers
    setReg64(ctx, 2, static_cast<int64_t>(a1) < 2 ? 1u : 0u);
    setReg64(ctx, 3, v1);
    setReg64(ctx, 5, a1);
    setReg64(ctx, 6, a2);
    setReg64(ctx, 7, a3);
    setReg64(ctx, 8, poly64);
    setReg64(ctx, 9, t1);
    setReg64(ctx, 10, t2);
    setReg64(ctx, 11, t3);
    setReg64(ctx, 12, t4);
    setReg64(ctx, 13, t5);
    setReg64(ctx, 4, poly64);
    call(rdram, ctx, runtime, 0x1F1350u);
    setReg64(ctx, 31, ra);
    ret(ctx, 0);
}
} // namespace fn_001f1478

// ===== 0x1F1768 Sweep_1F1768 (was 001f1768_Sweep_1F1768.cpp) =====
// 0x1F1768 Sweep_1F1768(mgr): walks mgr's two lists of live nodes (+0x271C, linked by +0; +0x2720 likewise); each
// node that 0x1F23D0(mgr, node) (first list) or 0x1F2420(mgr, node) (second list) says is finished (0) is unlinked
// from its owner's own list (owner +0x18: its +0x271C; owner +0x1C: its +0x2720) and pushed on that owner's free
// list (+0x808 for the first kind, +0 for the second).
#include "ps2x_decomp.h"
namespace fn_001f1768 {
PS2X_DECOMP(0x1F1768, Sweep_1F1768, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mgr = arg(ctx, 0);
    auto sweep = [&](uint32_t headAt, uint32_t check, uint32_t ownerAt, uint32_t freeAt)
    {
        uint32_t next = g.ld32(mgr + headAt);
        while (next != 0)
        {
            const uint32_t node = next;
            next = g.ld32(node);
            if (call(rdram, ctx, runtime, check, {mgr, node}) != 0)
                continue;
            const uint32_t owner = g.ld32(node + ownerAt);
            uint32_t p = g.ld32(owner + headAt);
            setReg(ctx, 2, p);
            if (p == node)
                g.st32(owner + headAt, g.ld32(node));
            else
            {
                while (g.ld32(p) != node)
                    p = g.ld32(p);
                g.st32(p, g.ld32(node));
                setReg(ctx, 4, g.ld32(node));
            }
            const uint32_t own = g.ld32(node + ownerAt);
            const uint32_t freeHead = g.ld32(own + freeAt);
            setReg(ctx, 2, freeHead);
            setReg(ctx, 3, own);
            g.st32(node, freeHead);
            g.st32(own + freeAt, node);
        }
    };
    sweep(0x271Cu, 0x1F23D0u, 0x18u, 0x808u);
    sweep(0x2720u, 0x1F2420u, 0x1Cu, 0u);
    retVoid(ctx);
}
} // namespace fn_001f1768

// ===== 0x1F18B8 BuildMesh_1F18B8 (was 001f18b8_BuildMesh_1F18B8.cpp) =====
// 0x1F18B8 BuildMesh_1F18B8(mesh, verts, &vertCount, indices, &indexCount): writes the points of the list +0x2720
// (next +0, position +4..+0xC) as 0x24-byte vertices (position, then colour 0xFFFFFFFF at +0xC) and numbers them
// (+0x18). For every polygon of the list +0x2718 (next +0, edge count +4, edges from +0xC; an edge has its two
// points at +4 / +8) it first turns each edge to follow the one before (swaps an edge's points when its end is
// not a point of the next edge), then writes a fan of triangles (u16 point numbers: first, k+2, k+1).
// vertCount = the points, indexCount = 3 * the sum of (edges - 2). The registers it leaves are mirrored.
// registers as the game leaves them
#include "ps2x_decomp.h"
namespace fn_001f18b8 {
PS2X_DECOMP(0x1F18B8, BuildMesh_1F18B8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mesh = arg(ctx, 0), countOut = arg(ctx, 2), indexOut = arg(ctx, 4);
    uint32_t verts = arg(ctx, 1), indices = arg(ctx, 3);
    Frame f(ctx, 0x10);
    uint32_t points = 0;
    for (uint32_t p = g.ld32(mesh + 0x2720u); p != 0; p = g.ld32(p))
        ++points;
    int32_t triangles = 0;
    uint32_t lastEdges = 0;
    for (uint32_t poly = g.ld32(mesh + 0x2718u); poly != 0; poly = g.ld32(poly))
    {
        lastEdges = g.ld32(poly + 4u);
        triangles += static_cast<int32_t>(lastEdges) - 2;
    }
    g.st32(countOut, points);
    g.st32(indexOut, static_cast<uint32_t>(triangles * 3));
    uint32_t v0 = 0, v1 = lastEdges, a0 = mesh, a2 = 0, t1 = 0, t2 = static_cast<uint32_t>(triangles);
    uint64_t t0 = 0;
    uint32_t number = 0;
    for (uint32_t p = g.ld32(mesh + 0x2720u); p != 0; p = g.ld32(p), ++number)
    {
        const uint32_t x = g.ld32(p + 4u), y = g.ld32(p + 8u), z = g.ld32(p + 0xCu);
        g.st32(f.at(0), x);
        g.st32(f.at(4u), y);
        g.st32(f.at(8u), z);
        g.st32(verts, x);
        g.st32(verts + 4u, y);
        g.st32(verts + 8u, z);
        g.st32(verts + 0xCu, 0xFFFFFFFFu); // colour: four 0xFF bytes
        g.st32(p + 0x18u, number);
        std::memcpy(&ctx->f[0], &z, 4);
        std::memcpy(&ctx->f[1], &y, 4);
        t1 = z;
        v1 = 0xFFu;
        verts += 0x24u;
    }
    if (number != 0)
        setReg(ctx, 5, verts + 0xCu);
    a2 = number;
    uint32_t a1 = 0;
    bool anyPoly = false;
    for (uint32_t poly = g.ld32(mesh + 0x2718u); poly != 0; poly = g.ld32(poly))
    {
        anyPoly = true;
        const uint32_t edges = poly + 0xCu;
        const int32_t n = static_cast<int32_t>(g.ld32(poly + 4u));
        a1 = static_cast<uint32_t>(n);
        v1 = a1;
        if (n >= 2)
        {
            for (int32_t i = 0; i < n; ++i)
            {
                const uint32_t at = edges + static_cast<uint32_t>(i) * 4u;
                const uint32_t edge = g.ld32(at);
                const uint32_t end = g.ld32(edge + 8u);
                const uint32_t next = g.ld32(edges + static_cast<uint32_t>((i + 1) % n) * 4u);
                if (end != g.ld32(next + 4u) && end != g.ld32(next + 8u))
                {
                    g.st32(edge + 8u, g.ld32(edge + 4u));
                    g.st32(g.ld32(at) + 4u, end);
                }
                a2 = end;
                a1 = g.ld32(poly + 4u);
                v1 = a1;
                a0 = static_cast<uint32_t>(i + 1);
                t2 = a0;
            }
        }
        v0 = a1 - 2u;
        t1 = 0;
        if (static_cast<int32_t>(v0) > 0)
        {
            uint32_t fan = poly + 0x14u;
            do
            {
                const auto pointNumber = [&](uint32_t edge) { return g.ld16(g.ld32(edge + 4u) + 0x18u); };
                ++t1;
                g.st16(indices, pointNumber(g.ld32(poly + 0xCu)));
                a0 = pointNumber(g.ld32(fan - 4u));
                g.st16(indices + 4u, static_cast<uint16_t>(a0));
                a1 = g.ld32(fan);
                fan += 4u;
                v1 = pointNumber(a1);
                g.st16(indices + 2u, static_cast<uint16_t>(v1));
                indices += 6u;
                v0 = static_cast<int32_t>(t1) < static_cast<int32_t>(g.ld32(poly + 4u) - 2u) ? 1u : 0u;
            } while (v0 != 0);
            a2 = fan;
        }
    }
    setReg(ctx, 4, a0);
    setReg(ctx, 6, a2);
    setReg(ctx, 7, indices);
    if (anyPoly)
        setReg(ctx, 5, a1);
    else
        setReg(ctx, 2, 0);
    setReg64(ctx, 8, t0);
    setReg(ctx, 9, t1);
    setReg(ctx, 10, t2);
    setReg(ctx, 11, points);
    setReg(ctx, 3, v1);
    ret(ctx, anyPoly ? v0 : 0u);
}
} // namespace fn_001f18b8

// ===== 0x1F1A90 SplitByPlane_1F1A90 (was 001f1a90_SplitByPlane_1F1A90.cpp) =====
// 0x1F1A90 SplitByPlane_1F1A90(mesh, plane): for each vertex in the list +0x2720 (next at +0, position +4..+0xC)
// stores its distance to the plane (nx, ny, nz, d) at +0x14 and its side at +0x10 (1 above, 0 on it, -1 below or
// NaN), counting the vertices more than 0.005 above and below. For each edge in the list +0x271C (next at +0, ends
// +4 / +8) normalizes the end-to-end vector on the stack (0x24EA20) and sets +0xC = the ends' side (the other's when
// one is 0, 2 when they differ). Returns 1 when all vertices are above (or none are below), -1 when all are below
// (or some are below and none above), else 0.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001f1a90 {
PS2X_DECOMP(0x1F1A90, SplitByPlane_1F1A90, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mesh = arg(ctx, 0), plane = arg(ctx, 1);
    Frame f(ctx, 0x90);
    {
        uint64_t q[14];
        std::memcpy(q, &ctx->r[16], 112);
        const uint32_t offs[7] = {0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s6
        for (uint32_t k = 0; k < 7; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    int32_t total = 0, above = 0, below = 0, under = 0, over = 0;
    const float eps = asFloat(0x3BA3D70Au);
    for (uint32_t v = g.ld32(mesh + 0x2720u); v != 0; v = g.ld32(v), ++total)
    {
        setReg(ctx, 7, 1);
        setReg(ctx, 6, 0xFFFFFFFFu);
        const float y = FPU_MUL_S(g.ldf(v + 8u), g.ldf(plane + 4u));
        const float x = FPU_MUL_S(g.ldf(v + 4u), g.ldf(plane));
        const float z = FPU_MUL_S(g.ldf(v + 0xCu), g.ldf(plane + 8u));
        const float d = g.ldf(plane + 0xCu);
        const float dist = FPU_ADD_S(FPU_ADD_S(FPU_ADD_S(x, y), z), d);
        g.stf(v + 0x14u, dist);
        if (setCC(ctx, FPU_C_EQ_S(dist, 0.0f)))
            g.st32(v + 0x10u, 0);
        else if (setCC(ctx, FPU_C_LT_S(0.0f, dist)))
        {
            g.st32(v + 0x10u, 1);
            ++over;
        }
        else
        {
            g.st32(v + 0x10u, 0xFFFFFFFFu);
            ++under;
        }
        if (setCC(ctx, FPU_C_LT_S(0.0f, FPU_ADD_S(dist, eps))))
            ++above;
        const float low = FPU_SUB_S(dist, eps);
        if (setCC(ctx, FPU_C_LT_S(low, 0.0f)))
            ++below;
        ctx->f[0] = low;
        ctx->f[1] = dist;
        ctx->f[2] = eps;
        ctx->f[3] = 0.0f;
        ctx->f[4] = d;
        ctx->f[5] = 0.0f;
    }
    const uint32_t dir = f.at(0);
    for (uint32_t e = g.ld32(mesh + 0x271Cu); e != 0; e = g.ld32(e))
    {
        for (uint32_t k = 4u; k <= 0xCu; k += 4u)
            g.stf(dir + k - 4u, FPU_SUB_S(g.ldf(g.ld32(e + 8u) + k), g.ldf(g.ld32(e + 4u) + k)));
        call(rdram, ctx, runtime, 0x24EA20u, {dir, dir});
        const uint32_t sideB = g.ld32(g.ld32(e + 4u) + 0x10u);
        const uint32_t sideA = g.ld32(g.ld32(e + 8u) + 0x10u);
        if (sideB == 0)
            g.st32(e + 0xCu, sideA);
        else if (sideA == 0)
            g.st32(e + 0xCu, sideB);
        else
            g.st32(e + 0xCu, sideA != sideB ? 2u : sideA);
    }
    int32_t result;
    if (above == total)
        result = 1;
    else if (below == total)
        result = -1;
    else if (under != 0)
        result = over != 0 ? 0 : -1;
    else
        result = 1;
    ret(ctx, static_cast<uint32_t>(result));
}
} // namespace fn_001f1a90

// ===== 0x1F1C98 CutByPlane (was 001f1c98_CutByPlane.cpp) =====
// 0x1F1C98 CutByPlane(mesh, plane): cuts a mesh's polygons by a plane and rebuilds the cap polygons from the cut
// edges. mesh+0x2720 == 0: -1. Counts calls in 0x33E964, then 0x1F1A90(mesh, plane): 1 -> 0; -1 -> every polygon
// on mesh+0x2718 (next +0, owner +0x4C) goes back to its owner's free list +0x1D10, 0x1F1768(mesh), -2. Otherwise
// each edge on mesh+0x271C is clipped (0x1F11D8(edge, plane)) and each polygon split (0x1F1478(poly, plane); below
// -99 returns -100), 0x1F1768(mesh); edge use counts +0x10 are rebuilt from the polygons' edge lists (+4 count,
// +0xC ids), and the edges used once (their ends +4 / +8 swapped) are chained into new polygons: a polygon comes
// from the free list or the pool at mesh+0x1D14 (0x50 bytes, count mesh+0x2714), is pushed on mesh+0x2718 with
// capacity 0x10, and collects edge ids from 0x1F2558(owner, a, b) (the largest count kept in 0x33E960) until the
// chain closes; closed polygons under 3 edges are released (a polygon still open at the end too). Returns 0.
// 0xC0-byte frame: the once-used edges at +0 (up to 16), ra at +0x40, s6..s0 at +0x50..+0xB0.
#include "ps2x_decomp.h"
namespace fn_001f1c98 {
PS2X_DECOMP(0x1F1C98, CutByPlane, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mesh = arg(ctx, 0), plane = arg(ctx, 1);
    Frame f(ctx, 0xC0);
    const uint32_t sp = f.at(0);
    uint64_t s[14];
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 7; ++i)
    {
        g.st64(f.at(0xB0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0xB8u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x40u), reg64(ctx, 31));
    const auto finish = [&](uint32_t v0) {
        std::memcpy(&ctx->r[16], s, sizeof s);
        setReg64(ctx, 31, g.ldu64(f.at(0x40u)));
        ret(ctx, v0);
    };
    // unlink a polygon from its owner's list and push it on the owner's free list; true when it was not the head
    const auto release = [&](uint32_t poly) {
        const uint32_t owner = g.ld32(poly + 0x4Cu);
        const uint32_t head = g.ld32(owner + 0x2718u);
        bool walked = false;
        if (head == poly)
            g.st32(owner + 0x2718u, g.ld32(poly));
        else
        {
            uint32_t p = head;
            while (g.ld32(p) != poly)
                p = g.ld32(p);
            g.st32(p, g.ld32(poly));
            walked = true;
        }
        g.st32(poly, g.ld32(g.ld32(poly + 0x4Cu) + 0x1D10u));
        g.st32(g.ld32(poly + 0x4Cu) + 0x1D10u, poly);
        return walked;
    };
    if (g.ld32(mesh + 0x2720u) == 0)
    {
        finish(0xFFFFFFFFu);
        return;
    }
    g.st32(0x33E964u, g.ld32(0x33E964u) + 1u);
    call(rdram, ctx, runtime, 0x1F1A90u, {mesh, plane});
    const int32_t split = static_cast<int32_t>(static_cast<uint32_t>(reg64(ctx, 2)));
    if (split == 1)
    {
        finish(0);
        return;
    }
    if (split == -1)
    {
        while (g.ld32(mesh + 0x2718u) != 0)
        {
            const uint32_t poly = g.ld32(mesh + 0x2718u);
            const uint32_t next = g.ld32(poly);
            if (release(poly))
                setReg(ctx, 5, next);
        }
        call(rdram, ctx, runtime, 0x1F1768u, {mesh});
        finish(0xFFFFFFFEu);
        return;
    }
    for (uint32_t e = g.ld32(mesh + 0x271Cu); e != 0; e = g.ld32(e))
        call(rdram, ctx, runtime, 0x1F11D8u, {e, plane});
    for (uint32_t poly = g.ld32(mesh + 0x2718u); poly != 0;)
    {
        const uint32_t next = g.ld32(poly);
        call(rdram, ctx, runtime, 0x1F1478u, {poly, plane});
        if (static_cast<int32_t>(static_cast<uint32_t>(reg64(ctx, 2))) < -0x63)
        {
            finish(0xFFFFFF9Cu);
            return;
        }
        poly = next;
    }
    call(rdram, ctx, runtime, 0x1F1768u, {mesh});
    for (uint32_t e = g.ld32(mesh + 0x271Cu); e != 0; e = g.ld32(e))
        g.st32(e + 0x10u, 0);
    for (uint32_t poly = g.ld32(mesh + 0x2718u); poly != 0; poly = g.ld32(poly))
        for (int32_t k = 0; k < static_cast<int32_t>(g.ld32(poly + 4u)); ++k)
        {
            const uint32_t e = g.ld32(poly + 0xCu + static_cast<uint32_t>(k) * 4u);
            g.st32(e + 0x10u, g.ld32(e + 0x10u) + 1u);
        }
    int32_t once = 0;
    for (uint32_t e = g.ld32(mesh + 0x271Cu); e != 0; e = g.ld32(e))
        if (g.ld32(e + 0x10u) == 1u)
            ++once;
    if (once == 0)
    {
        finish(0);
        return;
    }
    once = 0;
    for (uint32_t e = g.ld32(mesh + 0x271Cu); e != 0; e = g.ld32(e))
        if (g.ld32(e + 0x10u) == 1u)
        {
            g.st32(sp + static_cast<uint32_t>(once) * 4u, e);
            ++once;
            const uint32_t a = g.ld32(e + 4u), b = g.ld32(e + 8u);
            g.st32(e + 8u, a);
            g.st32(e + 4u, b);
        }

    uint32_t poly = 0, start = 0, end = 0;
    const auto addEdge = [&](uint32_t a, uint32_t b) {
        setReg(ctx, 7, end);
        call(rdram, ctx, runtime, 0x1F2558u, {g.ld32(poly + 0x4Cu), a, b});
        const uint32_t id = static_cast<uint32_t>(reg64(ctx, 2));
        const uint32_t n = g.ld32(poly + 4u);
        if (static_cast<int32_t>(g.ld32(0x33E960u)) < static_cast<int32_t>(n))
            g.st32(0x33E960u, n);
        const uint32_t list = poly + 0xCu;
        g.st32(list + (g.ld32(poly + 4u) << 2), id);
        uint32_t at = 0;
        for (uint32_t p = list; g.ld32(p) != id; p += 4u)
            ++at;
        if (at == g.ld32(poly + 4u))
            g.st32(poly + 4u, at + 1u);
    };
    bool changed;
    do
    {
        changed = false;
        for (int32_t i = 0; i < once; ++i)
        {
            const uint32_t slot = sp + static_cast<uint32_t>(i) * 4u;
            const uint32_t e = g.ld32(slot);
            if (e == 0)
                continue;
            if (poly == 0)
            {
                uint32_t fresh = g.ld32(mesh + 0x1D10u);
                if (fresh != 0)
                    g.st32(mesh + 0x1D10u, g.ld32(fresh));
                else
                {
                    const uint32_t used = g.ld32(mesh + 0x2714u);
                    fresh = mesh + used * 0x50u + 0x1D14u;
                    g.st32(mesh + 0x2714u, used + 1u);
                }
                g.st32(fresh + 0x4Cu, mesh);
                g.st32(fresh, g.ld32(mesh + 0x2718u));
                g.st32(mesh + 0x2718u, fresh);
                g.st32(fresh + 8u, 0x10u);
                g.st32(fresh + 4u, 0);
                poly = fresh;
                if (g.ld32(e + 4u) != g.ld32(e + 8u))
                    addEdge(g.ld32(e + 4u), g.ld32(e + 8u));
                g.st32(slot, 0);
                changed = true;
                end = g.ld32(e + 8u);
                start = g.ld32(e + 4u);
                continue;
            }
            const uint32_t a = g.ld32(e + 4u);
            if (a == end)
            {
                if (end != g.ld32(e + 8u))
                    addEdge(end, g.ld32(e + 8u));
                g.st32(slot, 0);
                changed = true;
                end = g.ld32(e + 8u);
            }
            else if (g.ld32(e + 8u) == end)
            {
                addEdge(a, end);
                g.st32(slot, 0);
                changed = true;
                end = g.ld32(e + 4u);
            }
            // the closing test runs after every step on an open polygon, joined or not
            if (end != start)
                continue;
            changed = true;
            if (static_cast<int32_t>(g.ld32(poly + 4u)) >= 3)
            {
                poly = 0;
                continue;
            }
            release(poly); // the polygon pointer is kept, as the original does
        }
    } while (changed);
    if (poly != 0)
        release(poly);
    finish(0);
}
} // namespace fn_001f1c98

// ===== 0x1F2280 AddUnique_1F2558 (was 001f2280_AddUnique_1F2558.cpp) =====
// 0x1F2280 AddUnique_1F2558(obj, a, b): 0 if a == b (whole registers); else id = 0x1F2558(obj+0x4C, a, b); the
// largest obj+4 seen is kept at 0x33E960; id is written at list[count] (list = obj+0xC, count = obj+4), then
// searched from list[0]: when it was not already there (found at index count), count += 1. Returns id.
#include "ps2x_decomp.h"
namespace fn_001f2280 {
PS2X_DECOMP(0x1F2280, AddUnique_1F2558, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t o = arg(ctx, 0);
    if (reg64(ctx, 5) == reg64(ctx, 6))
        return ret(ctx, 0);
    setReg(ctx, 4, g.ld32(o + 0x4Cu));
    call(rdram, ctx, runtime, 0x1F2558u);
    const uint64_t id = reg64(ctx, 2);
    const uint32_t c = g.ld32(o + 4u);
    if (static_cast<int32_t>(g.ld32(0x33E960u)) < static_cast<int32_t>(c))
        g.st32(0x33E960u, c);
    const uint32_t list = o + 0xCu;
    g.st32(list + (g.ld32(o + 4u) << 2), static_cast<uint32_t>(id));
    uint32_t k = 0;
    if (sext(g.ld32(list)) != id)
    {
        uint32_t p = list;
        do
        {
            p += 4u;
            ++k;
        } while (sext(g.ld32(p)) != id);
    }
    if (k == g.ld32(o + 4u))
        g.st32(o + 4u, k + 1u);
    setReg64(ctx, 2, id);
    retVoid(ctx);
}
} // namespace fn_001f2280

// ===== 0x1F2330 ResetBuffers (was 001f2330_ResetBuffers.cpp) =====
// 0x1F2330 ResetBuffers(obj): zeroes obj+0, +0x804, +0x808, +0x1D0C, +0x1D10, +0x2714 to +0x2720.
#include "ps2x_decomp.h"
namespace fn_001f2330 {
PS2X_DECOMP(0x1F2330, ResetBuffers, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x2718, 0);
    g.st32(obj + 0x271C, 0);
    g.st32(obj + 0x2720, 0);
    g.st32(obj, 0);
    g.st32(obj + 0x804, 0);
    g.st32(obj + 0x808, 0);
    g.st32(obj + 0x1D0C, 0);
    g.st32(obj + 0x1D10, 0);
    g.st32(obj + 0x2714, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_001f2330

// ===== 0x1F2360 DtorKeepMaxima_33E954 (was 001f2360_DtorKeepMaxima_33E954.cpp) =====
// 0x1F2360 DtorKeepMaxima_33E954(obj, flags): the three high-water marks at 0x33E954, 0x33E958 and 0x33E95C (int)
// are raised to obj+0x804, obj+0x1D0C and obj+0x2714 when those are bigger; then obj is freed (0x2022E0) when bit 0
// of flags is set.
#include "ps2x_decomp.h"
namespace fn_001f2360 {
PS2X_DECOMP(0x1F2360, DtorKeepMaxima_33E954, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    auto keepMax = [&](uint32_t mark, uint32_t field) {
        const int32_t v = static_cast<int32_t>(g.ld32(obj + field));
        if (static_cast<int32_t>(g.ld32(mark)) < v)
            g.st32(mark, static_cast<uint32_t>(v));
    };
    keepMax(0x33E954u, 0x804u);
    keepMax(0x33E958u, 0x1D0Cu);
    keepMax(0x33E95Cu, 0x2714u);
    setReg(ctx, 6, 0x340000u); // a2 still holds the marks' upper half, as in the game
    setReg64(ctx, 2, reg64(ctx, 5) & 1u);
    if (reg64(ctx, 2) != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_001f2360

// ===== 0x1F23D0 CountKeyInBlocks2718 (was 001f23d0_CountKeyInBlocks2718.cpp) =====
// 0x1F23D0 CountKeyInBlocks2718(obj, key): blocks in the list at obj+0x2718 are {next, n, ?, words[n]}; counts the
// words equal to key over all blocks (compared with the whole 64-bit key register; blocks with n <= 0 skipped).
#include "ps2x_decomp.h"
namespace fn_001f23d0 {
PS2X_DECOMP(0x1F23D0, CountKeyInBlocks2718, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t key = reg64(ctx, 5);
    uint32_t count = 0;
    for (uint32_t b = g.ld32(arg(ctx, 0) + 0x2718u); b != 0;)
    {
        const uint32_t n = g.ld32(b + 4u);
        const uint32_t next = g.ld32(b);
        if (static_cast<int32_t>(n) > 0)
        {
            uint32_t p = b + 0xCu;
            for (uint32_t k = n; k != 0; --k, p += 4)
                if (sext(g.ld32(p)) == key)
                    ++count;
        }
        b = next;
    }
    ret(ctx, count);
}
} // namespace fn_001f23d0

// ===== 0x1F2420 CountKeyInList271C (was 001f2420_CountKeyInList271C.cpp) =====
// 0x1F2420 CountKeyInList271C(obj, key): walks the list at obj+0x271C (next at +0) and counts the words +4 and +8
// equal to key (each one counts; compared with the whole 64-bit key register, as the game's xor does).
#include "ps2x_decomp.h"
namespace fn_001f2420 {
PS2X_DECOMP(0x1F2420, CountKeyInList271C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t key = reg64(ctx, 5);
    uint32_t n = 0;
    for (uint32_t p = g.ld32(arg(ctx, 0) + 0x271Cu); p != 0;)
    {
        const uint64_t w4 = sext(g.ld32(p + 4u)), w8 = sext(g.ld32(p + 8u));
        p = g.ld32(p);
        if (w4 == key)
            ++n;
        if (w8 == key)
            ++n;
    }
    ret(ctx, n);
}
} // namespace fn_001f2420

// ===== 0x1F2460 FindNearOr1F24F8 (was 001f2460_FindNearOr1F24F8.cpp) =====
// 0x1F2460 FindNearOr1F24F8(obj, pos): the first node of the list at obj+0x2720 (next at +0) whose point (+4, +8,
// +0xC) is closer than 1e-4 (squared distance) to pos; if none, returns 0x1F24F8(obj, pos). The differences are kept
// on the stack (0x20-byte frame, return address +0x10).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001f2460 {
PS2X_DECOMP(0x1F2460, FindNearOr1F24F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t o = arg(ctx, 0), pos = arg(ctx, 1);
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    uint32_t node = g.ld32(o + 0x2720u);
    setReg(ctx, 2, node);
    if (node != 0)
    {
        const float px = g.ldf(pos), py = g.ldf(pos + 4u), pz = g.ldf(pos + 8u);
        float eps;
        {
            const uint32_t bits = 0x38D1B717u;
            std::memcpy(&eps, &bits, 4);
        }
        ctx->f[5] = px;
        ctx->f[4] = py;
        ctx->f[3] = pz;
        ctx->f[6] = eps;
        for (;;)
        {
            const float dx = FPU_SUB_S(g.ldf(node + 4u), px);
            g.stf(f.at(0), dx);
            const float dy = FPU_SUB_S(g.ldf(node + 8u), py);
            g.stf(f.at(4), dy);
            const float dz = FPU_SUB_S(g.ldf(node + 0xCu), pz);
            g.stf(f.at(8), dz);
            const float xx = FPU_MUL_S(dx, dx), yy = FPU_MUL_S(dy, dy), zz = FPU_MUL_S(dz, dz);
            const float d = FPU_ADD_S(FPU_ADD_S(xx, yy), zz);
            ctx->f[2] = d;
            ctx->f[1] = yy;
            ctx->f[0] = zz;
            if (FPU_C_OLT_S(d, eps))
                return retVoid(ctx);
            node = g.ld32(node);
            setReg(ctx, 2, node);
            if (node == 0)
                break;
        }
    }
    call(rdram, ctx, runtime, 0x1F24F8u);
    retVoid(ctx);
}
} // namespace fn_001f2460

// ===== 0x1F24F8 AllocEntry32 (was 001f24f8_AllocEntry32.cpp) =====
// 0x1F24F8 AllocEntry32(pool, src): takes a 32-byte entry from pool's free list (+0, next at +0) or else the next
// unused one (pool + 4 + n * 32, n = pool->+0x804 counted up), sets its owner (+0x1C = pool), copies the 12 bytes at
// src to its +4 and pushes it on the pool's used list (+0x2720, next at +0). Returns the entry.
#include "ps2x_decomp.h"
namespace fn_001f24f8 {
PS2X_DECOMP(0x1F24F8, AllocEntry32, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0), src = arg(ctx, 1);
    uint32_t e = g.ld32(pool);
    if (e != 0)
        g.st32(pool, g.ld32(e));
    else
    {
        const uint32_t n = g.ld32(pool + 0x804);
        g.st32(pool + 0x804, n + 1);
        e = pool + n * 32 + 4;
    }
    g.st32(e + 0x1C, pool);
    uint8_t buf[12];
    for (uint32_t i = 0; i < 12; ++i)
        buf[i] = g.ld8(src + i);
    for (uint32_t i = 0; i < 12; ++i)
        g.st8(e + 4 + i, buf[i]);
    g.st32(e, g.ld32(pool + 0x2720));
    g.st32(pool + 0x2720, e);
    ret(ctx, e);
}
} // namespace fn_001f24f8

// ===== 0x1F2558 FindOrAddPair271C (was 001f2558_FindOrAddPair271C.cpp) =====
// 0x1F2558 FindOrAddPair271C(obj, a, b): looks for a node with (+4, +8) = (a, b) in the list at obj+0x271C (next at
// +0); one holding (b, a) is turned into (a, b). Returns the node; if there is none, takes one (from the free list at
// obj+0x808 when the word at obj+0 is non-zero, else the next of the 0x1C-byte nodes at obj+0x80C, counter at
// obj+0x1D0C), sets it to (a, b) with +0x18 = obj, pushes it on the list and returns it. a and b are compared as
// whole registers.
#include "ps2x_decomp.h"
namespace fn_001f2558 {
PS2X_DECOMP(0x1F2558, FindOrAddPair271C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    const uint64_t ka = reg64(ctx, 5), kb = reg64(ctx, 6);
    for (uint32_t n = g.ld32(obj + 0x271Cu); n != 0; n = g.ld32(n))
    {
        const uint64_t x = sext(g.ld32(n + 4u));
        if (x == ka && sext(g.ld32(n + 8u)) == kb)
            return ret(ctx, n);
        if (x == kb && sext(g.ld32(n + 8u)) == ka)
        {
            g.st32(n + 8u, b);
            g.st32(n + 4u, a);
            return ret(ctx, n);
        }
    }
    uint32_t n;
    if (g.ld32(obj) != 0)
    {
        n = g.ld32(obj + 0x808u);
        g.st32(obj + 0x808u, g.ld32(n));
    }
    else
    {
        const uint32_t k = g.ld32(obj + 0x1D0Cu);
        g.st32(obj + 0x1D0Cu, k + 1u);
        n = obj + (k * 0x1Cu + 0x80Cu);
    }
    g.st32(n + 4u, a);
    g.st32(n + 8u, b);
    g.st32(n + 0x18u, obj);
    g.st32(n, g.ld32(obj + 0x271Cu));
    g.st32(obj + 0x271Cu, n);
    ret(ctx, n);
}
} // namespace fn_001f2558

// ===== 0x1F2608 TakeBlock1D10 (was 001f2608_TakeBlock1D10.cpp) =====
// 0x1F2608 TakeBlock1D10(obj): takes a 0x50-byte block: the first of the free list at obj+0x1D10 (unlinked), or else
// the next unused one of the array at obj+0x1D14 (count at obj+0x2714, then incremented). The block gets {+0 next =
// the list at obj+0x2718 (it becomes the head), +4 = 0, +8 = 0x10, +0x4C = obj}. Returns the block.
#include "ps2x_decomp.h"
namespace fn_001f2608 {
PS2X_DECOMP(0x1F2608, TakeBlock1D10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t block = g.ld32(obj + 0x1D10u);
    if (block != 0)
        g.st32(obj + 0x1D10u, g.ld32(block));
    else
    {
        const uint32_t n = g.ld32(obj + 0x2714u);
        g.st32(obj + 0x2714u, n + 1u);
        block = obj + n * 0x50u + 0x1D14u;
    }
    g.st32(block + 0x4Cu, obj);
    g.st32(block, g.ld32(obj + 0x2718u));
    g.st32(obj + 0x2718u, block);
    g.st32(block + 8u, 0x10);
    g.st32(block + 4u, 0);
    ret(ctx, block);
}
} // namespace fn_001f2608

// ===== 0x1F2680 BeginMaterialPass (was 001f2680_BeginMaterialPass.cpp) =====
// 0x1F2680 BeginMaterialPass(obj): writes the GS setup for drawing one object into the packet at *0x6B412C and
// returns 1. The pass mode *0x33E970 (0-4, a jump table at 0x6A2010) with the flag *(obj->+0x2C->+8) picks the
// colour matrix (0: rows {255 or 127.5 (flag), same, 1, 255}; 3: four 0x80 words; else *0x33E978) and whether the
// texture state is set up (modes 0-2; 1, 2 and 4 with the flag and 3 without it end at once, returning 1; another
// mode keeps the caller's s8 for that). The transform is *0x33E974, else an identity on the stack (whose word +0xC
// only gets bits 0x20003 or-ed in and +0x1C/+0x2C/+0x3C are what the stack holds); 0 colour matrix -> the transform.
// Texture state (obj+0x40 -> texture, its raster at +0): 0x246A20(texture->+0); *0x6B4134 = raster format (+0x23
// low nibble) 1 or 5; a new raster is bound (0x246AF8(raster, 0), bit 0x10 of *0x6B3510) and remembered at
// *0x6B4138; the filter bits 0x1E0 of *0x6B34F8 from texture+0x50 (6/5/4/3/2 -> 0x160/0xC0/0x120/0x80/0x60), the wrap
// words of *0x6B34F0 from its nibbles 0xF00 / 0xF000 (3 -> 1 / 4); bit 0 of *0x6B34D0 = *0x6B4134.
// Then (room checked by 0x22EF58(0, 9) and (0, 0x12)) the packet: a tag and the two matrices, VU constants with the
// colour (obj+0x44..0x47 bytes as floats, scaled 1/255, or 0x3B011B50 for bit 0x10; alpha always that), the
// position (obj->+0x3C xyz * 255.00002 and obj+0x1C), the blend mode (obj+0x28 & 7, plus 8 by *0x6B3560 /
// *0x6B3564) with the qword pair 0x5C1030/40 or 0x5C1010/20, the alpha-test qword 0x5C0F90 (updated with
// obj+0x29), the texture register writes (or zeros), the frame register (obj->+4->+0x18[mode], when it changed;
// *0x6B3554) and the unpack of obj->+0x30's buffer, whose use counts (+0x18 under di/ei, +0x1C) go up: the first
// use is set up by 0x22E5F8. obj+0x2B = the mode byte.
// PS2RECOMP-QUIRK: mul.s rounds to nearest here (upper_fpu.h); the EE chops.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001f2680 {
PS2X_DECOMP(0x1F2680, BeginMaterialPass, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x160);
    const uint32_t obj = arg(ctx, 0);
    constexpr uint32_t kMode = 0x33E970u, kTransform = 0x33E974u, kColourMatrix = 0x33E978u;
    constexpr uint32_t kPacket = 0x6B412Cu, kIsFormat15 = 0x6B4134u, kBoundRaster = 0x6B4138u;
    constexpr uint32_t kTex0 = 0x6B34D0u, kWrap = 0x6B34F0u, kFilter = 0x6B34F8u, kFlags = 0x6B3510u;
    auto st128 = [&](uint32_t addr, uint64_t lo, uint64_t hi) {
        addr &= ~0xFu;
        if (PS2Runtime::isSpecialAddress(addr))
            runtime->Store128(rdram, ctx, addr, _mm_set_epi64x(static_cast<int64_t>(hi), static_cast<int64_t>(lo)));
        else
        {
            std::memcpy(rdram + (ps2xRamOff9711(addr)), &lo, 8);
            std::memcpy(rdram + (ps2xRamOff9711(addr + 8u)), &hi, 8);
        }
    };
    uint32_t out = 0;
    auto emit = [&](uint64_t lo, uint64_t hi) {
        st128(out, lo, hi);
        out += 0x10u;
    };
    auto copy = [&](uint32_t from) { // lq / sq
        from &= ~0xFu;
        emit(g.ld64(from), g.ld64(from + 8u));
    };
    auto setFlag = [&](uint32_t addr, uint64_t bit, bool on) {
        const uint64_t v = g.ld64(addr);
        g.st64(addr, on ? v | bit : v & ~bit);
    };

    const uint32_t mode = g.ld32(kMode);
    const uint32_t flagAt = g.ld32(g.ld32(obj + 0x2Cu) + 8u);
    const uint32_t flag = g.ld32(flagAt);
    setReg(ctx, 5, flagAt); // a1 / a2 as the game leaves them for the calls below
    setReg(ctx, 6, mode);
    uint32_t transform = g.ld32(kTransform);
    uint32_t colourMatrix = g.ld32(kColourMatrix);
    bool texture = reg(ctx, 30) != 0; // s8: kept from the caller for a mode past the table
    switch (mode)
    {
    case 0:
    {
        const float half = flag != 0 ? fbits(0x42FF0000u) : fbits(0x437F0000u); // 127.5 / 255
        ctx->f[0] = half;
        ctx->f[1] = 1.0f;
        g.stf(frame.at(0x4C), 255.0f);
        g.stf(frame.at(0x48), 1.0f);
        g.stf(frame.at(0x40), half);
        g.stf(frame.at(0x44), half);
        texture = true;
        colourMatrix = frame.at(0x40);
        break;
    }
    case 1:
    case 2:
        if (flag != 0)
            return ret(ctx, 1);
        texture = true;
        break;
    case 3:
        if (flag != 0)
            return ret(ctx, 1);
        texture = false;
        for (uint32_t o : {0x8Cu, 0x80u, 0x84u, 0x88u})
            g.st32(frame.at(o), 0x80u);
        colourMatrix = frame.at(0x80);
        break;
    case 4:
        if (flag != 0)
            return ret(ctx, 1);
        texture = false;
        break;
    default:
        break;
    }
    if (transform == 0)
    {
        transform = frame.at(0);
        ctx->f[1] = 1.0f;
        ctx->f[0] = 0.0f;
        const uint32_t word = g.ld32(frame.at(0xC)) | 0x20003u;
        g.stf(frame.at(0x14), 1.0f);
        g.stf(frame.at(0), 1.0f);
        g.st32(frame.at(0xC), word);
        for (uint32_t o : {0x10u, 0x4u, 0x24u, 0x20u, 0x34u, 0x30u, 0x8u, 0x28u})
            g.stf(frame.at(o), 0.0f);
        g.stf(frame.at(0x38), 1.0f);
        g.stf(frame.at(0x18), 0.0f);
    }
    if (colourMatrix == 0)
        colourMatrix = transform;

    if (texture)
    {
        if (const uint32_t tex = g.ld32(obj + 0x40u))
            call(rdram, ctx, runtime, 0x246A20u, {g.ld32(tex)});
        const uint32_t tex = g.ld32(obj + 0x40u);
        const uint32_t raster = tex != 0 ? g.ld32(tex) : 0u;
        g.st32(kIsFormat15, 0);
        if (raster != 0)
        {
            const uint32_t format = g.ld8(raster + 0x23u) & 0xFu;
            g.st32(kIsFormat15, format == 1 || format == 5 ? 1u : 0u);
        }
        if (raster != g.ld32(kBoundRaster))
        {
            if (raster != 0)
            {
                setFlag(kFlags, 0x10u, true);
                call(rdram, ctx, runtime, 0x246AF8u, {raster, 0u});
            }
            else
                setFlag(kFlags, 0x10u, false);
            g.st32(kBoundRaster, raster);
            if (tex != 0)
            {
                uint64_t filter = g.ld64(kFilter) & ~0x1E0ull;
                switch (g.ld8(tex + 0x50u))
                {
                case 6: filter |= 0x160u; break;
                case 5: filter |= 0xC0u; break;
                case 4: filter |= 0x120u; break;
                case 3: filter |= 0x80u; break;
                case 2: filter |= 0x60u; break;
                default: break;
                }
                g.st64(kFilter, filter);
                g.st64(kWrap, 0);
                if (((g.ld32(tex + 0x50u) & 0xF00u) >> 8) == 3)
                    g.st64(kWrap, 1);
                if (((g.ld32(tex + 0x50u) & 0xF000u) >> 12) == 3)
                    g.st64(kWrap, g.ld64(kWrap) | 4u);
            }
        }
        setFlag(kTex0, 1u, g.ld32(kIsFormat15) != 0);
    }

    call(rdram, ctx, runtime, 0x22EF58u, {0u, 9u});
    out = g.ld32(kPacket);
    emit(0x10000008u, 0x6C0803BC01000404ull); // the two matrices
    for (uint32_t o = 0; o < 0x40u; o += 0x10u)
        copy(transform + o);
    for (uint32_t o = 0; o < 0x40u; o += 0x10u)
        copy(colourMatrix + o);
    g.st32(kPacket, out);
    call(rdram, ctx, runtime, 0x22EF58u, {0u, 0x12u});
    out = g.ld32(kPacket);
    emit(0x1000000Fu, 0);
    emit(0, 0x6C0103FA01000404ull);
    const bool translucent = g.ld8(obj + 0x47u) != 0xFFu;
    g.st32(0x6B413Cu, translucent ? 1u : 0u);
    setFlag(kFlags, 0x40u, translucent || g.ld32(kIsFormat15) != 0);
    {
        constexpr uint32_t kAlphaTest = 0x5C0F90u;
        const uint64_t ref = static_cast<uint64_t>((g.ld32(kFlags) | g.ld8(obj + 0x29u)) & 0x7FFu) << 47;
        const uint64_t lo = (g.ld64(kAlphaTest) & 0xFC007FFFFFFFFFFFull) | ref, hi = g.ld64(kAlphaTest + 8u);
        st128(kAlphaTest, lo, hi);
        emit(lo, hi);
    }
    emit(0, 0x6C0103FB01000404ull);
    // the colour, as four floats
    const float scale = (g.ld64(kFlags) & 0x10u) != 0 ? fbits(0x3B011B50u) : fbits(0x3B808081u);
    {
        const float r = cvtsw(g.ld8(obj + 0x44u)), gr = cvtsw(g.ld8(obj + 0x45u)), b = cvtsw(g.ld8(obj + 0x46u));
        const float a = cvtsw(g.ld8(obj + 0x47u));
        const float alphaScale = fbits(0x3B011B50u);
        const float fa = mul_s(a, alphaScale), fg = mul_s(gr, scale), fb = mul_s(b, scale), fr = mul_s(r, scale);
        emit(std::bit_cast<uint32_t>(fr) | static_cast<uint64_t>(std::bit_cast<uint32_t>(fg)) << 32,
             std::bit_cast<uint32_t>(fb) | static_cast<uint64_t>(std::bit_cast<uint32_t>(fa)) << 32);
        ctx->f[7] = fr;
    }
    emit(0, 0x6C0103FC01000404ull);
    {
        const uint32_t pos = g.ld32(obj + 0x3Cu);
        const float k = fbits(0x437F0001u);
        ctx->f[4] = k;
        ctx->f[3] = g.ldf(pos + 8u);
        ctx->f[2] = g.ldf(pos);
        ctx->f[1] = g.ldf(pos + 4u);
        ctx->f[0] = g.ldf(obj + 0x1Cu);
        const float y = mul_s(ctx->f[1], k), z = mul_s(ctx->f[3], k), x = mul_s(ctx->f[2], k);
        ctx->f[6] = z;
        ctx->f[5] = x;
        emit(std::bit_cast<uint32_t>(x) | static_cast<uint64_t>(std::bit_cast<uint32_t>(y)) << 32,
             std::bit_cast<uint32_t>(z) | static_cast<uint64_t>(std::bit_cast<uint32_t>(ctx->f[0])) << 32);
    }
    uint32_t blend = g.ld8(obj + 0x28u) & 7u;
    emit(0, 0x6C0303FD01000404ull);
    g.st32(kPacket, out);
    const bool add = blend & 4u;
    if ((g.ld32(0x6B3560u) != 0 && !add) || (g.ld32(0x6B3564u) != 0 && add))
    {
        blend |= 8u;
        copy(0x5C1030u);
        copy(0x5C1040u);
    }
    else
    {
        copy(0x5C1010u);
        copy(0x5C1020u);
    }
    g.st32(0x6B3558u, g.ld32(0x6B4140u) == 3 ? 0x20u : 0u);
    emit(blend, static_cast<uint64_t>(g.ld32(0x6B355Cu)) << 32 | g.ld32(0x6B3558u));
    if (texture && g.ld32(obj + 0x40u) != 0)
    {
        emit(0, 0x5000000400000000ull);
        emit(0x1000000000008003ull, 0xEu);
        emit(g.ld64(kTex0), 0x47u);
        emit(g.ld64(kFilter), 0x14u);
        emit(g.ld64(kWrap), 8u);
    }
    else if (texture)
    {
        emit(0, 0);
        emit(0, 0);
        emit(0, 0x5000000200000000ull);
        emit(0x1000000000008001ull, 0xEu);
        emit(g.ld64(kTex0), 0x47u);
    }
    else
        for (int i = 0; i < 5; ++i)
            emit(0, 0);
    g.st32(kPacket, out);

    const uint8_t modeByte = g.ld8(kMode);
    g.st8(obj + 0x2Bu, modeByte);
    const uint32_t frameReg = g.ld32(g.ld32(g.ld32(obj + 4u) + 0x18u) + modeByte * 4u);
    if (frameReg != g.ld32(0x6B3554u))
    {
        emit(static_cast<uint64_t>(frameReg) << 32 | 0x50000000u, 0);
        g.st32(kPacket, out);
        g.st32(0x6B3554u, frameReg);
    }
    const uint32_t buffer = g.ld32(g.ld32(obj + 0x30u));
    const uint32_t uses = buffer + 0x18u;
    emit(static_cast<uint64_t>(g.ld32(uses + 8u)) << 32 | 0x50000000u,
         static_cast<uint64_t>(g.ld32(g.ld32(obj + 4u) + 0x14u) | 0x2000000u) << 32 | 0x3000000u);
    g.st32(kPacket, out);
    ctx->cop0_status &= ~0x10000u; // di
    g.st32(uses, g.ld32(uses) + 1u);
    ctx->cop0_status |= 0x10000u; // ei
    const uint32_t refs = g.ld32(uses + 4u) + 1u;
    g.st32(uses + 4u, refs);
    if (refs == 1)
        call(rdram, ctx, runtime, 0x22E5F8u, {uses, buffer, 0x3000000u, 0x2000000u, 0x50000000u, uses});
    ret(ctx, 1);
}
} // namespace fn_001f2680

// ===== 0x1F3018 SetGlobal33E970_1F3018 (was 001f3018_SetGlobal33E970_1F3018.cpp) =====
// 0x1F3018 SetGlobal33E970_1F3018(value): the word at 0x33E970 = value. (v0 keeps the upper half of that address, as
// the code leaves it.)
#include "ps2x_decomp.h"
namespace fn_001f3018 {
PS2X_DECOMP(0x1F3018, SetGlobal33E970_1F3018, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x33E970u, value);
    ret(ctx, 0x340000u);
}
} // namespace fn_001f3018

// ===== 0x1F3028 SetGlobals33E974 (was 001f3028_SetGlobals33E974.cpp) =====
// 0x1F3028 SetGlobals33E974(a, b): the words at 0x33E974 and 0x33E978 = a, b.
#include "ps2x_decomp.h"
namespace fn_001f3028 {
PS2X_DECOMP(0x1F3028, SetGlobals33E974, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x33E974u, arg(ctx, 0));
    g.st32(0x33E978u, arg(ctx, 1));
    retVoid(ctx);
}
} // namespace fn_001f3028

// ===== 0x1F3040 FindFile_1F3040 (was 001f3040_FindFile_1F3040.cpp) =====
// 0x1F3040 FindFile_1F3040(name, path, ext, len): turns name's '\' into '/' and cuts it at its first '.'
// (in place); builds path = name + the first len characters (all with len 0) of the current folder (+4 of entry
// *0x33EAC4 of the 0x14-byte table at 0x33EA30) [+ "." + ext], 0x3175B0(path), and returns path when
// 0x205E08(path, path, 1, 1) finds it. Else tries once more with the same steps and returns path or 0.
#include "ps2x_decomp.h"
namespace fn_001f3040 {
PS2X_DECOMP(0x1F3040, FindFile_1F3040, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0), path = arg(ctx, 1);
    const uint64_t extSet = reg64(ctx, 6);
    uint64_t len = reg64(ctx, 7);
    const uint32_t folder = static_cast<uint32_t>(static_cast<int32_t>(g.ld32(0x33EAC4u)) * 0x14) + 0x33EA30u;
    Frame f(ctx, 0x70);
    g.st64(f.at(0x10u), reg64(ctx, 31)); // the prologue's saves, which the string calls see next to the folder name
    {
        uint64_t q[10];
        std::memcpy(q, &ctx->r[16], 80);
        const uint32_t at[5] = {0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s4
        for (uint32_t k = 0; k < 5; ++k)
        {
            g.st64(f.at(at[k]), q[k * 2]);
            g.st64(f.at(at[k] + 8u), q[k * 2 + 1]);
        }
    }
    setReg(ctx, 8, 0x14u);
    uint32_t p = name;
    if (g.ld8(name) != 0)
    {
        do
        {
            if (static_cast<int8_t>(g.ld8(p)) == 0x5C)
                g.st8(p, 0x2F);
            if (static_cast<int8_t>(g.ld8(p)) == 0x2E)
                g.st8(p, 0);
            ++p;
        } while (g.ld8(p) != 0);
        setReg(ctx, 4, 0x2Fu);
        setReg(ctx, 6, 0x5Cu);
    }
    setReg(ctx, 5, p);
    if (len == 0)
        len = static_cast<int32_t>(call(rdram, ctx, runtime, 0x312AE0u, {g.ld32(folder + 4u)}));
    const uint32_t prefix = f.at(0);
    setReg64(ctx, 6, len);
    call(rdram, ctx, runtime, 0x312FA8u, {prefix, g.ld32(folder + 4u)});
    g.st8(prefix + static_cast<uint32_t>(len), 0);
    auto tryPath = [&](bool withPrefix) -> bool
    {
        call(rdram, ctx, runtime, 0x3129C8u, {path, name});
        if (withPrefix)
            call(rdram, ctx, runtime, 0x3125ACu, {path, prefix});
        if (extSet != 0)
        {
            call(rdram, ctx, runtime, 0x3125ACu, {path, 0x6A2578u});
            setReg64(ctx, 5, extSet);
            call(rdram, ctx, runtime, 0x3125ACu, {path});
        }
        else
            setReg(ctx, 5, 0x6A0000u);
        call(rdram, ctx, runtime, 0x3175B0u, {path});
        return call(rdram, ctx, runtime, 0x205E08u, {path, path, 1, 1}) != 0;
    };
    if (tryPath(true) || tryPath(false))
    {
        ret(ctx, path);
        return;
    }
    ret(ctx, 0);
}
} // namespace fn_001f3040

// ===== 0x1F31D0 LoadAreaTable_1F31D0 (was 001f31d0_LoadAreaTable_1F31D0.cpp) =====
// 0x1F31D0 LoadAreaTable_1F31D0(): unless the table *0x33EABC is already the one for area *0x33EAC4 (its +0xC),
// builds a new one (0x2023C0(0x10, 2)): sets the name "\0A\0B" through 0x317700, reads the file named by
// 0x313F10(buf, 0x6A2568, (0x1F35A0())+4) whole (0x2053E8(buf, 0, 0)) and keeps {data, entries = data+8, strings
// after the +4 entries, area}; each 8-byte entry's +4 offset becomes a pointer into the strings (2 bytes a unit).
// Then 0x216F18((0x1F35A0())+0xC), the table goes to *0x33EABC and 0x1873C8() runs.
#include "ps2x_decomp.h"
namespace fn_001f31d0 {
PS2X_DECOMP(0x1F31D0, LoadAreaTable_1F31D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x460);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        g.st64(f.at(0x450u), q[0]); // the prologue's saves
        g.st64(f.at(0x458u), q[1]);
        g.st64(f.at(0x440u), q[2]);
        g.st64(f.at(0x448u), q[3]);
        g.st64(f.at(0x430u), q[4]);
        g.st64(f.at(0x438u), q[5]);
        g.st64(f.at(0x420u), q[6]);
        g.st64(f.at(0x428u), q[7]);
        g.st64(f.at(0x410u), reg64(ctx, 31));
    }
    const uint32_t kTable = 0x33EABCu, kArea = 0x33EAC4u;
    const uint32_t old = g.ld32(kTable);
    setReg(ctx, 3, old);
    if (old != 0)
    {
        setReg(ctx, 3, g.ld32(old + 0xCu));
        setReg(ctx, 2, g.ld32(kArea));
        if (g.ld32(kArea) == g.ld32(old + 0xCu))
        {
            retVoid(ctx);
            return;
        }
    }
    const uint32_t table = call(rdram, ctx, runtime, 0x2023C0u, {0x10u, 2});
    const uint32_t name = f.at(0), path = f.at(0x10u);
    const uint32_t area = g.ld32(kArea);
    call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 8});
    g.st8(name + 1u, 0x41u);
    g.st8(name + 3u, 0x42u);
    call(rdram, ctx, runtime, 0x317700u, {name});
    const uint32_t info = call(rdram, ctx, runtime, 0x1F35A0u, {});
    call(rdram, ctx, runtime, 0x313F10u, {path, 0x6A2568u, g.ld32(info + 4u)});
    const uint32_t data = call(rdram, ctx, runtime, 0x2053E8u, {path, 0, 0});
    g.st32(table, data);
    g.st32(table + 4u, data + 8u);
    g.st32(table + 0xCu, area);
    const uint32_t strings = data + 8u + (g.ld32(data + 4u) << 3);
    g.st32(table + 8u, strings);
    setReg(ctx, 4, strings);
    int32_t i = 0;
    if (static_cast<int32_t>(g.ld32(data + 4u)) > 0)
    {
        uint32_t p = 0;
        do
        {
            const uint32_t e = (static_cast<uint32_t>(i) << 3) + g.ld32(table + 4u);
            p = g.ld32(table + 8u) + (g.ld32(e + 4u) << 1);
            ++i;
            g.st32(e + 4u, p);
        } while (i < static_cast<int32_t>(g.ld32(g.ld32(table) + 4u)));
        setReg(ctx, 5, p);
    }
    setReg(ctx, 6, static_cast<uint32_t>(i));
    call(rdram, ctx, runtime, 0x216F18u, {g.ld32(info + 0xCu)});
    g.st32(kTable, table);
    call(rdram, ctx, runtime, 0x1873C8u, {});
    retVoid(ctx);
}
} // namespace fn_001f31d0

// ===== 0x1F3310 LoadDebugConfig (was 001f3310_LoadDebugConfig.cpp) =====
// 0x1F3310 LoadDebugConfig(): reads a text config through the archive handle at 0x33EAD4: 0x205E08(handle, 0, 0, 1)
// checks it, 0x2053E8(handle, &size, 1) loads it (size at sp+0x11F0, the text NUL-terminated) and a tokenizer at sp
// is opened on it (0x1977A8(tok, text, 1, 1)). Until the tokenizer's end flag (+0xDEC) is 1, the next token is
// matched by 0x197CB0(tok, keyword, value buf sp+0xDF0, 0x400) against five keyword strings:
//   0x33EAD8: 0x33EAD0 = 0x206D58(value, 0);
//   0x33EADC: the value is looked up in the 7-entry table at 0x33EA34 (stride 0x14, 0x317258 compares); the first
//             time (0x33EAC0 clear) the index (7 when not found) goes to 0x33EAC4; 0x33EAC0 = 1 either way;
//   0x33EAE0: 0x1D2D68(value);
//   0x33EAE4: id = 0x1AED80(value), unless 0x32: 0x1B3868(id);
//   0x33EAE8: id = 0x1AED80(value), unless 0x32: 0x1B3878(id);
// then 0x1972E8(tok) steps on. At the end 0x2022E0(text) frees the text and 0x1977E0(tok, 2) closes the tokenizer.
// 0x12A0-byte frame: tokenizer at +0 (its end flag at +0xDEC), value at +0xDF0, size at +0x11F0, ra at +0x1200,
// fp at +0x1210, s7..s0 at +0x1220..+0x1290.
#include "ps2x_decomp.h"
namespace fn_001f3310 {
PS2X_DECOMP(0x1F3310, LoadDebugConfig, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x12A0);
    const uint32_t tok = f.at(0), value = f.at(0xDF0), sizeAt = f.at(0x11F0);
    uint64_t s[18]; // s0-s7, then fp
    std::memcpy(s, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(s + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x1290u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x1298u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x1210u), s[16]);
    g.st64(f.at(0x1218u), s[17]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x1200u), ra);
    const auto finish = [&]() {
        std::memcpy(&ctx->r[16], s, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], s + 16, 2 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        retVoid(ctx);
    };
    setReg(ctx, 16, 0x340000u);
    call(rdram, ctx, runtime, 0x205E08u, {g.ld32(0x33EAD4u), 0u, 0u, 1u});
    const bool ok = reg64(ctx, 2) != 0;
    setReg(ctx, 4, g.ld32(0x33EAD4u));
    if (!ok)
    {
        finish();
        return;
    }
    g.st32(sizeAt, 0);
    call(rdram, ctx, runtime, 0x2053E8u, {g.ld32(0x33EAD4u), sizeAt, 1u});
    const uint64_t text64 = reg64(ctx, 2);
    const uint32_t text = static_cast<uint32_t>(text64);
    setReg64(ctx, 19, text64);
    const uint32_t size = g.ld32(sizeAt);
    setReg(ctx, 2, size);
    if (text64 == 0)
    {
        finish();
        return;
    }
    g.st8(text + size, 0);
    setReg(ctx, 2, text + size);
    setReg64(ctx, 5, text64);
    setReg(ctx, 6, 1u);
    setReg(ctx, 7, 1u);
    call(rdram, ctx, runtime, 0x1977A8u, {tok});
    if (g.ld32(tok + 0xDECu) != 1u)
    {
        setReg(ctx, 17, value);
        setReg(ctx, 22, 0x33EA34u);
        setReg(ctx, 21, 1);
        setReg(ctx, 20, 0x32);
        setReg(ctx, 30, 0x340000u);
        setReg(ctx, 23, 0x340000u);
        const auto token = [&](uint32_t keyword) {
            call(rdram, ctx, runtime, 0x197CB0u, {tok, g.ld32(keyword), value, 0x400u});
            return reg64(ctx, 2) != 0;
        };
        do
        {
            if (token(0x33EAD8u))
            {
                call(rdram, ctx, runtime, 0x206D58u, {value, 0u});
                setReg(ctx, 3, 0x340000u);
                g.st32(0x33EAD0u, reg(ctx, 2));
            }
            else if (token(0x33EADCu))
            {
                setReg(ctx, 16, 0);
                setReg(ctx, 18, 0x340000u);
                int32_t i = 0;
                for (;; ++i)
                {
                    setReg(ctx, 16, static_cast<uint32_t>(i));
                    setReg(ctx, 2, i < 7 ? 1u : 0u);
                    if (i >= 7)
                        break;
                    setReg(ctx, 2, 0x14u);
                    const uint32_t entry = 0x33EA34u + static_cast<uint32_t>(i) * 0x14u;
                    setReg(ctx, 3, static_cast<uint32_t>(i) * 0x14u);
                    call(rdram, ctx, runtime, 0x317258u, {value, g.ld32(entry)});
                    if (reg64(ctx, 2) == 0)
                    {
                        const uint32_t seen = g.ld32(0x33EAC0u);
                        setReg(ctx, 2, seen);
                        if (seen == 0)
                            g.st32(0x33EAC4u, static_cast<uint32_t>(i));
                        setReg(ctx, 2, 0x340000u);
                        break;
                    }
                }
                g.st32(0x33EAC0u, 1u);
            }
            else if (token(0x33EAE0u))
            {
                setReg(ctx, 5, g.ld32(0x33EAE4u));
                call(rdram, ctx, runtime, 0x1D2D68u, {value});
            }
            else
            {
                setReg(ctx, 4, tok);
                setReg(ctx, 6, value);
                setReg(ctx, 7, 0x400u);
                call(rdram, ctx, runtime, 0x197CB0u, {tok, g.ld32(0x33EAE4u)});
                const bool four = reg64(ctx, 2) != 0;
                setReg(ctx, 5, g.ld32(0x33EAE8u));
                if (four)
                {
                    call(rdram, ctx, runtime, 0x1AED80u, {value});
                    const uint64_t id = reg64(ctx, 2);
                    if (id != 0x32u)
                        {
                        setReg64(ctx, 4, id);
                        call(rdram, ctx, runtime, 0x1B3868u);
                    }
                }
                else
                {
                    setReg(ctx, 4, tok);
                    setReg(ctx, 6, value);
                    setReg(ctx, 7, 0x400u);
                    call(rdram, ctx, runtime, 0x197CB0u);
                    if (reg64(ctx, 2) != 0)
                    {
                        call(rdram, ctx, runtime, 0x1AED80u, {value});
                        const uint64_t id = reg64(ctx, 2);
                        if (id != 0x32u)
                            {
                            setReg64(ctx, 4, id);
                            call(rdram, ctx, runtime, 0x1B3878u);
                        }
                    }
                }
            }
            call(rdram, ctx, runtime, 0x1972E8u, {tok});
            setReg(ctx, 2, 0x340000u);
        } while (g.ld32(tok + 0xDECu) != 1u);
    }
    else
        setReg(ctx, 2, 0x340000u);
    setReg64(ctx, 4, text64);
    call(rdram, ctx, runtime, 0x2022E0u);
    call(rdram, ctx, runtime, 0x1977E0u, {tok, 2u});
    finish();
}
} // namespace fn_001f3310

// ===== 0x1F3560 SetIfUnlocked_33EAC4 (was 001f3560_SetIfUnlocked_33EAC4.cpp) =====
// 0x1F3560 SetIfUnlocked_33EAC4(value): when the word at 0x33EAC0 is 0, the word at 0x33EAC4 = value. v0 is left
// as 0x340000, as in the game.
#include "ps2x_decomp.h"
namespace fn_001f3560 {
PS2X_DECOMP(0x1F3560, SetIfUnlocked_33EAC4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (g.ld32(0x33EAC0u) == 0)
        g.st32(0x33EAC4u, arg(ctx, 0));
    ret(ctx, 0x340000u);
}
} // namespace fn_001f3560

// ===== 0x1F3580 GetWord_33EAC4 (was 001f3580_GetWord_33EAC4.cpp) =====
// 0x1F3580 GetWord_33EAC4(): the word at 0x33EAC4.
#include "ps2x_decomp.h"
namespace fn_001f3580 {
PS2X_DECOMP(0x1F3580, GetWord_33EAC4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x33EAC4u));
}
} // namespace fn_001f3580

// ===== 0x1F35A0 CurEntry14_33EA30 (was 001f35a0_CurEntry14_33EA30.cpp) =====
// 0x1F35A0 CurEntry14_33EA30(): &table at 0x33EA30 [word at 0x33EAC4], entries 0x14 bytes.
#include "ps2x_decomp.h"
namespace fn_001f35a0 {
PS2X_DECOMP(0x1F35A0, CurEntry14_33EA30, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x33EAC4u) * 0x14u + 0x33EA30u);
}
} // namespace fn_001f35a0

// ===== 0x1F35C0 InitOnce33EACC (was 001f35c0_InitOnce33EACC.cpp) =====
// 0x1F35C0 InitOnce33EACC(): runs once (flag word at 0x33EACC; returns it when already set). Sets the flag, calls
// 0x1F31D0(), then v = 0x1F3040(0x6A2580, buffer, 0, 0) with a 0x100-byte buffer on the stack (0x120-byte frame:
// return address at +0x100, s0 at +0x110); if v is set, the word at +0x24 of 0x2052A8(v, 0, 0) = 1. Then
// 0x1B24A0(word 0x339168) and 0x1AFD58(word 0x339168).
#include "ps2x_decomp.h"
namespace fn_001f35c0 {
PS2X_DECOMP(0x1F35C0, InitOnce33EACC, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x120);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], 16);
    g.st64(f.at(0x110), s0[0]);
    g.st64(f.at(0x118), s0[1]);
    g.st64(f.at(0x100), reg64(ctx, 31));
    const uint32_t done = g.ld32(0x33EACCu);
    setReg(ctx, 2, done);
    setReg(ctx, 3, 0x340000u);
    if (done != 0)
    {
        retVoid(ctx);
        return;
    }
    g.st32(0x33EACCu, 1);
    call(rdram, ctx, runtime, 0x1F31D0u);
    call(rdram, ctx, runtime, 0x1F3040u, {0x6A2580u, f.at(0), 0u, 0u});
    const uint64_t v = reg64(ctx, 2);
    setReg64(ctx, 4, v);
    if (v != 0)
    {
        setReg(ctx, 5, 0);
        setReg(ctx, 6, 0);
        call(rdram, ctx, runtime, 0x2052A8u);
        g.st32(reg(ctx, 2) + 0x24u, 1);
    }
    call(rdram, ctx, runtime, 0x1B24A0u, {g.ld32(0x339168u)});
    call(rdram, ctx, runtime, 0x1AFD58u, {g.ld32(0x339168u)});
    retVoid(ctx);
}
} // namespace fn_001f35c0

// ===== 0x1F3638 IsGlobal33EABCSet (was 001f3638_IsGlobal33EABCSet.cpp) =====
// 0x1F3638 IsGlobal33EABCSet(): 1 when the word at 0x33EABC is not 0, else 0.
#include "ps2x_decomp.h"
namespace fn_001f3638 {
PS2X_DECOMP(0x1F3638, IsGlobal33EABCSet, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x33EABCu) != 0 ? 1u : 0u);
}
} // namespace fn_001f3638

// ===== 0x1F3648 HashNameNoCase_1F36B8 (was 001f3648_HashNameNoCase_1F36B8.cpp) =====
// 0x1F3648 HashNameNoCase_1F36B8(s): h = 0, for each char c (signed, A-Z made lower case) h = h * 33 ^ c; returns
// 0x1F36B8(h).
#include "ps2x_decomp.h"
namespace fn_001f3648 {
PS2X_DECOMP(0x1F3648, HashNameNoCase_1F36B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t p = arg(ctx, 0);
    uint32_t h = 0;
    for (;;)
    {
        int32_t c = static_cast<int8_t>(g.ld8(p));
        if (c == 0)
            break;
        if (static_cast<uint32_t>(c) - 0x41u < 0x1Au)
            c = static_cast<int8_t>(static_cast<uint8_t>(c + 0x20));
        ++p;
        h = ((h << 5) + h) ^ static_cast<uint32_t>(c);
    }
    setReg(ctx, 6, 0);
    setReg(ctx, 7, h);
    call(rdram, ctx, runtime, 0x1F36B8u, {h});
    retVoid(ctx);
}
} // namespace fn_001f3648

// ===== 0x1F36B8 LookupName33EABC (was 001f36b8_LookupName33EABC.cpp) =====
// 0x1F36B8 LookupName33EABC(key, noDefault): with no table at 0x33EABC returns 0x6A2590. Else looks key up in the
// table's {key, value} pairs (pairs at +4, count at +4 of the header at +0); a set value found is returned; otherwise
// returns 0 if noDefault is set, else 0x6A25B8. Key 0 is never looked up.
#include "ps2x_decomp.h"
namespace fn_001f36b8 {
PS2X_DECOMP(0x1F36B8, LookupName33EABC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t key = reg64(ctx, 4);
    const uint32_t table = g.ld32(0x33EABCu);
    if (table == 0)
    {
        ret(ctx, 0x6A2590u);
        return;
    }
    uint32_t value = 0;
    if (key != 0)
    {
        const int32_t count = static_cast<int32_t>(g.ld32(g.ld32(table) + 4u));
        uint32_t pair = g.ld32(table + 4u);
        for (int32_t i = 0; i < count; ++i, pair += 8u)
        {
            if (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(pair)))) == key)
            {
                value = g.ld32(pair + 4u);
                break;
            }
        }
    }
    if (value == 0 && reg64(ctx, 5) == 0)
        value = 0x6A25B8u;
    ret(ctx, value);
}
} // namespace fn_001f36b8

// ===== 0x1F3750 Global33EAD0 (was 001f3750_Global33EAD0.cpp) =====
// 0x1F3750 Global33EAD0(): the word at 0x33EAD0. (7 call sites; what it holds isn't known yet.)
#include "ps2x_decomp.h"
namespace fn_001f3750 {
PS2X_DECOMP(0x1F3750, Global33EAD0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x33EAD0u));
}
} // namespace fn_001f3750

// ===== 0x1F3760 SetMode33EAEC (was 001f3760_SetMode33EAEC.cpp) =====
// 0x1F3760 SetMode33EAEC(on): if on differs from the word at 0x33EAEC (whole register), stores it there and calls
// 0x217650(0, 1), 0x217650(1, 0) when on is non-zero, else 0x217650(0, 0), 0x217650(1, 1).
#include "ps2x_decomp.h"
namespace fn_001f3760 {
PS2X_DECOMP(0x1F3760, SetMode33EAEC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cur = g.ld32(0x33EAECu);
    setReg(ctx, 2, cur);
    if (sext(cur) == reg64(ctx, 4))
        return retVoid(ctx);
    g.st32(0x33EAECu, arg(ctx, 0));
    if (reg64(ctx, 4) == 0)
    {
        call(rdram, ctx, runtime, 0x217650u, {0u, 0u});
        call(rdram, ctx, runtime, 0x217650u, {1u, 1u});
    }
    else
    {
        call(rdram, ctx, runtime, 0x217650u, {0u, 1u});
        call(rdram, ctx, runtime, 0x217650u, {1u, 0u});
    }
    retVoid(ctx);
}
} // namespace fn_001f3760

// ===== 0x1F37C0 Get33EAEC (was 001f37c0_Get33EAEC.cpp) =====
// 0x1F37C0 Get33EAEC(): the word at 0x33EAEC.
#include "ps2x_decomp.h"
namespace fn_001f37c0 {
PS2X_DECOMP(0x1F37C0, Get33EAEC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x33EAECu));
}
} // namespace fn_001f37c0

// ===== 0x1F37D0 DtorFontSet6A27C8 (was 001f37d0_DtorFontSet6A27C8.cpp) =====
// 0x1F37D0 DtorFontSet6A27C8(obj, flags): destructor: +0x30 = 0x6A27C8 (its table); frees (0x202350) and clears the
// blocks at +0, +4, +8 when set; for each of the +0x14 entries in the array at +0x10 frees and clears the block its
// first word points at; frees and clears the array itself; then frees obj (0x2022E0) when flags bit 0 is set.
// 0x50-byte frame: return address at +0, s3..s0 at +0x10..+0x40.
#include "ps2x_decomp.h"
namespace fn_001f37d0 {
PS2X_DECOMP(0x1F37D0, DtorFontSet6A27C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    Frame f(ctx, 0x50);
    uint64_t s[8];
    std::memcpy(s, &ctx->r[16], 64);
    g.st64(f.at(0x40), s[0]);
    g.st64(f.at(0x48), s[1]);
    g.st64(f.at(0x30), s[2]);
    g.st64(f.at(0x38), s[3]);
    g.st64(f.at(0x20), s[4]);
    g.st64(f.at(0x28), s[5]);
    g.st64(f.at(0x10), s[6]);
    g.st64(f.at(0x18), s[7]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg64(ctx, 16, obj64);
    setReg64(ctx, 17, flags);
    g.st32(obj + 0x30u, 0x6A27C8u);
    setReg(ctx, 2, 0x6A27C8u);
    for (const uint32_t off : {0u, 4u, 8u})
    {
        const uint32_t block = g.ld32(obj + off);
        setReg(ctx, 4, block);
        if (off == 8u)
            setReg64(ctx, 19, flags & 1u);
        if (block != 0)
        {
            call(rdram, ctx, runtime, 0x202350u);
            g.st32(obj + off, 0);
        }
    }
    int32_t count = static_cast<int32_t>(g.ld32(obj + 0x14u));
    setReg(ctx, 2, static_cast<uint32_t>(count));
    setReg(ctx, 17, 0);
    if (count > 0)
    {
        int32_t i = 0;
        do
        {
            setReg(ctx, 18, static_cast<uint32_t>(i) * 4u);
            const uint32_t slot = static_cast<uint32_t>(i) * 4u + g.ld32(obj + 0x10u);
            uint32_t entry = g.ld32(slot);
            setReg(ctx, 2, slot);
            setReg(ctx, 3, entry);
            const uint32_t block = g.ld32(entry);
            setReg(ctx, 4, block);
            if (block != 0)
            {
                call(rdram, ctx, runtime, 0x202350u);
                const uint32_t slot2 = static_cast<uint32_t>(i) * 4u + g.ld32(obj + 0x10u);
                entry = g.ld32(slot2);
                setReg(ctx, 3, entry);
                g.st32(entry, 0);
            }
            count = static_cast<int32_t>(g.ld32(obj + 0x14u));
            ++i;
            setReg(ctx, 17, static_cast<uint32_t>(i));
        } while (i < count);
        setReg(ctx, 2, 0);
    }
    const uint32_t array = g.ld32(obj + 0x10u);
    setReg(ctx, 4, array);
    if (array != 0)
    {
        call(rdram, ctx, runtime, 0x202350u);
        g.st32(obj + 0x10u, 0);
    }
    if ((flags & 1u) != 0)
    {
        setReg64(ctx, 4, obj64);
        call(rdram, ctx, runtime, 0x2022E0u);
    }
    std::memcpy(&ctx->r[16], s, 64);
    retVoid(ctx);
}
} // namespace fn_001f37d0

// ===== 0x1F38D8 Resolve_1F38D8 (was 001f38d8_Resolve_1F38D8.cpp) =====
// 0x1F38D8 Resolve_1F38D8(req): by state +0xC: 1 runs 0x1522A0() and 0x1F4210(); 3 runs 0x1F4058(req); 2 looks for
// key req+0: the root of the tree at *0x33EAF8 (+0x10) matches by the compare function *0x7310B8(key, node+0) and
// counts unless its state +0xC is 2; otherwise each child (+0x1C, siblings at +0x24) is searched by
// 0x1F3FA0(child, key, 1); a found node goes to 0x1F4058(node).
#include "ps2x_decomp.h"
namespace fn_001f38d8 {
PS2X_DECOMP(0x1F38D8, Resolve_1F38D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t req = arg(ctx, 0);
    const uint32_t state = g.ld32(req + 0xCu);
    setReg(ctx, 3, state);
    setReg(ctx, 2, static_cast<int32_t>(state) < 2 ? 1u : 0u);
    if (state == 1)
    {
        call(rdram, ctx, runtime, 0x1522A0u, {});
        call(rdram, ctx, runtime, 0x1F4210u, {});
        retVoid(ctx);
        return;
    }
    if (static_cast<int32_t>(state) < 2)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, 3);
    if (state == 3)
    {
        call(rdram, ctx, runtime, 0x1F4058u, {});
        retVoid(ctx);
        return;
    }
    if (state != 2)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t key = g.ld32(req);
    const uint32_t tree = g.ld32(0x33EAF8u);
    const uint32_t cmp = g.ld32(0x7310B8u);
    setReg(ctx, 3, 0x730000u);
    uint32_t node = g.ld32(tree + 0x10u);
    uint32_t found = 0;
    if (call(rdram, ctx, runtime, cmp, {key, g.ld32(node)}) == 0)
    {
        setReg(ctx, 2, g.ld32(node + 0xCu) ^ 2u);
        if ((g.ld32(node + 0xCu) ^ 2u) != 0)
            found = node;
    }
    node = g.ld32(node + 0x1Cu);
    if (found == 0)
    {
        setReg(ctx, 4, node);
        while (node != 0)
        {
            found = call(rdram, ctx, runtime, 0x1F3FA0u, {node, key, 1});
            node = g.ld32(node + 0x24u);
            if (found != 0)
                break;
            setReg(ctx, 4, node);
        }
    }
    if (found != 0)
        call(rdram, ctx, runtime, 0x1F4058u, {found});
    retVoid(ctx);
}
} // namespace fn_001f38d8

// ===== 0x1F39E0 DrawNodeTree (was 001f39e0_DrawNodeTree.cpp) =====
// 0x1F39E0 DrawNodeTree(node, x, y): debug tree print. Formats the node's line into a 0x400-byte stack buffer
// (0x313F10(buf, 0x6A2680, '-' when it has children (+0x1C) else ' ', name +0); for type (+0xC) 2 again with
// 0x6A2688, 0x6A2690, name); with the font 0x216EA0(0x6A26A0), when 0 < *y < 448 draws it at {*x, *y} with
// 0x217190(font, buf, &pos, 0x1F4358(word at 0x33EAF8, node), size) (size in f12 = the int at 0x33EAF4 as a float).
// Then *y += (int)(size * 1.5) and, when +0x28 is set, draws each child (+0x1C, then siblings +0x24) one size step to
// the right (recursively, x on the stack). 0x4B0-byte frame: return address at +0x430, s5..s0 at +0x440..+0x490, f20
// at +0x4A0; pos at +0x400, its build copy at +0x410, the child x at +0x420.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

// The body; the recursion calls it directly, as the game's jal does, with the return address 0x1F3B7C (saved in the
// child's frame like the original's).
#include "upper_fpu.h"
namespace fn_001f39e0 {
static void drawNodeTree(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t node64 = reg64(ctx, 4), x64 = reg64(ctx, 5), y64 = reg64(ctx, 6);
    const uint32_t node = static_cast<uint32_t>(node64), x = static_cast<uint32_t>(x64), y = static_cast<uint32_t>(y64);
    Frame f(ctx, 0x4B0);
    uint64_t s[12];
    std::memcpy(s, &ctx->r[16], 96);
    for (int i = 0; i < 6; ++i)
    {
        g.st64(f.at(0x490u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x498u - 0x10u * i), s[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x430), ra);
    const float f20 = ctx->f[20];
    g.stf(f.at(0x4A0), f20);
    setReg64(ctx, 16, node64);
    setReg64(ctx, 17, y64);
    setReg64(ctx, 20, x64);
    const uint32_t buf = f.at(0);
    // The line: "-name" with children, " name" without (format 0x6A2680), type 2 nodes use 0x6A2688 instead.
    const uint32_t kids = g.ld32(node + 0x1Cu);
    setReg(ctx, 3, kids);
    setReg(ctx, 2, 0x20u);
    call(rdram, ctx, runtime, 0x313F10u, {buf, 0x6A2680u, kids == 0 ? 0x20u : 0x2Du, g.ld32(node)});
    const uint32_t type = g.ld32(node + 0xCu);
    setReg(ctx, 3, type);
    setReg(ctx, 2, 2);
    if (type == 2)
        call(rdram, ctx, runtime, 0x313F10u, {buf, 0x6A2688u, 0x6A2690u, g.ld32(node)});
    setReg(ctx, 21, 0x340000u);
    call(rdram, ctx, runtime, 0x216EA0u, {0x6A26A0u});
    const uint64_t font = reg64(ctx, 2);
    setReg64(ctx, 18, font);
    call(rdram, ctx, runtime, 0x3124F4u, {f.at(0x410), 0u, 8u});
    const float px = g.ldf(x), py = g.ldf(y);
    g.stf(f.at(0x410), px);
    g.stf(f.at(0x414), py);
    const uint64_t pos = g.ldu64(f.at(0x410));
    setReg64(ctx, 2, pos);
    g.stu64(f.at(0x400), pos);
    const float top = g.ldf(f.at(0x404));
    ctx->f[0] = 0.0f;
    ctx->f[1] = top;
    setReg(ctx, 19, f.at(0x400));
    if (lt_s(0.0f, top))
    {
        ctx->f[0] = fbits(0x43E00000u);
        setReg(ctx, 1, 0x43E00000u);
        if (lt_s(top, fbits(0x43E00000u)))
        {
            setReg(ctx, 2, 0x340000u);
            if (font != 0)
            {
                const float size = cvtsw(static_cast<int32_t>(g.ld32(0x33EAF4u)));
                ctx->f[20] = size;
                call(rdram, ctx, runtime, 0x1F4358u, {g.ld32(0x33EAF8u), node});
                setReg64(ctx, 7, reg64(ctx, 2));
                setReg64(ctx, 4, font);
                setReg(ctx, 6, f.at(0x400));
                setReg(ctx, 5, buf);
                ctx->f[12] = size;
                call(rdram, ctx, runtime, 0x217190u);
            }
        }
    }
    const float step = mul_s(cvtsw(static_cast<int32_t>(g.ld32(0x33EAF4u))), 1.5f);
    const int32_t stepInt = cvtws(step);
    const float stepF = cvtsw(stepInt);
    const float ny = add_s(g.ldf(y), stepF);
    ctx->f[0] = step;
    ctx->f[1] = stepF;
    ctx->f[2] = ny;
    setReg(ctx, 1, 0x3FC00000u);
    g.stf(y, ny);
    const uint32_t open = g.ld32(node + 0x28u);
    setReg(ctx, 2, open);
    if (open != 0)
    {
        const float indent = cvtsw(static_cast<int32_t>(g.ld32(0x33EAF4u)));
        const float cx = add_s(g.ldf(x), indent);
        ctx->f[1] = indent;
        ctx->f[0] = cx;
        uint32_t child = g.ld32(node + 0x1Cu);
        g.stf(f.at(0x420), cx);
        while (child != 0)
        {
            setReg(ctx, 16, child);
            setReg(ctx, 4, child);
            setReg(ctx, 5, f.at(0x420));
            setReg64(ctx, 6, y64);
            setReg(ctx, 31, 0x1F3B7Cu);
            drawNodeTree(rdram, ctx, runtime);
            child = g.ld32(child + 0x24u);
            setReg(ctx, 4, child);
        }
    }
    std::memcpy(&ctx->r[16], s, 96);
    ctx->f[20] = f20;
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}

PS2X_DECOMP(0x1F39E0, DrawNodeTree, ps2x_decomp::Calls)
{
    drawNodeTree(rdram, ctx, runtime);
}
} // namespace fn_001f39e0

// ===== 0x1F3BC8 HandleMenuInput_1F3BC8 (was 001f3bc8_HandleMenuInput_1F3BC8.cpp) =====
// 0x1F3BC8 HandleMenuInput_1F3BC8(menu, button, amount f12): menu {+0x14 current item, +0x18 / +0x1C float x / y,
// +0x24 active, +0x28 last repeat time per button}; item {+0x18 / +0x1C / +0x20 / +0x24 neighbours, +0x28 flag}.
// Nothing happens while the menu is inactive or for buttons outside 2..10 (a jump table at 0x6A2780).
// Button 2 calls 0x1F4388(menu) when amount is not 0; 3 / 4 move x / y by the whole part of amount * 4.
// Buttons 5 and 7..10 repeat: with amount 0 their repeat time is cleared, otherwise they act only once more than
// 150 ticks of 0x1D8F70() have passed since the last time. 5 calls 0x1F38D8(current item). 7 moves to +0x18 unless
// that is missing or the flag is set (the flag is then cleared). 8 moves to +0x1C when it exists and the flag is set,
// otherwise it sets the flag. 9 moves to +0x20, else +0x18, else stays. 10 moves to +0x1C when the flag is set, else
// to +0x24, else to the +0x24 of +0x18, else stays.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// the repeat check of buttons 5 and 7..10: true when the button acts now
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001f3bc8 {
PS2X_DECOMP(0x1F3BC8, HandleMenuInput_1F3BC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kJumpTable = 0x6A2780u;
    const uint32_t menu = arg(ctx, 0), button = arg(ctx, 1);
    const float amount = ctx->f[12];
    if (g.ld32(menu + 0x24u) == 0)
    {
        setReg(ctx, 2, 0);
        retVoid(ctx);
        return;
    }
    const uint32_t key = button - 2u;
    if (key >= 9u)
    {
        setReg(ctx, 2, 0);
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, kJumpTable);
    setReg(ctx, 4, g.ld32(kJumpTable + key * 4u));
    auto repeatDue = [&]() -> bool
    {
        call(rdram, ctx, runtime, 0x1D8F70u, {});
        const uint32_t now = reg(ctx, 2);
        setReg(ctx, 5, now);
        ctx->f[0] = 0.0f;
        if (FPU_C_EQ_S(amount, 0.0f))
        {
            g.st32(menu + 0x28u + button * 4u, 0);
            setReg(ctx, 2, menu + button * 4u);
            return false;
        }
        const uint32_t slot = menu + 0x28u + button * 4u;
        const uint32_t elapsed = now - g.ld32(slot);
        setReg(ctx, 4, slot);
        setReg(ctx, 2, elapsed);
        if (static_cast<int32_t>(elapsed) > 150)
        {
            g.st32(slot, now);
            return true;
        }
        return false;
    };
    auto moveXY = [&](uint32_t off)
    {
        const float scaled = FPU_MUL_S(amount, 4.0f);
        const int32_t whole = cvtWS(scaled);
        ctx->f[0] = scaled;
        ctx->f[1] = static_cast<float>(whole);
        ctx->f[2] = FPU_SUB_S(g.ldf(menu + off), ctx->f[1]);
        g.stf(menu + off, ctx->f[2]);
        setReg(ctx, 2, static_cast<uint32_t>(whole));
    };
    switch (button)
    {
    case 2:
        ctx->f[0] = 0.0f;
        if (!FPU_C_EQ_S(amount, 0.0f))
            call(rdram, ctx, runtime, 0x1F4388u, {menu});
        break;
    case 3:
        moveXY(0x18u);
        break;
    case 4:
        moveXY(0x1Cu);
        break;
    case 5:
        if (repeatDue())
            call(rdram, ctx, runtime, 0x1F38D8u, {g.ld32(menu + 0x14u)});
        break;
    case 7:
        if (repeatDue())
        {
            const uint32_t cur = g.ld32(menu + 0x14u);
            const uint32_t next = g.ld32(cur + 0x18u);
            setReg(ctx, 3, cur);
            setReg(ctx, 4, next);
            if (next != 0)
            {
                const uint32_t flag = g.ld32(cur + 0x28u);
                setReg(ctx, 2, flag);
                if (flag == 0)
                {
                    g.st32(menu + 0x14u, next);
                    break;
                }
            }
            g.st32(cur + 0x28u, 0);
            setReg(ctx, 4, cur);
            g.st32(menu + 0x14u, cur);
        }
        break;
    case 8:
        if (repeatDue())
        {
            const uint32_t cur = g.ld32(menu + 0x14u);
            const uint32_t next = g.ld32(cur + 0x1Cu);
            setReg(ctx, 3, cur);
            setReg(ctx, 4, next);
            setReg(ctx, 2, 1);
            if (next != 0)
            {
                const uint32_t flag = g.ld32(cur + 0x28u);
                setReg(ctx, 2, flag);
                if (flag != 0)
                {
                    g.st32(menu + 0x14u, next);
                    break;
                }
                setReg(ctx, 2, 1);
            }
            setReg(ctx, 4, cur);
            g.st32(cur + 0x28u, 1);
            g.st32(menu + 0x14u, cur);
        }
        break;
    case 9:
        if (repeatDue())
        {
            const uint32_t cur = g.ld32(menu + 0x14u);
            const uint32_t up = g.ld32(cur + 0x20u);
            setReg(ctx, 4, cur);
            setReg(ctx, 3, up);
            uint32_t to = up;
            if (up == 0)
            {
                const uint32_t next = g.ld32(cur + 0x18u);
                to = next != 0 ? next : cur;
            }
            setReg(ctx, 2, to);
            g.st32(menu + 0x14u, to);
        }
        break;
    case 10:
        if (repeatDue())
        {
            const uint32_t cur = g.ld32(menu + 0x14u);
            setReg(ctx, 4, cur);
            uint32_t to = g.ld32(cur + 0x1Cu);
            if (to != 0)
            {
                const uint32_t flag = g.ld32(cur + 0x28u);
                setReg(ctx, 2, flag);
                if (flag == 0)
                    to = g.ld32(cur + 0x24u);
            }
            else
                to = g.ld32(cur + 0x24u);
            if (to == 0)
            {
                const uint32_t next = g.ld32(cur + 0x18u);
                setReg(ctx, 2, next);
                if (next != 0)
                    to = g.ld32(next + 0x24u);
                if (to == 0)
                    to = cur;
            }
            setReg(ctx, 3, to);
            g.st32(menu + 0x14u, to);
        }
        break;
    default: // 6
        break;
    }
    retVoid(ctx);
}
} // namespace fn_001f3bc8

// ===== 0x1F3FA0 FindNodeByName (was 001f3fa0_FindNodeByName.cpp) =====
// 0x1F3FA0 FindNodeByName(node, name, wanted): searches a tree (first child +0x1C, next sibling +0x24) depth first.
// A node is the answer when the name compare in the word at 0x7310B8 (RwEngineInstance), cmp(name, node+0 word),
// gives 0, wanted is set and its kind (+0xC) is not 2. Returns the first such node, or 0.
#include "ps2x_decomp.h"
namespace fn_001f3fa0 {
PS2X_DECOMP(0x1F3FA0, FindNodeByName, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t node64 = reg64(ctx, 4), name = reg64(ctx, 5), wanted = reg64(ctx, 6);
    const uint32_t node = static_cast<uint32_t>(node64);
    const uint32_t cmp = g.ld32(0x7310B8u);
    setReg(ctx, 2, cmp);
    setReg(ctx, 3, 0x730000u);
    setReg64(ctx, 4, name);
    setReg(ctx, 5, g.ld32(node));
    call(rdram, ctx, runtime, cmp);
    uint64_t found = 0;
    if (reg64(ctx, 2) == 0 && wanted != 0 && (g.ld32(node + 0xCu) ^ 2u) != 0)
        found = node64;
    uint32_t child = g.ld32(node + 0x1Cu);
    while (found == 0 && child != 0)
    {
        setReg(ctx, 4, child);
        setReg64(ctx, 5, name);
        setReg64(ctx, 6, wanted);
        call(rdram, ctx, runtime, 0x1F3FA0u);
        found = reg64(ctx, 2);
        child = g.ld32(child + 0x24u);
    }
    setReg64(ctx, 2, found);
    retVoid(ctx);
}
} // namespace fn_001f3fa0

// ===== 0x1F4058 StartScene_1F4058 (was 001f4058_StartScene_1F4058.cpp) =====
// 0x1F4058 StartScene_1F4058(scene): 0x1F35C0() and 0x1F4920(), then for each of the *(scene + 0x14) entries in
// the list at *(scene + 0x10) gets a handle (0x1F48D0()), turns it into one for the layer *0x33EAF0 (0x1F4F58(h,
// layer, 1)) and gives it the entry's first word and +4 (0x1F4BB8). Then 0x179FF8(*0x33870C, scene+4, scene+8, 0,
// 0x338710, 0x338728, 0), 0x1F4210() and sets *(*0x339168 + 0x150) = 27. Leaves 0x340000 (the global's upper half) in v0.
#include "ps2x_decomp.h"
namespace fn_001f4058 {
PS2X_DECOMP(0x1F4058, StartScene_1F4058, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t scene = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1F35C0u, {});
    call(rdram, ctx, runtime, 0x1F4920u, {});
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(scene + 0x14u)); ++i)
    {
        const uint32_t layer = g.ld32(0x33EAF0u);
        const uint32_t entry = g.ld32(g.ld32(scene + 0x10u) + static_cast<uint32_t>(i) * 4u);
        const uint32_t first = g.ld32(entry);
        const uint32_t handle = call(rdram, ctx, runtime, 0x1F48D0u, {});
        setReg(ctx, 4, handle);
        if (handle == 0)
            continue;
        const uint32_t placed = call(rdram, ctx, runtime, 0x1F4F58u, {handle, layer, 1});
        setReg(ctx, 4, placed);
        if (placed != 0)
            call(rdram, ctx, runtime, 0x1F4BB8u, {placed, first, g.ld32(entry + 4u)});
    }
    call(rdram, ctx, runtime, 0x179FF8u, {g.ld32(0x33870Cu), g.ld32(scene + 4u), g.ld32(scene + 8u), 0, 0x338710u, 0x338728u, 0});
    call(rdram, ctx, runtime, 0x1F4210u, {});
    const uint32_t game = g.ld32(0x339168u);
    setReg(ctx, 4, game);
    g.st32(game + 0x150u, 0x1Bu);
    ret(ctx, 0x340000u);
}
} // namespace fn_001f4058

// ===== 0x1F4178 DestroyRefOwner_1F4178 (was 001f4178_DestroyRefOwner_1F4178.cpp) =====
// 0x1F4178 DestroyRefOwner_1F4178(obj, flags): destructor body: obj+0x24 = 0 and the vtable word (+4) = 0x6A27A8;
// releases obj's reference (0x1FEC30 ReleaseRef(obj, 0x6F8918)); then destroys each child in the list at
// (obj+0x10)+0x1C, linked by +0x24, with its virtual destructor (the vtable at +0x30: this-offset s16 +8, function
// +0xC; called with 3); then 0x1FF188 (Dtor_6A35D0)(obj, flags) and returns what that gives.
// Starts past six dead instructions of the 0x1F4160 entry. 0x40-byte frame: ra +0, s2 +0x10, s1 +0x20, s0 +0x30
// (128-bit saves).
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_001f4178 {
PS2X_DECOMP(0x1F4178, DestroyRefOwner_1F4178, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto lq = [&](int r, uint32_t a) {
        const uint64_t w[2] = {g.ld64(a), g.ld64(a + 8u)};
        std::memcpy(&ctx->r[r], w, 16);
    };
    const auto sq = [&](int r, uint32_t a) {
        uint64_t w[2];
        std::memcpy(w, &ctx->r[r], 16);
        g.st64(a, w[0]);
        g.st64(a + 8u, w[1]);
    };
    Frame f(ctx, 0x40);
    const uint32_t sp = f.at(0);
    sq(17, sp + 0x20u);
    sq(18, sp + 0x10u);
    sq(16, sp + 0x30u);
    g.st64(sp, reg64(ctx, 31));
    const uint32_t obj = arg(ctx, 0);
    setReg64(ctx, 17, reg64(ctx, 4));
    setReg64(ctx, 18, reg64(ctx, 5));
    g.st32(obj + 0x24u, 0u);
    g.st32(obj + 4u, 0x6A27A8u);
    setReg(ctx, 2, 0x6A27A8u);
    setReg(ctx, 5, 0x6F8918u);
    call(rdram, ctx, runtime, 0x1FEC30u); // ReleaseRef(obj, 0x6F8918)
    const uint32_t owner = g.ld32(obj + 0x10u);
    setReg(ctx, 2, owner);
    uint32_t child = g.ld32(owner + 0x1Cu);
    setReg(ctx, 6, child);
    setReg64(ctx, 4, reg64(ctx, 17));
    while (child != 0)
    {
        const uint32_t next = g.ld32(child + 0x24u);
        setReg(ctx, 16, next);
        const uint32_t vtable = g.ld32(child + 0x30u);
        setReg(ctx, 2, vtable);
        setReg(ctx, 5, 3u);
        const uint32_t fn = g.ld32(vtable + 0xCu);
        setReg(ctx, 3, fn);
        setReg(ctx, 4, child + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + 8u)))));
        call(rdram, ctx, runtime, fn); // virtual destructor (this, 3)
        child = next;
        setReg64(ctx, 6, reg64(ctx, 16));
        setReg64(ctx, 4, reg64(ctx, 17));
    }
    setReg64(ctx, 5, reg64(ctx, 18));
    call(rdram, ctx, runtime, 0x1FF188u); // Dtor_6A35D0(obj, flags)
    lq(16, sp + 0x30u);
    lq(17, sp + 0x20u);
    lq(18, sp + 0x10u);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
} // namespace fn_001f4178

// ===== 0x1F4210 DeleteObject_33EAF8 (was 001f4210_DeleteObject_33EAF8.cpp) =====
// 0x1F4210 DeleteObject_33EAF8(): when the object at 0x33EAF8 exists, its virtual deleting destructor runs (gcc 2
// vtable at obj+4, entry +8: {this delta (int16), function at +0xC}, called with (obj + delta, 3)); then the
// pointer is cleared.
#include "ps2x_decomp.h"
namespace fn_001f4210 {
PS2X_DECOMP(0x1F4210, DeleteObject_33EAF8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = ld32(rdram, 0x33EAF8u);
    setReg(ctx, 5, 3);
    setReg(ctx, 6, obj);
    if (obj != 0)
    {
        const uint32_t vtable = ld32(rdram, obj + 4u);
        const int16_t delta = static_cast<int16_t>(ld16(rdram, vtable + 8u));
        const uint32_t fn = ld32(rdram, vtable + 0xCu);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, fn);
        call(rdram, ctx, runtime, fn, {obj + static_cast<uint32_t>(static_cast<int32_t>(delta)), 3u, obj});
    }
    st32(rdram, 0x33EAF8u, 0);
    retVoid(ctx);
}
} // namespace fn_001f4210

// ===== 0x1F4258 ForwardIfKind_6F8918 (was 001f4258_ForwardIfKind_6F8918.cpp) =====
// 0x1F4258 ForwardIfKind_6F8918(a, ref): when ref+0 holds the kind kept at 0x6F8918 and ref+4 points somewhere,
// 0x1F4298(a, word (ref+4)+0xC) (tail); otherwise returns ref+0 (or 0 when ref+4 is empty).
#include "ps2x_decomp.h"
namespace fn_001f4258 {
PS2X_DECOMP(0x1F4258, ForwardIfKind_6F8918, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t ref = arg(ctx, 1);
    const uint32_t kind = ld32(rdram, 0x6F8918u);
    const uint32_t refKind = ld32(rdram, ref);
    setReg(ctx, 3, kind);
    if (refKind != kind)
    {
        ret(ctx, refKind);
        return;
    }
    const uint32_t target = ld32(rdram, ref + 4u);
    if (target == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 2, target);
    call(rdram, ctx, runtime, 0x1F4298u, {arg(ctx, 0), ld32(rdram, target + 0xCu)});
    retVoid(ctx);
}
} // namespace fn_001f4258

// ===== 0x1F4298 CallWithStates6And8Cleared (was 001f4298_CallWithStates6And8Cleared.cpp) =====
// 0x1F4298 CallWithStates6And8Cleared(obj): with the state functions at 0x730FD8 (+0x10 set(id, value), +0x14
// get(id, &value)): saves states 6 and 8 on the stack, sets both to 0, runs 0x1F39E0(obj->target (+0x10), &x, &y)
// on stack copies of the floats at obj+0x18 / +0x1C (only when there is a target), then calls set(6, &saved6) and
// set(8, &saved8) with the addresses of the saved values, as the game does.
#include "ps2x_decomp.h"
namespace fn_001f4298 {
PS2X_DECOMP(0x1F4298, CallWithStates6And8Cleared, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    constexpr uint32_t kStateFns = 0x730FD8u;
    Frame frame(ctx, 0x50);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[17], 16); // s1
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[18], 16); // s2
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t saved6 = frame.at(0x0), saved8 = frame.at(0x4), x = frame.at(0x8), y = frame.at(0xC);
    call(rdram, ctx, runtime, g.ld32(kStateFns + 0x14u), {6u, saved6});
    call(rdram, ctx, runtime, g.ld32(kStateFns + 0x14u), {8u, saved8});
    call(rdram, ctx, runtime, g.ld32(kStateFns + 0x10u), {6u, 0u});
    call(rdram, ctx, runtime, g.ld32(kStateFns + 0x10u), {8u, 0u});
    const uint32_t xBits = g.ld32(obj + 0x18u), yBits = g.ld32(obj + 0x1Cu);
    std::memcpy(&ctx->f[0], &xBits, 4);
    std::memcpy(&ctx->f[1], &yBits, 4);
    const uint32_t target = g.ld32(obj + 0x10u);
    st32(rdram, x, xBits);
    st32(rdram, y, yBits);
    if (target != 0)
        call(rdram, ctx, runtime, 0x1F39E0u, {target, x, y});
    call(rdram, ctx, runtime, g.ld32(kStateFns + 0x10u), {6u, saved6});
    call(rdram, ctx, runtime, g.ld32(kStateFns + 0x10u), {8u, saved8});
    // the epilogue reloads ra from the frame (a callee writing through &y can reach it, just past y)
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
    retVoid(ctx);
}
} // namespace fn_001f4298

// ===== 0x1F4358 PickBuffer (was 001f4358_PickBuffer.cpp) =====
// 0x1F4358 PickBuffer(obj, id): obj+0xC when id is set, obj+0x24 is set and id is obj+0x14; else obj+8.
#include "ps2x_decomp.h"
namespace fn_001f4358 {
PS2X_DECOMP(0x1F4358, PickBuffer, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t off = 8;
    if (reg64(ctx, 5) != 0 && g.ld32(obj + 0x24) != 0 && reg64(ctx, 5) == sext(g.ld32(obj + 0x14)))
        off = 0xC;
    ret(ctx, obj + off);
}
} // namespace fn_001f4358

// ===== 0x1F4388 SetRange15To34 (was 001f4388_SetRange15To34.cpp) =====
// 0x1F4388 SetRange15To34(obj): float obj+0x18 = 15.0, float obj+0x1C = 34.0 (15.0 is left in f0, 34.0 in f1).
#include "ps2x_decomp.h"
namespace fn_001f4388 {
PS2X_DECOMP(0x1F4388, SetRange15To34, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = asFloat(0x41700000u); // 15.0
    ctx->f[1] = asFloat(0x42080000u); // 34.0
    stf(rdram, obj + 0x18u, ctx->f[0]);
    stf(rdram, obj + 0x1Cu, ctx->f[1]);
    retVoid(ctx);
}
} // namespace fn_001f4388

// ===== 0x1F43A8 DestroyNode_1F43A8 (was 001f43a8_DestroyNode_1F43A8.cpp) =====
// 0x1F43A8 DestroyNode(node, flags): the destructor of a settings tree node (node {+0 child count, +4 first child
// link, +8 last child link, +0xC vtable, +0x10 id, +0x14 type, +0x18 value buffer, +0x1C size, +0x20 parent,
// +0x24 vtable}; links {+0 node, +4 next, +8 prev}). Sets the vtable at +0x24 (0x6A2808), deletes the children
// (DeleteListItems), takes its own link out of the parent's child list (if it is there: freed, count lowered),
// frees the value buffer, sets the vtable at +0xC (0x6A2820), frees every link of its own child list from the front,
// and with flags bit 0 frees the node itself.
#include "ps2x_decomp.h"
namespace fn_001f43a8 {
PS2X_DECOMP(0x1F43A8, DestroyNode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    const auto freeMem = [&](uint32_t p) { return call(rdram, ctx, runtime, 0x2022E0u, {p}); }; // OperatorDelete
    // unlinks a link from a list {+0 count, +4 first, +8 last}
    const auto unlink = [&](uint32_t list, uint32_t link) {
        const uint32_t prev = g.ld32(link + 8u), next = g.ld32(link + 4u);
        g.st32(prev == 0 ? list + 4u : prev + 4u, next);
        g.st32(next == 0 ? list + 8u : next + 8u, prev);
    };

    g.st32(node + 0x24u, 0x6A2808u);
    setReg(ctx, 2, 0x6A2808u);
    call(rdram, ctx, runtime, 0x1F4B28u, {node, flags}); // DeleteListItems
    const uint32_t parent = g.ld32(node + 0x20u);
    if (parent != 0)
    {
        g.st32(frame.at(0), node);
        uint32_t link = g.ld32(parent + 4u);
        while (link != 0 && g.ld32(link) != node)
            link = g.ld32(link + 4u);
        if (link != 0)
        {
            unlink(parent, link);
            freeMem(link);
            g.st32(parent, g.ld32(parent) - 1u);
        }
    }
    freeMem(g.ld32(node + 0x18u));
    uint32_t result = 0x6A2820u;
    g.st32(node + 0xCu, 0x6A2820u);
    while (g.ld32(node + 4u) != 0)
    {
        const uint32_t link = g.ld32(node + 4u);
        unlink(node, link);
        freeMem(link);
        g.st32(node, g.ld32(node) - 1u);
        result = 0;
    }
    if (flags & 1u)
        result = freeMem(node);
    ret(ctx, result);
}
} // namespace fn_001f43a8

// ===== 0x1F4510 SaveNode_1F4510 (was 001f4510_SaveNode_1F4510.cpp) =====
// 0x1F4510 SaveNode(node, &cursor, &space, flags): writes a settings tree node and, depth first, all its children at
// *cursor, moving the cursor on and lowering *space by what it wrote. A node is an 8-byte header {id, size rounded
// up to 4 (16 bits) | child count & 0xFFF << 16 | type << 28} built on the stack, then size-rounded-up bytes of its
// value buffer (+0x18), then with flags bit 0 the string at 0x6A2800 as {length + 4 rounded down to 4, that many
// bytes}. 0x1D7F70 = memcpy(dst, src, n). Returns what the last call or store leaves.
#include "ps2x_decomp.h"
namespace fn_001f4510 {
PS2X_DECOMP(0x1F4510, SaveNode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0), cursor = arg(ctx, 1), space = arg(ctx, 2);
    const uint32_t flags = arg(ctx, 3) & 0xFFFFu;
    constexpr uint32_t kName = 0x6A2800u;
    Frame frame(ctx, 0x90);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    for (int s = 0; s < 6; ++s)
        std::memcpy(mem(rdram, frame.at(0x80 - 0x10 * s)), &ctx->r[16 + s], 16); // s0..s5, all 128 bits (sq)
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const auto copy = [&](uint32_t src, uint32_t n) {
        call(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(cursor), src, n}); // memcpy
        g.st32(cursor, g.ld32(cursor) + n);
        const uint32_t left = g.ld32(space) - n;
        g.st32(space, left);
        return left;
    };

    // the header: the first word is written, then the second built over what the stack held
    const uint32_t header = frame.at(0);
    g.st32(header, g.ld32(node + 0x10u));
    const uint64_t type = g.ld32(node + 0x14u);
    uint64_t word = (g.ld64(header) & 0x0FFFFFFFFFFFFFFFull) | (type << 60);
    g.st64(header, word);
    g.st16(header + 4u, static_cast<uint16_t>((g.ld16(node + 0x1Cu) + 3u) & ~3u));
    const uint64_t count = g.ld32(node) & 0xFFFu;
    word = (g.ld64(header) & 0xF000FFFFFFFFFFFFull) | (count << 48);
    g.st64(header, word);
    setReg64(ctx, 8, count << 48);
    setReg64(ctx, 9, 0x0FFFFFFFFFFFFFFFull);
    setReg64(ctx, 10, 0xF000FFFFFFFFFFFFull);
    uint32_t result = copy(header, 8);
    const uint32_t size = g.ld16(header + 4u);
    result = copy(g.ld32(node + 0x18u), size);
    if (flags & 1u)
    {
        const uint32_t lengthWord = frame.at(0x10);
        g.st32(lengthWord, 0);
        const uint32_t length = call(rdram, ctx, runtime, 0x312AE0u, {kName}); // strlen
        g.st32(lengthWord, (length + 4u) & ~3u);
        copy(lengthWord, 4);
        result = copy(kName, g.ld32(lengthWord));
    }
    for (uint32_t link = g.ld32(node + 4u); link != 0; link = g.ld32(link + 4u))
        result = call(rdram, ctx, runtime, 0x1F4510u, {g.ld32(link), cursor, space, flags});
    ret(ctx, result);
}
} // namespace fn_001f4510

// ===== 0x1F46D8 LoadNode_1F46D8 (was 001f46d8_LoadNode_1F46D8.cpp) =====
// 0x1F46D8 LoadNode(parent, &cursor, flags): reads one node that SaveNode wrote at *cursor (header {id, size (16
// bits) | child count & 0xFFF << 16 | type << 28}, then the value) and moves the cursor past the value. The node is
// the parent itself when the ids match, else the first child found by FindById10(child, id, 0); when there is none
// a new 0x28-byte node is made (0x2023C0(0x28, 2); vtables 0x6A2820 / 0x6A2808, id, type, parent, rest 0) and linked
// at the end of the parent's child list (0x202160(0xC) link). Its value is set (SetValueBuffer(node, value, size)).
// With flags bit 0 a {length, bytes} string after it is skipped. Then the children are read into it, one call each
// (the count read again every time). Returns 0.
#include "ps2x_decomp.h"
namespace fn_001f46d8 {
PS2X_DECOMP(0x1F46D8, LoadNode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t parent = arg(ctx, 0), cursor = arg(ctx, 1);
    const uint32_t flags = arg(ctx, 2) & 0xFFFFu;
    const Frame frame(ctx, 0xB0);

    const uint32_t header = g.ld32(cursor);
    const uint32_t value = header + 8u;
    g.st32(cursor, value + g.ld16(header + 4u));
    const uint32_t type = g.ld32(header + 4u) >> 28;
    const uint32_t id = g.ld32(header);
    const uint32_t size = g.ld16(header + 4u);
    g.st32(frame.at(0), type);

    uint32_t node = g.ld32(parent + 0x10u) == id ? parent : 0u;
    if (node == 0)
    {
        for (uint32_t link = g.ld32(parent + 4u); link != 0 && node == 0; link = g.ld32(link + 4u))
            node = call(rdram, ctx, runtime, 0x1F4EE0u, {g.ld32(link), id, 0u}); // FindById10
    }
    if (node == 0)
    {
        node = call(rdram, ctx, runtime, 0x2023C0u, {0x28u, 2u});
        g.st32(node + 0xCu, 0x6A2820u);
        g.st32(node + 0x24u, 0x6A2808u);
        g.st32(node + 0x10u, id);
        g.st32(node + 0x14u, g.ld32(frame.at(0)));
        g.st32(node + 0x0u, 0);
        g.st32(node + 0x4u, 0);
        g.st32(node + 0x8u, 0);
        g.st32(node + 0x18u, 0);
        g.st32(node + 0x1Cu, 0);
        g.st32(node + 0x20u, parent);
        setReg(ctx, 3, g.ld32(frame.at(0)));
        call(rdram, ctx, runtime, 0x1F5248u, {node, value, size}); // SetValueBuffer
        const uint32_t link = call(rdram, ctx, runtime, 0x202160u, {0xCu});
        const uint32_t last = g.ld32(parent + 8u);
        g.st32(link + 0u, node);
        g.st32(link + 8u, last);
        g.st32(link + 4u, 0);
        if (last != 0)
            g.st32(last + 4u, link);
        if (g.ld32(parent + 4u) == 0)
            g.st32(parent + 4u, link);
        g.st32(parent + 8u, link);
        g.st32(parent, g.ld32(parent) + 1u);
    }
    else
    {
        call(rdram, ctx, runtime, 0x1F5248u, {node, value, size}); // SetValueBuffer
    }
    if (flags & 1u)
    {
        const uint32_t at = g.ld32(cursor);
        g.st32(cursor, at + g.ld32(at) + 4u);
    }
    for (uint32_t k = 0; k < (g.ld16(header + 6u) & 0xFFFu); ++k)
        call(rdram, ctx, runtime, 0x1F46D8u, {node, cursor, flags});
    ret(ctx, 0);
}
} // namespace fn_001f46d8

// ===== 0x1F48D0 FindOrCreate_6B4144 (was 001f48d0_FindOrCreate_6B4144.cpp) =====
// 0x1F48D0 FindOrCreate_6B4144(): r = 0x1F4E98(word 0x6B4144, word 0x33EB00, 1); when r is 0,
// 0x1F4B88(word 0x6B4144, word 0x33EB00) instead (tail). Returns r / that result.
#include "ps2x_decomp.h"
namespace fn_001f48d0 {
PS2X_DECOMP(0x1F48D0, FindOrCreate_6B4144, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t found = call(rdram, ctx, runtime, 0x1F4E98u, {ld32(rdram, 0x6B4144u), ld32(rdram, 0x33EB00u), 1u});
    if (found != 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x1F4B88u, {ld32(rdram, 0x6B4144u), ld32(rdram, 0x33EB00u)});
    retVoid(ctx);
}
} // namespace fn_001f48d0

// ===== 0x1F4920 Find1F4E98ThenMethodC (was 001f4920_Find1F4E98ThenMethodC.cpp) =====
// 0x1F4920 Find1F4E98ThenMethodC(): h = 0x1F4E98(word at 0x6B4144, word at 0x33EB00, 1); when h is not 0, h's method
// at (h+0x24)+0xC (this-offset the s16 at +8) is called with (h + offset, 3, h). Returns 0 when h is 0.
#include "ps2x_decomp.h"
namespace fn_001f4920 {
PS2X_DECOMP(0x1F4920, Find1F4E98ThenMethodC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x1F4E98u, {g.ld32(0x6B4144u), g.ld32(0x33EB00u), 1u});
    const uint64_t h64 = reg64(ctx, 2);
    const uint32_t h = static_cast<uint32_t>(h64);
    setReg64(ctx, 6, h64);
    setReg(ctx, 5, 3);
    if (h64 == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t cls = g.ld32(h + 0x24u);
    setReg(ctx, 2, cls);
    setReg(ctx, 4, h + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(cls + 8u)))));
    call(rdram, ctx, runtime, g.ld32(cls + 0xCu));
    retVoid(ctx);
}
} // namespace fn_001f4920

// ===== 0x1F4970 Init6B4144_1F4998 (was 001f4970_Init6B4144_1F4998.cpp) =====
// 0x1F4970 Init6B4144_1F4998(): the word at 0x6B4144 = 0x1F4998(0x6A27F8); returns it.
#include "ps2x_decomp.h"
namespace fn_001f4970 {
PS2X_DECOMP(0x1F4970, Init6B4144_1F4998, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x1F4998u, {0x6A27F8u});
    g.st32(0x6B4144u, reg(ctx, 2));
    retVoid(ctx);
}
} // namespace fn_001f4970

// ===== 0x1F4998 NewAndInit1F4A90 (was 001f4998_NewAndInit1F4A90.cpp) =====
// 0x1F4998 NewAndInit1F4A90(p): obj = 0x2023C0(0x28, 2) (allocate), then 0x1F4A90(obj, 0, p, 0, 0, -1) (tail).
#include "ps2x_decomp.h"
namespace fn_001f4998 {
PS2X_DECOMP(0x1F4998, NewAndInit1F4A90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t p = arg(ctx, 0);
    const uint32_t obj = call(rdram, ctx, runtime, 0x2023C0u, {0x28u, 2u});
    call(rdram, ctx, runtime, 0x1F4A90u, {obj, 0u, p, 0u, 0u, 0xFFFFFFFFu});
    retVoid(ctx);
}
} // namespace fn_001f4998

// ===== 0x1F49E0 Dtor_6A2820 (was 001f49e0_Dtor_6A2820.cpp) =====
// 0x1F49E0 Dtor_6A2820(list, flags): destructor of a list {+0 count, +4 head, +8 tail, +0xC vtable}: sets the vtable
// to 0x6A2820, unlinks and frees (0x2022E0) every 12-byte link {+0 item, +4 next, +8 prev} from the head (the
// link's fields re-read for the second half of the unlink, as the game does), then frees the list itself when
// flags bit 0 is set. Returns 0 when it does not free.
#include "ps2x_decomp.h"
namespace fn_001f49e0 {
PS2X_DECOMP(0x1F49E0, Dtor_6A2820, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(list + 0xCu, 0x6A2820u);
    for (uint32_t link = g.ld32(list + 0x4u); link != 0; link = g.ld32(list + 0x4u))
    {
        const uint32_t prev = g.ld32(link + 0x8u), next = g.ld32(link + 0x4u);
        g.st32(prev != 0 ? prev + 0x4u : list + 0x4u, next);
        const uint32_t next2 = g.ld32(link + 0x4u), prev2 = g.ld32(link + 0x8u);
        g.st32(next2 != 0 ? next2 + 0x8u : list + 0x8u, prev2);
        call(rdram, ctx, runtime, 0x2022E0u, {link});
        g.st32(list + 0x0u, g.ld32(list + 0x0u) - 1u);
    }
    if (flags & 1u)
        call(rdram, ctx, runtime, 0x2022E0u, {list});
    else
        ret(ctx, 0);
    retVoid(ctx);
}
} // namespace fn_001f49e0

// ===== 0x1F4A90 InitEntry_6A2808 (was 001f4a90_InitEntry_6A2808.cpp) =====
// 0x1F4A90 InitEntry_6A2808(obj, owner, name, d, a, b): obj {+0x20 owner, +0 / +4 / +8 / +0x18 / +0x1C 0, +0x14 d,
// +0xC 0x6A2820, +0x24 0x6A2808, +0x10 IdHash(name, -1) (0x197100)}; then 0x1F5248(obj, a, b). Returns obj.
#include "ps2x_decomp.h"
namespace fn_001f4a90 {
PS2X_DECOMP(0x1F4A90, InitEntry_6A2808, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 2), a = arg(ctx, 4), b = arg(ctx, 5);
    g.st32(obj + 0x20u, arg(ctx, 1));
    g.st32(obj + 0x0u, 0);
    g.st32(obj + 0x4u, 0);
    g.st32(obj + 0x8u, 0);
    g.st32(obj + 0x10u, 0);
    g.st32(obj + 0x18u, 0);
    g.st32(obj + 0x1Cu, 0);
    g.st32(obj + 0x14u, arg(ctx, 3));
    g.st32(obj + 0xCu, 0x6A2820u);
    g.st32(obj + 0x24u, 0x6A2808u);
    g.st32(obj + 0x10u, call(rdram, ctx, runtime, 0x197100u, {name, 0xFFFFFFFFu}));
    call(rdram, ctx, runtime, 0x1F5248u, {obj, a, b});
    ret(ctx, obj);
}
} // namespace fn_001f4a90

// ===== 0x1F4B28 DeleteListItems (was 001f4b28_DeleteListItems.cpp) =====
// 0x1F4B28 DeleteListItems(list): for each node of the list at list+4 (node {+0 item, +4 next}; next is read before
// the item goes): an item that is not 0 has its virtual deleting destructor run (gcc 2 vtable at item+0x24, entry
// +8: {delta (int16), function at +0xC}, called with (item + delta, 3)). The nodes themselves stay.
#include "ps2x_decomp.h"
namespace fn_001f4b28 {
PS2X_DECOMP(0x1F4B28, DeleteListItems, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    uint32_t node = ld32(rdram, arg(ctx, 0) + 4u);
    while (node != 0)
    {
        const uint32_t next = ld32(rdram, node + 4u);
        const uint32_t item = ld32(rdram, node);
        node = next;
        if (item == 0)
            continue;
        const uint32_t vtable = ld32(rdram, item + 0x24u);
        const int16_t delta = static_cast<int16_t>(ld16(rdram, vtable + 8u));
        const uint32_t fn = ld32(rdram, vtable + 0xCu);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, fn);
        call(rdram, ctx, runtime, fn, {item + static_cast<uint32_t>(static_cast<int32_t>(delta)), 3u, item});
    }
    retVoid(ctx);
}
} // namespace fn_001f4b28

// ===== 0x1F4B88 Call1F5080Mode0 (was 001f4b88_Call1F5080Mode0.cpp) =====
// 0x1F4B88 Call1F5080Mode0(a, b): 0x1F5080(a, b, 0, 0, -1).
#include "ps2x_decomp.h"
namespace fn_001f4b88 {
PS2X_DECOMP(0x1F4B88, Call1F5080Mode0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 6, 0);
    setReg(ctx, 7, 0);
    setReg(ctx, 8, 0xFFFFFFFFu);
    call(rdram, ctx, runtime, 0x1F5080u);
    retVoid(ctx);
}
} // namespace fn_001f4b88

// ===== 0x1F4BB8 Call1F5080Mode1Ref (was 001f4bb8_Call1F5080Mode1Ref.cpp) =====
// 0x1F4BB8 Call1F5080Mode1Ref(a, b, c): 0x1F5080(a, b, 1, &c, -1) with c on the stack (0x20-byte frame, the return
// address saved at +0x10).
#include "ps2x_decomp.h"
namespace fn_001f4bb8 {
PS2X_DECOMP(0x1F4BB8, Call1F5080Mode1Ref, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st32(f.at(0), arg(ctx, 2));
    g.st64(f.at(0x10), reg64(ctx, 31));
    setReg(ctx, 6, 1);
    setReg(ctx, 7, f.at(0));
    setReg(ctx, 8, 0xFFFFFFFFu);
    call(rdram, ctx, runtime, 0x1F5080u);
    retVoid(ctx);
}
} // namespace fn_001f4bb8

// ===== 0x1F4BE0 Call1F5080Mode2Ref (was 001f4be0_Call1F5080Mode2Ref.cpp) =====
// 0x1F4BE0 Call1F5080Mode2Ref(a, b, c): 0x1F5080(a, b, 2, &c, -1) (as 0x1F4BB8).
#include "ps2x_decomp.h"
namespace fn_001f4be0 {
PS2X_DECOMP(0x1F4BE0, Call1F5080Mode2Ref, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st32(f.at(0), arg(ctx, 2));
    g.st64(f.at(0x10), reg64(ctx, 31));
    setReg(ctx, 6, 2);
    setReg(ctx, 7, f.at(0));
    setReg(ctx, 8, 0xFFFFFFFFu);
    call(rdram, ctx, runtime, 0x1F5080u);
    retVoid(ctx);
}
} // namespace fn_001f4be0

// ===== 0x1F4C08 Call1F5080Mode3Ref (was 001f4c08_Call1F5080Mode3Ref.cpp) =====
// 0x1F4C08 Call1F5080Mode3Ref(a, b, c): 0x1F5080(a, b, 3, &c, -1) (as 0x1F4BB8).
#include "ps2x_decomp.h"
namespace fn_001f4c08 {
PS2X_DECOMP(0x1F4C08, Call1F5080Mode3Ref, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st32(f.at(0), arg(ctx, 2));
    g.st64(f.at(0x10), reg64(ctx, 31));
    setReg(ctx, 6, 3);
    setReg(ctx, 7, f.at(0));
    setReg(ctx, 8, 0xFFFFFFFFu);
    call(rdram, ctx, runtime, 0x1F5080u);
    retVoid(ctx);
}
} // namespace fn_001f4c08

// ===== 0x1F4C30 Call1F5080Mode5Float (was 001f4c30_Call1F5080Mode5Float.cpp) =====
// 0x1F4C30 Call1F5080Mode5Float(a, b, v f12): 0x1F5080(a, b, 5, &v, -1) with v on the stack (0x20-byte frame,
// return address at +0x10).
#include "ps2x_decomp.h"
namespace fn_001f4c30 {
PS2X_DECOMP(0x1F4C30, Call1F5080Mode5Float, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    g.stf(f.at(0), ctx->f[12]);
    setReg(ctx, 6, 5);
    setReg(ctx, 7, f.at(0));
    setReg(ctx, 8, 0xFFFFFFFFu);
    call(rdram, ctx, runtime, 0x1F5080u);
    retVoid(ctx);
}
} // namespace fn_001f4c30

// ===== 0x1F4C58 Call1F5080Mode7_1F4C58 (was 001f4c58_Call1F5080Mode7_1F4C58.cpp) =====
// 0x1F4C58 Call1F5080Mode7_1F4C58(a, b, c): 0x1F5080(a, b, 7, c, -1).
#include "ps2x_decomp.h"
namespace fn_001f4c58 {
PS2X_DECOMP(0x1F4C58, Call1F5080Mode7_1F4C58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 7, reg64(ctx, 6));
    setReg(ctx, 6, 7);
    setReg(ctx, 8, 0xFFFFFFFFu);
    call(rdram, ctx, runtime, 0x1F5080u);
    retVoid(ctx);
}
} // namespace fn_001f4c58

// ===== 0x1F4C80 Call1F5080Mode7_1F4C80 (was 001f4c80_Call1F5080Mode7_1F4C80.cpp) =====
// 0x1F4C80 Call1F5080Mode7_1F4C80(a, b, c): 0x1F5080(a, b, 7, c, -1) (same code as 0x1F4C58).
#include "ps2x_decomp.h"
namespace fn_001f4c80 {
PS2X_DECOMP(0x1F4C80, Call1F5080Mode7_1F4C80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 7, reg64(ctx, 6));
    setReg(ctx, 6, 7);
    setReg(ctx, 8, 0xFFFFFFFFu);
    call(rdram, ctx, runtime, 0x1F5080u);
    retVoid(ctx);
}
} // namespace fn_001f4c80

// ===== 0x1F4CA8 Call1F5080Mode8 (was 001f4ca8_Call1F5080Mode8.cpp) =====
// 0x1F4CA8 Call1F5080Mode8(a, b, c, d): 0x1F5080(a, b, 8, c, d).
#include "ps2x_decomp.h"
namespace fn_001f4ca8 {
PS2X_DECOMP(0x1F4CA8, Call1F5080Mode8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 8, reg64(ctx, 7));
    setReg64(ctx, 7, reg64(ctx, 6));
    setReg(ctx, 6, 8);
    call(rdram, ctx, runtime, 0x1F5080u);
    retVoid(ctx);
}
} // namespace fn_001f4ca8

// ===== 0x1F4CD0 Call1F50E8Mode7 (was 001f4cd0_Call1F50E8Mode7.cpp) =====
// 0x1F4CD0 Call1F50E8Mode7(a, b, c): 0x1F50E8(a, b, 7, c, -1).
#include "ps2x_decomp.h"
namespace fn_001f4cd0 {
PS2X_DECOMP(0x1F4CD0, Call1F50E8Mode7, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 7, reg64(ctx, 6));
    setReg(ctx, 6, 7);
    setReg(ctx, 8, 0xFFFFFFFFu);
    call(rdram, ctx, runtime, 0x1F50E8u);
    retVoid(ctx);
}
} // namespace fn_001f4cd0

// ===== 0x1F4CF8 Call1F50E8Mode8 (was 001f4cf8_Call1F50E8Mode8.cpp) =====
// 0x1F4CF8 Call1F50E8Mode8(a, b, c, d): 0x1F50E8(a, b, 8, c, d).
#include "ps2x_decomp.h"
namespace fn_001f4cf8 {
PS2X_DECOMP(0x1F4CF8, Call1F50E8Mode8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 8, reg64(ctx, 7));
    setReg64(ctx, 7, reg64(ctx, 6));
    setReg(ctx, 6, 8);
    call(rdram, ctx, runtime, 0x1F50E8u);
    retVoid(ctx);
}
} // namespace fn_001f4cf8

// ===== 0x1F4D20 Call1F5340Kind1 (was 001f4d20_Call1F5340Kind1.cpp) =====
// 0x1F4D20 Call1F5340Kind1(a, b, c): 0x1F5340(a, b, 1, c, 0).
#include "ps2x_decomp.h"
namespace fn_001f4d20 {
PS2X_DECOMP(0x1F4D20, Call1F5340Kind1, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 7, reg64(ctx, 6));
    setReg(ctx, 6, 1);
    setReg(ctx, 8, 0);
    call(rdram, ctx, runtime, 0x1F5340u);
    retVoid(ctx);
}
} // namespace fn_001f4d20

// ===== 0x1F4D48 Call1F5340Kind2 (was 001f4d48_Call1F5340Kind2.cpp) =====
// 0x1F4D48 Call1F5340Kind2(a, b, c): 0x1F5340(a, b, 2, c, 0).
#include "ps2x_decomp.h"
namespace fn_001f4d48 {
PS2X_DECOMP(0x1F4D48, Call1F5340Kind2, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 7, reg64(ctx, 6));
    setReg(ctx, 6, 2);
    setReg(ctx, 8, 0);
    call(rdram, ctx, runtime, 0x1F5340u);
    retVoid(ctx);
}
} // namespace fn_001f4d48
