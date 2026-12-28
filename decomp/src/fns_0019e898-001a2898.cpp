// Hand-written game functions 0x19E898 to 0x1A2898 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x19E898 DestroyResource_19E898
//   0x19E908 NewKeyObject_19E908
//   0x19E988 DestroyResource_19E988
//   0x19E9F8 NewKeyObject_19E9F8
//   0x19EA60 DestroyResource_19EA60
//   0x19EAD0 NewKeyObject_19EAD0
//   0x19EB50 DestroyResource_19EB50
//   0x19EBC0 NewKeyObject_19EBC0
//   0x19EC28 DestroyObject69A5B8_19EC28
//   0x19EC80 NewKeyObject_19EC80
//   0x19ED38 DestroyResource_19ED38
//   0x19EDA8 NewKeyObject_19EDA8
//   0x19EE10 DestroyResource_19EE10
//   0x19EE80 NewKeyObject_19EE80
//   0x19EEE0 DestroyResourceList_19EEE0
//   0x19EFC0 NewWithOwner_19EFC0
//   0x19F010 DestroyObject69A568_19F010
//   0x19F038 NewKeyObject_19F038
//   0x19F090 CallStrcmpEx_19F090
//   0x19F0B8 Global339084_19F0B8
//   0x19F0D0 ReportAndReset_19F0D0
//   0x19F108 Delete_19F108
//   0x19F138 CheckTextureFormat
//   0x19F330 StartWithCallback_19F330
//   0x19F368 SetupTrack_19F368
//   0x19F630 PickTransitionByConditions
//   0x19F830 FireAnimEvents_19F830
//   0x19F9F0 FireAnimSounds_19F9F0
//   0x19FBF8 UpdateParts_19FBF8
//   0x19FD90 Destruct_19FD90
//   0x19FEB8 ResetTrack
//   0x19FF10 HasNextNext
//   0x19FF28 GetOrAddNamedSlot1
//   0x19FFF0 GetOrAddNamedSlot2
//   0x1A00B8 SetEntryValueByName
//   0x1A0190 FindEntryByName20
//   0x1A0208 SelectEntry98
//   0x1A0278 MarkInRange_1A0278
//   0x1A0340 Clear20At870
//   0x1A0368 FireKeys_1A0368
//   0x1A04C8 FindSubName98
//   0x1A05E8 Entry98_1A05E8
//   0x1A0610 GetEntry84C
//   0x1A0630 SetEntry84C
//   0x1A0650 Tick_1A0650
//   0x1A06E8 SelectEntryByName98
//   0x1A0808 CurEntry98Plus30
//   0x1A0828 CurEntry98Sub32
//   0x1A0860 CurEntry98Plus4
//   0x1A0880 CurEntry98Float54
//   0x1A08A0 CurEntry98Word50
//   0x1A08C0 CurEntry98GetVec5C
//   0x1A0920 FindByName32_804
//   0x1A09B8 Entry98GetVec5C
//   0x1A0A00 CurEntry98FindSpan
//   0x1A0AB8 KeyValue_1A0AB8
//   0x1A0BA0 CurEntry98Kind
//   0x1A0BE0 Compare_1A0BE0
//   0x1A0CB0 Compare_1A0CB0
//   0x1A0DD8 LoadAreaData_1A0DD8
//   0x1A1198 FreeModelSet_1A1198
//   0x1A1430 InitPlayer_1A1430
//   0x1A15A8 IsInSenseRange_1A15A8
//   0x1A1768 SetMode_1A1768
//   0x1A1898 ChooseSpawnPoint_1A1898
//   0x1A1C18 UpdateFlicker_1A1C18
//   0x1A1DF8 GetChaseDirection_1A1DF8
//   0x1A2370 RandRangeMax134C
//   0x1A2400 Destroy_1A2400
//   0x1A24A8 InReach_1A24A8
//   0x1A25A8 MoveTo_1A25A8
//   0x1A2698 Reset1334_1AAF90
//   0x1A26C0 Facing_1A26C0
//   0x1A27D8 InRangeXZ_12D4
//   0x1A2898 InitSoundState_1A2898

// ===== 0x19E898 DestroyResource_19E898 (was 0019e898_DestroyResource_19E898.cpp) =====
// 0x19E898 DestroyResource_19E898(obj, flags): destructor of a resource holder: sets the vtable +0x3C to 0x69A7E8, takes its size
// (+0x24) off its pool's total ([+0x38]+0xC) and off the global total [0x5C0160], lets go of the resource +0x18
// (FreeMina_196F00) and runs the base destructor Dtor_6A3A00(obj, flags).
#include "ps2x_decomp.h"
namespace fn_0019e898 {
PS2X_DECOMP(0x19E898, DestroyResource_19E898, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint64_t objReg = reg64(ctx, 4), flagsReg = reg64(ctx, 5);
    const uint32_t obj = arg(ctx, 0);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    setReg64(ctx, 16, objReg);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg(ctx, 7, 0x5C0000u);
    g.st32(obj + 0x3Cu, 0x69A7E8u);
    setReg64(ctx, 17, flagsReg);
    const uint32_t pool = g.ld32(obj + 0x38u), size = g.ld32(obj + 0x24u);
    setReg(ctx, 6, pool);
    setReg(ctx, 4, size);
    setReg(ctx, 2, g.ld32(pool + 0xCu) - size);
    g.st32(pool + 0xCu, g.ld32(pool + 0xCu) - size);
    setReg(ctx, 3, g.ld32(0x5C0160u) - size);
    g.st32(0x5C0160u, g.ld32(0x5C0160u) - size);
    setReg(ctx, 4, g.ld32(obj + 0x18u));
    call(rdram, ctx, runtime, 0x196F00u, {}); // FreeMina_196F00(resource)
    setReg64(ctx, 4, objReg);
    setReg64(ctx, 5, flagsReg);
    call(rdram, ctx, runtime, 0x201658u, {}); // Dtor_6A3A00(obj, flags)
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_0019e898

// ===== 0x19E908 NewKeyObject_19E908 (was 0019e908_NewKeyObject_19E908.cpp) =====
// 0x19E908 NewKeyObject_19E908(src, unused, unused, x): allocates 0x40 bytes (func_2023C0 (0x2023C0)(0x40, 2)),
// InitKeyObj_5C0168 (0x2015C8)(it), vtable +0x3C = 0x69A7E8, +0x18 = func_196E60 (0x196E60)(x, src->+8); returns it
#include "ps2x_decomp.h"
namespace fn_0019e908 {
PS2X_DECOMP(0x19E908, NewKeyObject_19E908, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = arg(ctx, 0);
    const uint64_t x = reg64(ctx, 7);
    call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
    const uint64_t objWhole = reg64(ctx, 2);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const uint32_t key = g.ld32(src + 8);
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x2015C8u);
    g.st32(obj + 0x3C, 0x69A7E8u);
    setReg64(ctx, 4, x);
    setReg(ctx, 5, key);
    g.st32(obj + 0x18, call(rdram, ctx, runtime, 0x196E60u));
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_0019e908

// ===== 0x19E988 DestroyResource_19E988 (was 0019e988_DestroyResource_19E988.cpp) =====
// 0x19E988 DestroyResource_19E988(obj, flags): destructor of a resource holder: sets the vtable +0x3C to 0x69A798, takes its size
// (+0x24) off its pool's total ([+0x38]+0xC) and off the global total [0x5C0160], lets go of the resource +0x18
// (FreeWithBuffer_196938) and runs the base destructor Dtor_6A3A00(obj, flags).
#include "ps2x_decomp.h"
namespace fn_0019e988 {
PS2X_DECOMP(0x19E988, DestroyResource_19E988, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint64_t objReg = reg64(ctx, 4), flagsReg = reg64(ctx, 5);
    const uint32_t obj = arg(ctx, 0);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    setReg64(ctx, 16, objReg);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg(ctx, 7, 0x5C0000u);
    g.st32(obj + 0x3Cu, 0x69A798u);
    setReg64(ctx, 17, flagsReg);
    const uint32_t pool = g.ld32(obj + 0x38u), size = g.ld32(obj + 0x24u);
    setReg(ctx, 6, pool);
    setReg(ctx, 4, size);
    setReg(ctx, 2, g.ld32(pool + 0xCu) - size);
    g.st32(pool + 0xCu, g.ld32(pool + 0xCu) - size);
    setReg(ctx, 3, g.ld32(0x5C0160u) - size);
    g.st32(0x5C0160u, g.ld32(0x5C0160u) - size);
    setReg(ctx, 4, g.ld32(obj + 0x18u));
    call(rdram, ctx, runtime, 0x196938u, {}); // FreeWithBuffer_196938(resource)
    setReg64(ctx, 4, objReg);
    setReg64(ctx, 5, flagsReg);
    call(rdram, ctx, runtime, 0x201658u, {}); // Dtor_6A3A00(obj, flags)
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_0019e988

// ===== 0x19E9F8 NewKeyObject_19E9F8 (was 0019e9f8_NewKeyObject_19E9F8.cpp) =====
// 0x19E9F8 NewKeyObject_19E9F8(unused, unused, unused, x): allocates 0x40 bytes (func_2023C0 (0x2023C0)(0x40, 2)),
// InitKeyObj_5C0168_2015C8 (0x2015C8)(it), its vtable (+0x3C) = 0x69A798, and +0x18 = func_1968A8 (0x1968A8)(x);
// returns it
#include "ps2x_decomp.h"
namespace fn_0019e9f8 {
PS2X_DECOMP(0x19E9F8, NewKeyObject_19E9F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 7);
    const uint32_t obj = call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
    call(rdram, ctx, runtime, 0x2015C8u, {obj});
    setReg(ctx, 3, 0x69A798u);
    setReg64(ctx, 4, x);
    g.st32(obj + 0x3C, 0x69A798u);
    g.st32(obj + 0x18, call(rdram, ctx, runtime, 0x1968A8u));
    ret(ctx, obj);
}
} // namespace fn_0019e9f8

// ===== 0x19EA60 DestroyResource_19EA60 (was 0019ea60_DestroyResource_19EA60.cpp) =====
// 0x19EA60 DestroyResource_19EA60(obj, flags): destructor of a resource holder: sets the vtable +0x3C to 0x69A658, takes its size
// (+0x24) off its pool's total ([+0x38]+0xC) and off the global total [0x5C0160], lets go of the resource +0x18
// (FreeBuffersAndDelete_194FC8) and runs the base destructor Dtor_6A3A00(obj, flags).
#include "ps2x_decomp.h"
namespace fn_0019ea60 {
PS2X_DECOMP(0x19EA60, DestroyResource_19EA60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint64_t objReg = reg64(ctx, 4), flagsReg = reg64(ctx, 5);
    const uint32_t obj = arg(ctx, 0);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    setReg64(ctx, 16, objReg);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg(ctx, 7, 0x5C0000u);
    g.st32(obj + 0x3Cu, 0x69A658u);
    setReg64(ctx, 17, flagsReg);
    const uint32_t pool = g.ld32(obj + 0x38u), size = g.ld32(obj + 0x24u);
    setReg(ctx, 6, pool);
    setReg(ctx, 4, size);
    setReg(ctx, 2, g.ld32(pool + 0xCu) - size);
    g.st32(pool + 0xCu, g.ld32(pool + 0xCu) - size);
    setReg(ctx, 3, g.ld32(0x5C0160u) - size);
    g.st32(0x5C0160u, g.ld32(0x5C0160u) - size);
    setReg(ctx, 4, g.ld32(obj + 0x18u));
    call(rdram, ctx, runtime, 0x194FC8u, {}); // FreeBuffersAndDelete_194FC8(resource)
    setReg64(ctx, 4, objReg);
    setReg64(ctx, 5, flagsReg);
    call(rdram, ctx, runtime, 0x201658u, {}); // Dtor_6A3A00(obj, flags)
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_0019ea60

// ===== 0x19EAD0 NewKeyObject_19EAD0 (was 0019ead0_NewKeyObject_19EAD0.cpp) =====
// 0x19EAD0 NewKeyObject_19EAD0(src, unused, unused, x): allocates 0x40 bytes (func_2023C0 (0x2023C0)(0x40, 2)),
// InitKeyObj_5C0168 (0x2015C8)(it), vtable +0x3C = 0x69A658, +0x18 = func_194DB8 (0x194DB8)(x, src->+8); returns it
#include "ps2x_decomp.h"
namespace fn_0019ead0 {
PS2X_DECOMP(0x19EAD0, NewKeyObject_19EAD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = arg(ctx, 0);
    const uint64_t x = reg64(ctx, 7);
    call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
    const uint64_t objWhole = reg64(ctx, 2);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const uint32_t key = g.ld32(src + 8);
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x2015C8u);
    g.st32(obj + 0x3C, 0x69A658u);
    setReg64(ctx, 4, x);
    setReg(ctx, 5, key);
    g.st32(obj + 0x18, call(rdram, ctx, runtime, 0x194DB8u));
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_0019ead0

// ===== 0x19EB50 DestroyResource_19EB50 (was 0019eb50_DestroyResource_19EB50.cpp) =====
// 0x19EB50 DestroyResource_19EB50(obj, flags): destructor of a resource holder: sets the vtable +0x3C to 0x69A608, takes its size
// (+0x24) off its pool's total ([+0x38]+0xC) and off the global total [0x5C0160], lets go of the resource +0x18
// (DeleteArrayAndObject_195780) and runs the base destructor Dtor_6A3A00(obj, flags).
#include "ps2x_decomp.h"
namespace fn_0019eb50 {
PS2X_DECOMP(0x19EB50, DestroyResource_19EB50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint64_t objReg = reg64(ctx, 4), flagsReg = reg64(ctx, 5);
    const uint32_t obj = arg(ctx, 0);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    setReg64(ctx, 16, objReg);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg(ctx, 7, 0x5C0000u);
    g.st32(obj + 0x3Cu, 0x69A608u);
    setReg64(ctx, 17, flagsReg);
    const uint32_t pool = g.ld32(obj + 0x38u), size = g.ld32(obj + 0x24u);
    setReg(ctx, 6, pool);
    setReg(ctx, 4, size);
    setReg(ctx, 2, g.ld32(pool + 0xCu) - size);
    g.st32(pool + 0xCu, g.ld32(pool + 0xCu) - size);
    setReg(ctx, 3, g.ld32(0x5C0160u) - size);
    g.st32(0x5C0160u, g.ld32(0x5C0160u) - size);
    setReg(ctx, 4, g.ld32(obj + 0x18u));
    call(rdram, ctx, runtime, 0x195780u, {}); // DeleteArrayAndObject_195780(resource)
    setReg64(ctx, 4, objReg);
    setReg64(ctx, 5, flagsReg);
    call(rdram, ctx, runtime, 0x201658u, {}); // Dtor_6A3A00(obj, flags)
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_0019eb50

// ===== 0x19EBC0 NewKeyObject_19EBC0 (was 0019ebc0_NewKeyObject_19EBC0.cpp) =====
// 0x19EBC0 NewKeyObject_19EBC0(unused, unused, unused, x): allocates 0x40 bytes (func_2023C0 (0x2023C0)(0x40, 2)),
// InitKeyObj_5C0168_2015C8 (0x2015C8)(it), its vtable (+0x3C) = 0x69A608, and +0x18 = func_1953C8 (0x1953C8)(x);
// returns it
#include "ps2x_decomp.h"
namespace fn_0019ebc0 {
PS2X_DECOMP(0x19EBC0, NewKeyObject_19EBC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 7);
    const uint32_t obj = call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
    call(rdram, ctx, runtime, 0x2015C8u, {obj});
    setReg(ctx, 3, 0x69A608u);
    setReg64(ctx, 4, x);
    g.st32(obj + 0x3C, 0x69A608u);
    g.st32(obj + 0x18, call(rdram, ctx, runtime, 0x1953C8u));
    ret(ctx, obj);
}
} // namespace fn_0019ebc0

// ===== 0x19EC28 DestroyObject69A5B8_19EC28 (was 0019ec28_DestroyObject69A5B8_19EC28.cpp) =====
// 0x19EC28 DestroyObject69A5B8_19EC28(obj, flags): destructor: sets the vtable +0x3C to 0x69A5B8, frees the array
// at +0x18 when there is one (OperatorDeleteArray) and runs the base destructor Dtor_6A3A00(obj, flags).
#include "ps2x_decomp.h"
namespace fn_0019ec28 {
PS2X_DECOMP(0x19EC28, DestroyObject69A5B8_19EC28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint64_t objReg = reg64(ctx, 4), flagsReg = reg64(ctx, 5);
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, 0x6A0000u);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    setReg(ctx, 2, 0x69A5B8u);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    setReg64(ctx, 16, objReg);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    g.st32(obj + 0x3Cu, 0x69A5B8u);
    const uint32_t array = g.ld32(obj + 0x18u);
    setReg(ctx, 4, array);
    setReg64(ctx, 17, flagsReg);
    if (array != 0)
        call(rdram, ctx, runtime, 0x202350u, {}); // OperatorDeleteArray(array)
    setReg64(ctx, 4, objReg);
    setReg64(ctx, 5, flagsReg);
    call(rdram, ctx, runtime, 0x201658u, {}); // Dtor_6A3A00(obj, flags)
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_0019ec28

// ===== 0x19EC80 NewKeyObject_19EC80 (was 0019ec80_NewKeyObject_19EC80.cpp) =====
// 0x19EC80 NewKeyObject_19EC80(?, header, ?, stream, size): a 0x40-byte key object (func_2023C0 (0x2023C0)(0x40, 2),
// InitKeyObj_5C0168 (0x2015C8)) with vtable +0x3C = 0x69A5B8 and a size-byte data block (func_202490
// (0x202490)(size, 2)) at +0x18 whose first 12 bytes are header->+0 / +4 / +0xC and the rest read from the stream
// (func_24D518 (0x24D518)(stream, block + 12, size - 12)); returns the object
#include "ps2x_decomp.h"
namespace fn_0019ec80 {
PS2X_DECOMP(0x19EC80, NewKeyObject_19EC80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t header = arg(ctx, 1);
    const uint64_t stream = reg64(ctx, 7), size = reg64(ctx, 8);
    call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
    const uint64_t keyWhole = reg64(ctx, 2);
    const uint32_t key = static_cast<uint32_t>(keyWhole);
    setReg64(ctx, 4, keyWhole);
    call(rdram, ctx, runtime, 0x2015C8u);
    g.st32(key + 0x3C, 0x69A5B8u);
    setReg64(ctx, 4, size);
    setReg(ctx, 5, 2);
    call(rdram, ctx, runtime, 0x202490u);
    const uint32_t block = reg(ctx, 2);
    const uint32_t third = g.ld32(header + 0xC);
    g.st32(block + 4, g.ld32(header + 4));
    g.st32(block + 8, third);
    g.st32(block, g.ld32(header));
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, block + 0xC);
    setReg(ctx, 6, static_cast<uint32_t>(size) - 0xC);
    setReg(ctx, 7, third);
    call(rdram, ctx, runtime, 0x24D518u);
    g.st32(key + 0x18, block);
    setReg64(ctx, 2, keyWhole);
    retVoid(ctx);
}
} // namespace fn_0019ec80

// ===== 0x19ED38 DestroyResource_19ED38 (was 0019ed38_DestroyResource_19ED38.cpp) =====
// 0x19ED38 DestroyResource_19ED38(obj, flags): destructor of a resource holder: sets the vtable +0x3C to 0x69A748, takes its size
// (+0x24) off its pool's total ([+0x38]+0xC) and off the global total [0x5C0160], lets go of the resource +0x18
// (FreeTwoBuffersAndSelf) and runs the base destructor Dtor_6A3A00(obj, flags).
#include "ps2x_decomp.h"
namespace fn_0019ed38 {
PS2X_DECOMP(0x19ED38, DestroyResource_19ED38, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint64_t objReg = reg64(ctx, 4), flagsReg = reg64(ctx, 5);
    const uint32_t obj = arg(ctx, 0);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    setReg64(ctx, 16, objReg);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg(ctx, 7, 0x5C0000u);
    g.st32(obj + 0x3Cu, 0x69A748u);
    setReg64(ctx, 17, flagsReg);
    const uint32_t pool = g.ld32(obj + 0x38u), size = g.ld32(obj + 0x24u);
    setReg(ctx, 6, pool);
    setReg(ctx, 4, size);
    setReg(ctx, 2, g.ld32(pool + 0xCu) - size);
    g.st32(pool + 0xCu, g.ld32(pool + 0xCu) - size);
    setReg(ctx, 3, g.ld32(0x5C0160u) - size);
    g.st32(0x5C0160u, g.ld32(0x5C0160u) - size);
    setReg(ctx, 4, g.ld32(obj + 0x18u));
    call(rdram, ctx, runtime, 0x286040u, {}); // FreeTwoBuffersAndSelf(resource)
    setReg64(ctx, 4, objReg);
    setReg64(ctx, 5, flagsReg);
    call(rdram, ctx, runtime, 0x201658u, {}); // Dtor_6A3A00(obj, flags)
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_0019ed38

// ===== 0x19EDA8 NewKeyObject_19EDA8 (was 0019eda8_NewKeyObject_19EDA8.cpp) =====
// 0x19EDA8 NewKeyObject_19EDA8(unused, unused, unused, x): allocates 0x40 bytes (func_2023C0 (0x2023C0)(0x40, 2)),
// InitKeyObj_5C0168_2015C8 (0x2015C8)(it), its vtable (+0x3C) = 0x69A748, and +0x18 = func_2858A8 (0x2858A8)(x);
// returns it
#include "ps2x_decomp.h"
namespace fn_0019eda8 {
PS2X_DECOMP(0x19EDA8, NewKeyObject_19EDA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 7);
    const uint32_t obj = call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
    call(rdram, ctx, runtime, 0x2015C8u, {obj});
    setReg(ctx, 3, 0x69A748u);
    setReg64(ctx, 4, x);
    g.st32(obj + 0x3C, 0x69A748u);
    g.st32(obj + 0x18, call(rdram, ctx, runtime, 0x2858A8u));
    ret(ctx, obj);
}
} // namespace fn_0019eda8

// ===== 0x19EE10 DestroyResource_19EE10 (was 0019ee10_DestroyResource_19EE10.cpp) =====
// 0x19EE10 DestroyResource_19EE10(obj, flags): destructor of a resource holder: sets the vtable +0x3C to 0x69A6F8, takes its size
// (+0x24) off its pool's total ([+0x38]+0xC) and off the global total [0x5C0160], lets go of the resource +0x18
// (DestroyUnlessOwned2D8380) and runs the base destructor Dtor_6A3A00(obj, flags).
#include "ps2x_decomp.h"
namespace fn_0019ee10 {
PS2X_DECOMP(0x19EE10, DestroyResource_19EE10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint64_t objReg = reg64(ctx, 4), flagsReg = reg64(ctx, 5);
    const uint32_t obj = arg(ctx, 0);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    setReg64(ctx, 16, objReg);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg(ctx, 7, 0x5C0000u);
    g.st32(obj + 0x3Cu, 0x69A6F8u);
    setReg64(ctx, 17, flagsReg);
    const uint32_t pool = g.ld32(obj + 0x38u), size = g.ld32(obj + 0x24u);
    setReg(ctx, 6, pool);
    setReg(ctx, 4, size);
    setReg(ctx, 2, g.ld32(pool + 0xCu) - size);
    g.st32(pool + 0xCu, g.ld32(pool + 0xCu) - size);
    setReg(ctx, 3, g.ld32(0x5C0160u) - size);
    g.st32(0x5C0160u, g.ld32(0x5C0160u) - size);
    setReg(ctx, 4, g.ld32(obj + 0x18u));
    call(rdram, ctx, runtime, 0x2D8338u, {}); // DestroyUnlessOwned2D8380(resource)
    setReg64(ctx, 4, objReg);
    setReg64(ctx, 5, flagsReg);
    call(rdram, ctx, runtime, 0x201658u, {}); // Dtor_6A3A00(obj, flags)
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_0019ee10

// ===== 0x19EE80 NewKeyObject_19EE80 (was 0019ee80_NewKeyObject_19EE80.cpp) =====
// 0x19EE80 NewKeyObject_19EE80(unused, unused, unused, x): allocates 0x40 bytes (func_2023C0 (0x2023C0)(0x40, 2)),
// InitKeyObj_5C0168_2015C8 (0x2015C8)(it), its vtable (+0x3C) = 0x69A6F8, and +0x18 = func_2D84A0 (0x2D84A0)(x);
// returns it
#include "ps2x_decomp.h"
namespace fn_0019ee80 {
PS2X_DECOMP(0x19EE80, NewKeyObject_19EE80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 7);
    const uint32_t obj = call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
    call(rdram, ctx, runtime, 0x2015C8u, {obj});
    setReg(ctx, 3, 0x69A6F8u);
    setReg64(ctx, 4, x);
    g.st32(obj + 0x3C, 0x69A6F8u);
    g.st32(obj + 0x18, call(rdram, ctx, runtime, 0x2D84A0u));
    ret(ctx, obj);
}
} // namespace fn_0019ee80

// ===== 0x19EEE0 DestroyResourceList_19EEE0 (was 0019eee0_DestroyResourceList_19EEE0.cpp) =====
// 0x19EEE0 DestroyResourceList_19EEE0(obj, flags): destructor of a resource holder whose resource is a list of
// items: sets the vtable +0x3C to 0x69A6A8, takes its size (+0x24) off its pool's total ([+0x38]+0xC) and off the
// global total [0x5C0160], FreeIfNotFound_1656B8([0x338668], obj), lets go of every item of the list +0x18
// (count +0, items +4; Release_5C0168(item, 0), a byte counter), deletes the item array and the list and runs
// the base destructor Dtor_6A3A00(obj, flags).
#include "ps2x_decomp.h"
namespace fn_0019eee0 {
PS2X_DECOMP(0x19EEE0, DestroyResourceList_19EEE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0x30}, {18, 0x20}, {19, 0x10}, {16, 0x40}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t objReg = reg64(ctx, 4), flagsReg = reg64(ctx, 5);
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 7, 0x5C0000u);
    setReg64(ctx, 18, objReg);
    setReg(ctx, 8, 0x340000u);
    setReg64(ctx, 19, flagsReg);
    setReg(ctx, 2, 0x69A6A8u);
    g.st32(obj + 0x3Cu, 0x69A6A8u);
    setReg64(ctx, 5, objReg);
    const uint32_t pool = g.ld32(obj + 0x38u), size = g.ld32(obj + 0x24u);
    setReg(ctx, 17, 0u);
    setReg(ctx, 6, size);
    setReg(ctx, 3, g.ld32(pool + 0xCu) - size);
    g.st32(pool + 0xCu, g.ld32(pool + 0xCu) - size);
    setReg(ctx, 4, g.ld32(0x338668u));
    setReg(ctx, 2, g.ld32(0x5C0160u) - size);
    g.st32(0x5C0160u, g.ld32(0x5C0160u) - size);
    const uint32_t items = g.ld32(obj + 0x18u);
    setReg(ctx, 16, items);
    call(rdram, ctx, runtime, 0x1656B8u, {}); // FreeIfNotFound_1656B8([0x338668], obj)
    setReg(ctx, 2, g.ld32(items));
    if (g.ld32(items) != 0)
    {
        uint32_t i = 0;
        do
        {
            setReg(ctx, 3, g.ld32(items + 4u));
            setReg(ctx, 5, 0u);
            setReg(ctx, 2, (i << 2) + g.ld32(items + 4u));
            setReg(ctx, 4, g.ld32((i << 2) + g.ld32(items + 4u)));
            call(rdram, ctx, runtime, 0x201820u, {}); // Release_5C0168(item, 0)
            setReg(ctx, 3, i + 1u);
            i = (i + 1u) & 0xFFu;
            setReg(ctx, 17, i);
            setReg(ctx, 2, i < g.ld32(items) ? 1u : 0u);
        } while (i < g.ld32(items));
    }
    setReg(ctx, 4, g.ld32(items + 4u));
    call(rdram, ctx, runtime, 0x2022E0u, {}); // OperatorDelete(item array)
    setReg(ctx, 4, items);
    call(rdram, ctx, runtime, 0x2022E0u, {}); // OperatorDelete(list)
    setReg64(ctx, 4, objReg);
    setReg64(ctx, 5, flagsReg);
    call(rdram, ctx, runtime, 0x201658u, {}); // Dtor_6A3A00(obj, flags)
    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_0019eee0

// ===== 0x19EFC0 NewWithOwner_19EFC0 (was 0019efc0_NewWithOwner_19EFC0.cpp) =====
// 0x19EFC0 NewWithOwner_19EFC0(owner, unused, unused, d): allocates 0x40 bytes (func_2023C0 (0x2023C0)(0x40, 2))
// and constructs it: func_19CD28 (0x19CD28)(it, d, owner->+0x8); returns what that returns
#include "ps2x_decomp.h"
namespace fn_0019efc0 {
PS2X_DECOMP(0x19EFC0, NewWithOwner_19EFC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0);
    const uint64_t d = reg64(ctx, 7);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
    setReg(ctx, 6, g.ld32(owner + 8));
    setReg64(ctx, 5, d);
    call(rdram, ctx, runtime, 0x19CD28u, {memory});
    retVoid(ctx);
}
} // namespace fn_0019efc0

// ===== 0x19F010 DestroyObject69A568_19F010 (was 0019f010_DestroyObject69A568_19F010.cpp) =====
// 0x19F010 DestroyObject69A568_19F010(obj): destructor: sets the vtable +0x3C back to 0x69A568 (the base class)
// and runs the base destructor Dtor_6A3A00 (0x201658) on obj.
#include "ps2x_decomp.h"
namespace fn_0019f010 {
PS2X_DECOMP(0x19F010, DestroyObject69A568_19F010, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x10);
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, 0x6A0000u);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg64(ctx, 3, reg64(ctx, 4));
    setReg(ctx, 2, 0x69A568u);
    g.st32(obj + 0x3Cu, 0x69A568u);
    call(rdram, ctx, runtime, 0x201658u, {}); // Dtor_6A3A00(obj)
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_0019f010

// ===== 0x19F038 NewKeyObject_19F038 (was 0019f038_NewKeyObject_19F038.cpp) =====
// 0x19F038 NewKeyObject_19F038(unused, unused, x): allocates 0x40 bytes (func_2023C0 (0x2023C0)(0x40, 2)),
// InitKeyObj_5C0168_2015C8 (0x2015C8)(it), vtable +0x3C = 0x69A568, then func_19D138 (0x19D138)(x); returns it
#include "ps2x_decomp.h"
namespace fn_0019f038 {
PS2X_DECOMP(0x19F038, NewKeyObject_19F038, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 6);
    const uint32_t obj = call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
    call(rdram, ctx, runtime, 0x2015C8u, {obj});
    g.st32(obj + 0x3C, 0x69A568u);
    setReg64(ctx, 4, x);
    call(rdram, ctx, runtime, 0x19D138u);
    ret(ctx, obj);
}
} // namespace fn_0019f038

// ===== 0x19F090 CallStrcmpEx_19F090 (was 0019f090_CallStrcmpEx_19F090.cpp) =====
// 0x19F090 CallStrcmpEx_19F090(): res = strcmp (0x31287C)(a0 as it came, 0x69A448), then returns res == 0 ? 1 : 0
#include "ps2x_decomp.h"
namespace fn_0019f090 {
PS2X_DECOMP(0x19F090, CallStrcmpEx_19F090, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 5, 0x69A448u);
    const uint32_t res = call(rdram, ctx, runtime, 0x31287Cu);
    ret(ctx, res == 0 ? 1u : 0u);
}
} // namespace fn_0019f090

// ===== 0x19F0B8 Global339084_19F0B8 (was 0019f0b8_Global339084_19F0B8.cpp) =====
// 0x19F0B8 Global339084_19F0B8(): the word at 0x339084.
#include "ps2x_decomp.h"
namespace fn_0019f0b8 {
PS2X_DECOMP(0x19F0B8, Global339084_19F0B8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x339084u));
}
} // namespace fn_0019f0b8

// ===== 0x19F0D0 ReportAndReset_19F0D0 (was 0019f0d0_ReportAndReset_19F0D0.cpp) =====
// 0x19F0D0 ReportAndReset_19F0D0(): when the word at 0x339080 is set, VarArgsStub107A18_107A18 (0x107A18)(the
// text at 0x69A4E8), then func_19D138 (0x19D138)(0); returns what that returns
#include "ps2x_decomp.h"
namespace fn_0019f0d0 {
PS2X_DECOMP(0x19F0D0, ReportAndReset_19F0D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t on = g.ld32(0x339080u);
    setReg(ctx, 2, 0x340000u);
    setReg(ctx, 3, on);
    if (on != 0)
    {
        call(rdram, ctx, runtime, 0x107A18u, {0x69A4E8u});
        call(rdram, ctx, runtime, 0x19D138u, {0});
    }
    retVoid(ctx);
}
} // namespace fn_0019f0d0

// ===== 0x19F108 Delete_19F108 (was 0019f108_Delete_19F108.cpp) =====
// 0x19F108 Delete_19F108(obj, flags): a destructor: sets the vtable at +0x10 to 0x69AC60; when flags bit 0
// is set, frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_0019f108 {
PS2X_DECOMP(0x19F108, Delete_19F108, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t flags = reg64(ctx, 5);
    g.st32(arg(ctx, 0) + 0x10, 0x69AC60u);
    setReg(ctx, 2, 0x69AC60u);
    setReg(ctx, 5, static_cast<uint32_t>(flags & 1));
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_0019f108

// ===== 0x19F138 CheckTextureFormat (was 0019f138_CheckTextureFormat.cpp) =====
// 0x19F138 CheckTextureFormat(tex): from the format byte at +0x23 of the header tex->+0 (shifted up 8): the
// pixel kind (bits 0xF00: 0x100 .. 0xA00) picks its name (0x69AE38 ..) and bits per pixel, the bits 0x6000 pick a
// palette name (0x69AE80 / 88 / 90), 0x9000 a flag; when the bits per pixel are over 16 it reports (VarArgsStub107A18
// (0x107A18)(the text at 0x69AE98, width tex->hdr+0xC, height +0x10, the format, the names, the flag, the size in KB)
// with tex + 0x10 on the stack); returns tex
#include "ps2x_decomp.h"
namespace fn_0019f138 {
PS2X_DECOMP(0x19F138, CheckTextureFormat, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t texWhole = reg64(ctx, 4);
    const uint32_t tex = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const uint32_t hdr = g.ld32(tex);
    const uint32_t format = static_cast<uint32_t>(g.ld8(hdr + 0x23)) << 8;
    const uint32_t width = g.ld32(hdr + 0xC), height = g.ld32(hdr + 0x10);
    const uint32_t kind = format & 0xF00, palette = format & 0x6000;
    const uint32_t flag = (format & 0x9000) != 0 ? 1u : 0u;
    uint32_t bits = 99999, name = 0x69AE30u, name2 = 0x69AE30u;
    switch (kind)
    {
    case 0x100: bits = 0x10; name = 0x69AE38u; break;
    case 0x200: bits = 0x10; name = 0x69AE40u; break;
    case 0x300: bits = 0x10; name = 0x69AE48u; break;
    case 0x400: bits = 0x08; name = 0x69AE50u; break;
    case 0x500: bits = 0x20; name = 0x69AE58u; break;
    case 0x600: bits = 0x18; name = 0x69AE60u; break;
    case 0x700: bits = 0x10; name = 0x69AE68u; break;
    case 0x800: bits = 0x18; name = 0x69AE70u; break;
    case 0xA00: bits = 0x10; name = 0x69AE78u; break;
    default: break;
    }
    if (palette != 0)
    {
        name2 = name;
        if (palette == 0x2000)
        {
            bits = 8;
            name = 0x69AE80u;
        }
        else if (palette == 0x4000)
        {
            bits = 4;
            name = 0x69AE88u;
        }
        else
            name = 0x69AE90u;
    }
    const int32_t total = static_cast<int32_t>(width * height * bits);
    const int32_t bytes = (total < 0 ? total + 7 : total) >> 3;
    const int32_t kb = (bytes < 0 ? bytes + 0x3FF : bytes) >> 10;
    if (!(static_cast<int32_t>(bits) < 0x11))
    {
        g.st32(frame.at(0), tex + 0x10);
        setReg64(ctx, 7, format);
        setReg(ctx, 8, name);
        setReg(ctx, 9, name2);
        setReg64(ctx, 10, flag);
        setReg(ctx, 11, static_cast<uint32_t>(kb));
        call(rdram, ctx, runtime, 0x107A18u, {0x69AE98u, width, height});
    }
    setReg64(ctx, 2, texWhole);
    retVoid(ctx);
}
} // namespace fn_0019f138

// ===== 0x19F330 StartWithCallback_19F330 (was 0019f330_StartWithCallback_19F330.cpp) =====
// 0x19F330 StartWithCallback_19F330(list, value): when list is set, the word at 0x339088 = value and
// func_22AC58 (0x22AC58)(list, 0x19F138, 0); returns what that returns
#include "ps2x_decomp.h"
namespace fn_0019f330 {
PS2X_DECOMP(0x19F330, StartWithCallback_19F330, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t value = reg64(ctx, 5);
    setReg64(ctx, 3, value);
    if (reg64(ctx, 4) != 0)
    {
        setReg(ctx, 2, 0x340000u);
        g.st32(0x339088u, static_cast<uint32_t>(value));
        setReg(ctx, 5, 0x19F138u);
        setReg64(ctx, 6, 0);
        call(rdram, ctx, runtime, 0x22AC58u);
    }
    retVoid(ctx);
}
} // namespace fn_0019f330

// ===== 0x19F368 SetupTrack_19F368 (was 0019f368_SetupTrack_19F368.cpp) =====
// 0x19F368 SetupTrack_19F368(track, data): binds an animation track to its data (track+0x804 = data; ResetTrack
// 0x19FEB8 first) and builds its lookups. data = {name count, entry count, names (0x98 bytes each, the name at +4),
// entries (0x3C bytes each: bucket +0x20, key count +0x34, keys +0x38 of 0x24 bytes)}. Clears track+0 (0x800 bytes)
// and +0x800, makes the bucket table +0x844 (one word per name, func_202490 (0x202490)(size, 2) and memset) and
// appends each entry to its bucket's chain (8-byte nodes {entry, next} from func_2023C0 (0x2023C0)(8, 2)); makes the
// name-hash table +0x808 (IdHash 0x197100 (name, -1)); stores IdHash(key, 0x14) at key+0x14 for every key; replaces
// the table +0x84C (OperatorDeleteArray 0x202350, then a new cleared one) and allocates +0x848 (func_202220
// (0x202220)(size)), whose answer it returns.
#include "ps2x_decomp.h"
namespace fn_0019f368 {
PS2X_DECOMP(0x19F368, SetupTrack_19F368, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t track = arg(ctx, 0);
    const uint32_t data = arg(ctx, 1);
    const Frame frame(ctx, 0x90);
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };
    const auto info = [&]() { return g.ld32(track + 0x804); };
    const auto nameCount = [&]() { return int32_t(g.ld32(info())); };
    const auto entryCount = [&]() { return int32_t(g.ld32(info() + 4)); };
    const auto newTable = [&]() { return call(rdram, ctx, runtime, 0x202490u, {uint32_t(nameCount()) << 2, 2}); };

    g.st32(track + 0x804, data);
    call(rdram, ctx, runtime, 0x19FEB8u); // ResetTrack(track, data): a0 / a1 still hold them
    g.st32(track + 0x800, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {track, 0, 0x800});

    // the bucket chains
    const uint32_t buckets = newTable();
    g.st32(track + 0x844, buckets);
    call(rdram, ctx, runtime, 0x3124F4u, {buckets, 0, uint32_t(nameCount()) << 2});
    for (int32_t i = 0; i < entryCount();)
    {
        const uint32_t entry = mult(uint32_t(i), 0x3C) + g.ld32(info() + 0xC);
        const uint32_t head = g.ld32(track + 0x844) + (g.ld32(entry + 0x20) << 2);
        uint32_t node = g.ld32(head);
        if (node == 0)
        {
            node = call(rdram, ctx, runtime, 0x2023C0u, {8, 2});
            ++i;
            g.st32(head, node);
        }
        else
        {
            ++i;
            while (g.ld32(node + 4) != 0)
                node = g.ld32(node + 4);
            const uint32_t added = call(rdram, ctx, runtime, 0x2023C0u, {8, 2});
            g.st32(node + 4, added);
            node = added;
        }
        g.st32(node, entry);
        g.st32(node + 4, 0);
    }

    // the name hashes
    g.st32(track + 0x808, newTable());
    for (int32_t i = 0; i < nameCount(); ++i)
    {
        const uint32_t name = g.ld32(info() + 8) + uint32_t(i) * 0x98 + 4;
        const uint32_t hash = call(rdram, ctx, runtime, 0x197100u, {name, 0xFFFFFFFFu});
        g.st32(g.ld32(track + 0x808) + uint32_t(i) * 4, hash);
    }

    // the key hashes
    if (entryCount() > 0)
    {
        mult(0, 0x3C);
        for (int32_t j = 0; j < entryCount();)
        {
            const uint32_t at = uint32_t(j) * 0x3C;
            setReg(ctx, 6, uint32_t(j));
            if (int32_t(g.ld32(g.ld32(info() + 0xC) + at + 0x34)) > 0)
            {
                mult(uint32_t(j), 0x3C);
                for (int32_t k = 0; k < int32_t(g.ld32(g.ld32(info() + 0xC) + at + 0x34));)
                {
                    const uint32_t key = g.ld32(g.ld32(info() + 0xC) + at + 0x38) + uint32_t(k) * 0x24;
                    ++k;
                    g.st32(key + 0x14, call(rdram, ctx, runtime, 0x197100u, {key, 0x14}));
                }
            }
            ++j;
            mult(uint32_t(j), 0x3C); // in the loop's delay slot: runs on the way out too
        }
    }

    const uint32_t old = g.ld32(track + 0x84C);
    if (old != 0)
        call(rdram, ctx, runtime, 0x202350u, {old});
    const uint32_t table = newTable();
    g.st32(track + 0x84C, table);
    call(rdram, ctx, runtime, 0x3124F4u, {table, 0, uint32_t(nameCount()) << 2});
    const uint32_t answer = call(rdram, ctx, runtime, 0x202220u, {uint32_t(nameCount()) << 2});
    g.st32(track + 0x848, answer);
    ret(ctx, answer);
}
} // namespace fn_0019f368

// ===== 0x19F630 PickTransitionByConditions (was 0019f630_PickTransitionByConditions.cpp) =====
// 0x19F630 PickTransitionByConditions(obj): walks the transition list obj->+0x844[obj->+0x80C] (cells of
// {node, next}); a node passes when each of its obj->+0x34 conditions (0x24 bytes at +0x38: a 0x14-byte name, its
// key at +0x14, two numbers at +0x18 / +0x1C, more at +0x20) holds: the condition's variable is looked up among the
// 64 of obj (0x20 bytes: kind +0, value +4, name +8, key +0x1C; key and name, strncasecmp 0x317358) and tested by
// kind (1, 2: 0x1A0BE0 with the numbers made whole; 3: 0x1A0CB0 with them as floats); the first node that passes is
// taken (SelectEntry98 (0x1A0208)(obj, node->+0x24), obj->+0x818 = node->+0x30, obj->+0x834 = node->+0x2C) and 1
// returned, else 0
#include "ps2x_decomp.h"
namespace fn_0019f630 {
PS2X_DECOMP(0x19F630, PickTransitionByConditions, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t objWhole = reg64(ctx, 4);
    const Frame frame(ctx, 0xB0);
    const uint32_t result = frame.at(0), cell = frame.at(4), next = frame.at(8);
    g.st32(result, 0);
    g.st32(cell, g.ld32(g.ld32(obj + 0x80C) * 4 + g.ld32(obj + 0x844)));
    uint32_t node = g.ld32(cell) != 0 ? g.ld32(g.ld32(cell)) : 0;
    while (node != 0)
    {
        uint64_t pass = 1;
        if (static_cast<int32_t>(g.ld32(node + 0x34)) > 0)
        {
            for (int32_t i = 0;;)
            {
                const uint32_t cond = g.ld32(node + 0x38) + static_cast<uint32_t>(i) * 0x24;
                pass = 0;
                g.st32(next, static_cast<uint32_t>(++i));
                const uint32_t key = g.ld32(cond + 0x14);
                uint32_t var = 0;
                for (uint32_t k = 0; k < 64; ++k)
                {
                    const uint32_t entry = obj + k * 0x20;
                    if (g.ld32(entry + 0x1C) != key)
                        continue;
                    call(rdram, ctx, runtime, 0x317358u, {entry + 8, cond, 0x14});
                    if (reg64(ctx, 2) == 0)
                    {
                        var = entry;
                        break;
                    }
                }
                if (var != 0)
                {
                    const int32_t kind = static_cast<int32_t>(g.ld32(var));
                    if (kind > 0 && kind < 3)
                    {
                        setReg64(ctx, 4, objWhole);
                        setReg(ctx, 5, static_cast<uint32_t>(cvtWS(g.ldf(cond + 0x18))));
                        setReg(ctx, 6, static_cast<uint32_t>(cvtWS(g.ldf(cond + 0x1C))));
                        setReg(ctx, 7, g.ld32(var + 4));
                        setReg(ctx, 8, cond + 0x20);
                        call(rdram, ctx, runtime, 0x1A0BE0u);
                        pass = reg64(ctx, 2);
                    }
                    else if (kind == 3)
                    {
                        ctx->f[14] = g.ldf(var + 4);
                        ctx->f[12] = g.ldf(cond + 0x18);
                        ctx->f[13] = g.ldf(cond + 0x1C);
                        setReg64(ctx, 4, objWhole);
                        setReg(ctx, 5, cond + 0x20);
                        call(rdram, ctx, runtime, 0x1A0CB0u);
                        pass = reg64(ctx, 2);
                    }
                }
                i = static_cast<int32_t>(g.ld32(next));
                if (!(i < static_cast<int32_t>(g.ld32(node + 0x34))) || pass != 1)
                    break;
            }
        }
        if (pass != 0)
        {
            g.st32(result, 1);
            g.st32(cell, 0);
            setReg64(ctx, 4, objWhole);
            setReg(ctx, 5, g.ld32(node + 0x24));
            call(rdram, ctx, runtime, 0x1A0208u);
            ctx->f[0] = g.ldf(node + 0x30);
            g.stf(obj + 0x818, ctx->f[0]);
            g.st32(obj + 0x834, g.ld32(node + 0x2C));
        }
        else
            g.st32(cell, g.ld32(g.ld32(cell) + 4));
        if (g.ld32(cell) == 0)
            break;
        node = g.ld32(g.ld32(cell));
    }
    ret(ctx, g.ld32(result));
}
} // namespace fn_0019f630

// ===== 0x19F830 FireAnimEvents_19F830 (was 0019f830_FireAnimEvents_19F830.cpp) =====
// 0x19F830 FireAnimEvents(anim, owner): fires the events of the current clip (anim+0x804's table at +8, 0x98 bytes
// each, picked by anim+0x80C; events at +0x90, count +0x78, 0x14 bytes {a, b, c, time, kind}) whose time falls in
// the window from start +0x820 to end +0x81C: time <= end && (start <= time || end <= start), as the game tests. An event with a == 0 sends {owner, c} to the handler at
// [0x6CBDD0] (kind 0) or [0x6CBDC8]; else {owner, a, b, c} to [0x6CBDC0] (kind 0) or [0x6CBDB8], through
// NotifyAndRelease (0x1FF460) with {handler, &message} on the stack, unless the handler is [0x701A70] or has no
// first word. Leaves lo / hi from the last index mult and f0 as the game does.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0019f830 {
PS2X_DECOMP(0x19F830, FireAnimEvents, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t anim = arg(ctx, 0), owner = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    const uint32_t message = frame.at(0), shortCall = frame.at(0x10), longCall = frame.at(0x20);
    const int saves[8][2] = {{16, 0xA0}, {17, 0x90}, {18, 0x80}, {21, 0x50}, {19, 0x70}, {20, 0x60}, {22, 0x40}, {31, 0x30}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    const auto mult = [&](uint32_t a, uint32_t b) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    constexpr uint32_t kNone = 0x701A70u;

    setReg(ctx, 6, 0x98u);
    const uint32_t clipOff = mult(g.ld32(anim + 0x80Cu), 0x98u);
    const uint32_t table = g.ld32(g.ld32(anim + 0x804u) + 8u);
    const uint32_t clip = table + clipOff;
    if (static_cast<int32_t>(g.ld32(clip + 0x78u)) <= 0)
        return finish(table);

    // the message to a handler, unless it is the empty one
    const auto send = [&](uint32_t handlerAt, uint32_t callAt) {
        const uint32_t handler = g.ld32(handlerAt);
        if (handler == g.ld32(kNone) || g.ld32(handler) == 0)
            return;
        g.st32(callAt, handler);
        g.st32(callAt + 4u, message);
        setReg(ctx, 4, callAt);
        call(rdram, ctx, runtime, 0x1FF460u, {}); // NotifyAndRelease
    };
    // PS2RECOMP-QUIRK: c.le.s / c.eq.s with host float rules
    for (uint32_t i = 0; static_cast<int32_t>(i) < static_cast<int32_t>(g.ld32(clip + 0x78u)); ++i)
    {
        const uint32_t ev = g.ld32(clip + 0x90u) + mult(i, 0x14u);
        const float end = g.ldf(anim + 0x81Cu), time = g.ldf(ev + 0xCu);
        if (!le_s(time, end))
            continue;
        const float start = g.ldf(anim + 0x820u);
        ctx->f[0] = start;
        if (!le_s(start, time) && !le_s(end, start))
            continue;
        const float a = g.ldf(ev);
        if (eq_s(a, 0.0f))
        {
            g.st32(message, owner);
            g.stf(message + 4u, g.ldf(ev + 8u));
            ctx->f[0] = g.ldf(ev + 0x10u);
            send(eq_s(ctx->f[0], 0.0f) ? 0x6CBDD0u : 0x6CBDC8u, shortCall);
        }
        else
        {
            ctx->f[0] = g.ldf(ev + 4u);
            const float c = g.ldf(ev + 8u);
            g.stf(message + 4u, a);
            g.stf(message + 8u, ctx->f[0]);
            g.stf(message + 0xCu, c);
            g.st32(message, owner);
            ctx->f[0] = g.ldf(ev + 0x10u);
            send(eq_s(ctx->f[0], 0.0f) ? 0x6CBDC0u : 0x6CBDB8u, longCall);
        }
    }
    finish(0x14u); // the loop branch's delay slot
}
} // namespace fn_0019f830

// ===== 0x19F9F0 FireAnimSounds_19F9F0 (was 0019f9f0_FireAnimSounds_19F9F0.cpp) =====
// 0x19F9F0 FireAnimSounds(anim, target): the other half of FireAnimEvents (0x19F830). For each key of the current
// clip (anim+0x804's table at +8, 0x98 bytes each, picked by anim+0x80C; keys at +0x88, count +0x70, 0x40 bytes)
// whose time (+0) falls in the window from +0x820 to +0x81C (time <= end && (start < time || end < start)), builds
// a 0x4C-byte request on the stack: position +0x2C..+0x34, the key's +4..+0x1C (with -1 preset at +0x10 and zeros
// around), two flag bits of +0x20, +0x24 / +0x28, and flags from anim+0x83C bits 7 / 13 / 14 (1 / 4 / 8) and 0x16
// when +0x28 is 1 and anim+0x838 has 0x100. It goes to target's virtual at vtable(+0x34)+0x194, this adjusted by
// the short at +0x190. Leaves lo / hi from the clip mult and f0 as the game does.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0019f9f0 {
PS2X_DECOMP(0x19F9F0, FireAnimSounds, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t anim = arg(ctx, 0), target = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    const uint32_t req = frame.at(0);
    const int saves[6][2] = {{16, 0xA0}, {17, 0x90}, {18, 0x80}, {19, 0x70}, {20, 0x60}, {31, 0x50}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };

    setReg(ctx, 6, 0x98u);
    const int64_t p = static_cast<int64_t>(static_cast<int32_t>(g.ld32(anim + 0x80Cu))) * 0x98;
    ctx->lo = sext(static_cast<uint32_t>(p));
    ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
    const uint32_t table = g.ld32(g.ld32(anim + 0x804u) + 8u);
    const uint32_t clip = table + static_cast<uint32_t>(p);
    if (static_cast<int32_t>(g.ld32(clip + 0x70u)) <= 0)
        return finish(table);

    // PS2RECOMP-QUIRK: c.le.s / c.lt.s with host float rules
    for (uint32_t i = 0; static_cast<int32_t>(i) < static_cast<int32_t>(g.ld32(clip + 0x70u)); ++i)
    {
        const uint32_t key = g.ld32(clip + 0x88u) + (i << 6);
        const float end = g.ldf(anim + 0x81Cu), time = g.ldf(key);
        if (!le_s(time, end))
            continue;
        const float start = g.ldf(anim + 0x820u);
        ctx->f[0] = start;
        if (!lt_s(start, time) && !lt_s(end, start))
            continue;
        for (uint32_t o : {0xCu, 0x14u, 0x18u, 0x1Cu, 0x20u, 0x28u, 0x24u, 0x2Cu, 0x30u, 0x40u, 0x44u, 0x48u})
            g.st32(req + o, 0u);
        g.stf(req + 0x10u, -1.0f);
        for (const auto &cp : {std::pair{0x0u, 0x2Cu}, {0x4u, 0x30u}, {0x8u, 0x34u}, {0xCu, 0x4u}, {0x14u, 0xCu},
                               {0x10u, 0x8u}, {0x18u, 0x10u}, {0x1Cu, 0x14u}, {0x20u, 0x18u}, {0x28u, 0x1Cu}})
            g.st32(req + cp.first, g.ld32(key + cp.second));
        ctx->f[0] = g.ldf(key + 0x18u);
        const uint32_t bits = g.ld32(key + 0x20u);
        g.st32(req + 0x2Cu, bits & 1u);
        g.st32(req + 0x30u, (bits >> 1) & 1u);
        g.st32(req + 0x44u, g.ld32(key + 0x28u));
        g.st32(req + 0x40u, g.ld32(key + 0x24u));
        if ((g.ld32(anim + 0x83Cu) >> 7) & 1u)
            g.st32(req + 0x48u, 1u);
        if ((g.ld32(anim + 0x83Cu) >> 13) & 1u)
            g.st32(req + 0x48u, g.ld32(req + 0x48u) | 4u);
        if ((g.ld32(anim + 0x83Cu) >> 14) & 1u)
            g.st32(req + 0x48u, g.ld32(req + 0x48u) | 8u);
        if (g.ld32(req + 0x44u) == 1u && (g.ld32(anim + 0x838u) & 0x100u) != 0)
            g.st32(req + 0x48u, g.ld32(req + 0x48u) | 0x16u);
        const uint32_t vtable = g.ld32(target + 0x34u);
        const uint32_t self = target + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + 0x190u))));
        setReg(ctx, 5, req);
        setReg(ctx, 4, self);
        call(rdram, ctx, runtime, g.ld32(vtable + 0x194u), {});
    }
    finish(0u); // the loop's last slt
}
} // namespace fn_0019f9f0

// ===== 0x19FBF8 UpdateParts_19FBF8 (was 0019fbf8_UpdateParts_19FBF8.cpp) =====
// 0x19FBF8 UpdateParts_19FBF8(obj, other): for each part i of the current set's entry (entry = the word obj+0x804's
// table +8 + 0x98 * obj+0x80C; count +0x68, parts of 0x28 bytes at +0x80) whose state byte obj+0x850+i is still 0:
// takes the limit obj+0x828 for parts with flag 2 (+0x24) else obj+0x81C and, unless the limit is below the part's
// value +0x14, sets the state byte to 2 / 1 and then either (flag 1 clear) CallOnMain3_10F1F0 (0x10F1F0)(other+0x310,
// FindEntry38ByName (0x10F398)(other+0x310), GetPart40 (0x13C330)(other)) or (flag 1 set) calls other's handler
// (vtable other+0x48: +0x10C at other+0x44 + the half +0x108) with the part and its point +0x18 / +0x1C / +0x20 in
// f12-f14. The entry and its count are reloaded after every part. v0 = the last entry address.
// PS2RECOMP-QUIRK: float compares follow host IEEE rules (NaN, Inf, denormals), as PS2Recomp's c.cond.s does; the
// real EE FPU has no NaN/Inf/denormals, so odd inputs can compare differently (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0019fbf8 {
PS2X_DECOMP(0x19FBF8, UpdateParts_19FBF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), other = arg(ctx, 1);
    const Frame frame(ctx, 0x90);
    // EE mult: the low 32 bits of the product (sign-extended) in lo and the result register, the high ones in hi
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };
    uint32_t index = g.ld32(obj + 0x80C);
    uint32_t sets = g.ld32(obj + 0x804);
    uint32_t table = g.ld32(sets + 8);
    uint32_t entry = mult(index, 0x98) + table;
    int32_t count = static_cast<int32_t>(g.ld32(entry + 0x68));
    if (count <= 0)
    {
        setReg(ctx, 3, table);
        return ret(ctx, entry);
    }
    uint32_t state = obj + 0x850;
    int32_t i = 0;
    do
    {
        if (g.ld8(state) == 0)
        {
            const uint32_t at = mult(index, 0x98) + g.ld32(sets + 8);
            const uint32_t part = g.ld32(at + 0x80) + static_cast<uint32_t>(i) * 0x28;
            const bool flag2 = (g.ld32(part + 0x24) & 2) != 0;
            ctx->f[1] = g.ldf(obj + (flag2 ? 0x828 : 0x81C));
            ctx->f[0] = g.ldf(part + 0x14);
            if (!lt_s(ctx->f[1], ctx->f[0]))
            {
                g.st8(state, flag2 ? 2 : 1);
                setReg(ctx, 5, part);
                setReg(ctx, 6, index);
                if ((g.ld32(part + 0x24) & 1) == 0)
                {
                    const uint32_t found = call(rdram, ctx, runtime, 0x10F398u, {other + 0x310});
                    const uint32_t piece = call(rdram, ctx, runtime, 0x13C330u, {other});
                    call(rdram, ctx, runtime, 0x10F1F0u, {other + 0x310, found, piece});
                }
                else
                {
                    const uint32_t vtable = g.ld32(other + 0x48);
                    ctx->f[12] = g.ldf(part + 0x18);
                    ctx->f[13] = g.ldf(part + 0x1C);
                    ctx->f[14] = g.ldf(part + 0x20);
                    const uint32_t fn = g.ld32(vtable + 0x10C);
                    setReg(ctx, 3, fn);
                    const int16_t adjust = static_cast<int16_t>(g.ld16(vtable + 0x108));
                    call(rdram, ctx, runtime, fn, {other + 0x44 + static_cast<uint32_t>(static_cast<int32_t>(adjust))});
                }
            }
        }
        index = g.ld32(obj + 0x80C);
        ++i;
        sets = g.ld32(obj + 0x804);
        table = g.ld32(sets + 8);
        entry = mult(index, 0x98) + table;
        count = static_cast<int32_t>(g.ld32(entry + 0x68));
        ++state;
    } while (i < count);
    setReg(ctx, 3, 0);
    ret(ctx, entry);
}
} // namespace fn_0019fbf8

// ===== 0x19FD90 Destruct_19FD90 (was 0019fd90_Destruct_19FD90.cpp) =====
// 0x19FD90 Destruct_19FD90(obj, flags): deletes the chains of the *(obj+0x804) buckets at obj+0x844 (each node's next
// at +4; OperatorDelete 0x2022E0), then the arrays +0x808, +0x844, +0x84C and +0x848 (OperatorDeleteArray 0x202350),
// clears +0x800/+0x804/+0x808/+0x844/+0x848/+0x84C and with flags bit 0 deletes obj itself.
#include "ps2x_decomp.h"
namespace fn_0019fd90 {
PS2X_DECOMP(0x19FD90, Destruct_19FD90, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(g.ld32(obj + 0x804))); ++i)
    {
        for (uint32_t node = g.ld32(g.ld32(obj + 0x844) + i * 4); node != 0;)
        {
            const uint32_t next = g.ld32(node + 4);
            call(rdram, ctx, runtime, 0x2022E0u, {node});
            node = next;
        }
    }
    if (const uint32_t a = g.ld32(obj + 0x808); a != 0)
        call(rdram, ctx, runtime, 0x202350u, {a});
    const uint32_t b = g.ld32(obj + 0x844);
    g.st32(obj + 0x808, 0);
    if (b != 0)
        call(rdram, ctx, runtime, 0x202350u, {b});
    const uint32_t c = g.ld32(obj + 0x84C);
    g.st32(obj + 0x844, 0);
    if (c != 0)
        call(rdram, ctx, runtime, 0x202350u, {c});
    const uint32_t d = g.ld32(obj + 0x848);
    g.st32(obj + 0x84C, 0);
    if (d != 0)
        call(rdram, ctx, runtime, 0x202350u, {d});
    g.st32(obj + 0x848, 0);
    g.st32(obj + 0x804, 0);
    g.st32(obj + 0x800, 0);
    g.st32(obj + 0x84C, 0);
    setReg(ctx, 2, flags & 1);
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_0019fd90

// ===== 0x19FEB8 ResetTrack (was 0019feb8_ResetTrack.cpp) =====
// 0x19FEB8 ResetTrack(obj): clears obj's +0x80C..+0x818 and +0x820..+0x82C, sets +0x830 = -1, +0x834 = 1 and copies
// +0x28 / +0x24 of the record at (obj->+0x804)->+8 to +0x838 / +0x83C. Returns that record.
#include "ps2x_decomp.h"
namespace fn_0019feb8 {
PS2X_DECOMP(0x19FEB8, ResetTrack, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t o = arg(ctx, 0);
    g.st32(o + 0x838, 0);
    g.st32(o + 0x830, 0xFFFFFFFFu);
    for (uint32_t off : {0x80Cu, 0x810u, 0x814u, 0x818u, 0x820u, 0x824u, 0x828u, 0x82Cu})
        g.st32(o + off, 0);
    const uint32_t src = g.ld32(o + 0x804);
    g.st32(o + 0x838, g.ld32(g.ld32(src + 8) + 0x28));
    const uint32_t rec = g.ld32(src + 8);
    const uint32_t v = g.ld32(rec + 0x24);
    g.st32(o + 0x834, 1);
    g.st32(o + 0x83C, v);
    ret(ctx, rec);
}
} // namespace fn_0019feb8

// ===== 0x19FF10 HasNextNext (was 0019ff10_HasNextNext.cpp) =====
// 0x19FF10 HasNextNext(obj, p): *out = 1 when obj->+4->+4 is not 0, else 0; returns it.
#include "ps2x_decomp.h"
namespace fn_0019ff10 {
PS2X_DECOMP(0x19FF10, HasNextNext, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1), p = arg(ctx, 2);
    const uint32_t t1 = g.ld32(obj + 4);
    const uint32_t t2 = g.ld32(t1 + 4) != 0 ? 1u : 0u;
    g.st32(p, t2);
    ret(ctx, t2);
}
} // namespace fn_0019ff10

// ===== 0x19FF28 GetOrAddNamedSlot1 (was 0019ff28_GetOrAddNamedSlot1.cpp) =====
// 0x19FF28 GetOrAddNamedSlot1(tab, ref, value): ref = {+0 name, +4 the slot once found}; the slot is
// ref->+4, else FindEntryByName20 (0x1A0190)(tab, name) (non-zero, all 64 bits), else the first free one of the 64
// slots of tab (0x20 bytes: +0 in use (set to 1), +8 the name (strncpy (0x312FA8), 0x14 bytes), +0x1C its IdHash
// (0x197100)),
// else 0; ref->+4 = the slot (when it looked) and slot->+4 = value (at address 4 when there was none, as the game
// does); returns the slot
#include "ps2x_decomp.h"
namespace fn_0019ff28 {
PS2X_DECOMP(0x19FF28, GetOrAddNamedSlot1, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tab = arg(ctx, 0), ref = arg(ctx, 1), value = arg(ctx, 2);
    uint32_t slot = g.ld32(ref + 4);
    if (slot != 0)
    {
        g.st32(slot + 4, value);
        ret(ctx, slot);
        return;
    }
    setReg(ctx, 5, g.ld32(ref));
    call(rdram, ctx, runtime, 0x1A0190u);
    if (reg64(ctx, 2) != 0)
    {
        slot = reg(ctx, 2);
        g.st32(ref + 4, slot);
        g.st32(slot + 4, value);
        retVoid(ctx);
        return;
    }
    const uint32_t name = g.ld32(ref);
    slot = 0;
    for (uint32_t i = 0, s = tab; i < 0x40; ++i, s += 0x20)
    {
        if (g.ld32(s) != 0)
            continue;
        call(rdram, ctx, runtime, 0x312FA8u, {s + 8, name, 0x14});
        g.st32(s, 1);
        g.st32(s + 0x1C, call(rdram, ctx, runtime, 0x197100u, {s + 8, 0x14}));
        slot = s;
        break;
    }
    g.st32(ref + 4, slot);
    g.st32(slot + 4, value);
    ret(ctx, slot);
}
} // namespace fn_0019ff28

// ===== 0x19FFF0 GetOrAddNamedSlot2 (was 0019fff0_GetOrAddNamedSlot2.cpp) =====
// 0x19FFF0 GetOrAddNamedSlot2(tab, ref, value): ref = {+0 name, +4 the slot once found}; the slot is
// ref->+4, else FindEntryByName20 (0x1A0190)(tab, name) (non-zero, all 64 bits), else the first free one of the 64
// slots of tab (0x20 bytes: +0 in use (set to 2), +8 the name (strncpy (0x312FA8), 0x14 bytes), +0x1C its IdHash
// (0x197100)),
// else 0; ref->+4 = the slot (when it looked) and slot->+4 = value (at address 4 when there was none, as the game
// does); returns the slot
#include "ps2x_decomp.h"
namespace fn_0019fff0 {
PS2X_DECOMP(0x19FFF0, GetOrAddNamedSlot2, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tab = arg(ctx, 0), ref = arg(ctx, 1), value = arg(ctx, 2);
    uint32_t slot = g.ld32(ref + 4);
    if (slot != 0)
    {
        g.st32(slot + 4, value);
        ret(ctx, slot);
        return;
    }
    setReg(ctx, 5, g.ld32(ref));
    call(rdram, ctx, runtime, 0x1A0190u);
    if (reg64(ctx, 2) != 0)
    {
        slot = reg(ctx, 2);
        g.st32(ref + 4, slot);
        g.st32(slot + 4, value);
        retVoid(ctx);
        return;
    }
    const uint32_t name = g.ld32(ref);
    slot = 0;
    for (uint32_t i = 0, s = tab; i < 0x40; ++i, s += 0x20)
    {
        if (g.ld32(s) != 0)
            continue;
        call(rdram, ctx, runtime, 0x312FA8u, {s + 8, name, 0x14});
        g.st32(s, 2);
        g.st32(s + 0x1C, call(rdram, ctx, runtime, 0x197100u, {s + 8, 0x14}));
        slot = s;
        break;
    }
    g.st32(ref + 4, slot);
    g.st32(slot + 4, value);
    ret(ctx, slot);
}
} // namespace fn_0019fff0

// ===== 0x1A00B8 SetEntryValueByName (was 001a00b8_SetEntryValueByName.cpp) =====
// 0x1A00B8 SetEntryValueByName(table, ref, value f12): ref = {name, entry}; when entry is not cached, it is found
// with FindEntryByName20 (0x1A0190), or the first free (+0 == 0) of the 64 entries of 0x20 bytes gets the name
// (strncpy 20 bytes at +8), kind 3 and IdHash(name, 20) at +0x1C; then entry+4 = value (as bits, also returned).
// With no free entry the cache is 0 and the value goes to address 4, as the game does.
#include "ps2x_decomp.h"
namespace fn_001a00b8 {
PS2X_DECOMP(0x1A00B8, SetEntryValueByName, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kEntrySize = 0x20, kEntries = 0x40, kName = 0x8, kHash = 0x1C, kValue = 0x4;
    const uint64_t table = reg64(ctx, 4);
    const uint32_t t = static_cast<uint32_t>(table), ref = arg(ctx, 1);
    const float value = ctx->f[12];
    uint32_t bits;
    std::memcpy(&bits, &value, 4);
    uint32_t entry = g.ld32(ref + 4u);
    if (entry == 0)
    {
        setReg64(ctx, 4, table);
        setReg(ctx, 5, g.ld32(ref));
        call(rdram, ctx, runtime, 0x1A0190u);
        entry = reg(ctx, 2);
        if (entry == 0)
        {
            const uint32_t name = g.ld32(ref);
            for (uint32_t k = 0; k < kEntries; ++k)
            {
                const uint32_t slot = t + k * kEntrySize;
                if (g.ld32(slot) != 0)
                    continue;
                setReg(ctx, 3, k + 1u);
                setReg(ctx, 4, slot + kName);
                setReg(ctx, 5, name);
                setReg(ctx, 6, 0x14);
                call(rdram, ctx, runtime, 0x312FA8u);
                g.st32(slot, 3);
                setReg(ctx, 4, slot + kName);
                setReg(ctx, 5, 0x14);
                call(rdram, ctx, runtime, 0x197100u);
                g.st32(slot + kHash, reg(ctx, 2));
                entry = slot;
                break;
            }
        }
        g.st32(ref + 4u, entry);
    }
    setReg(ctx, 3, bits);
    setReg(ctx, 4, entry);
    g.st32(entry + kValue, bits);
    ret(ctx, bits);
}
} // namespace fn_001a00b8

// ===== 0x1A0190 FindEntryByName20 (was 001a0190_FindEntryByName20.cpp) =====
// 0x1A0190 FindEntryByName20(table, name): the first of 64 entries of 0x20 bytes whose name at +8 matches
// (0x317358(entry + 8, name, 0x14) == 0); 0 if none.
#include "ps2x_decomp.h"
namespace fn_001a0190 {
PS2X_DECOMP(0x1A0190, FindEntryByName20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    uint64_t e = reg64(ctx, 4);
    const uint64_t name = reg64(ctx, 5);
    uint32_t s = arg(ctx, 0) + 8u;
    for (uint32_t k = 0; k < 0x40; ++k)
    {
        setReg64(ctx, 5, name);
        setReg(ctx, 6, 0x14);
        call(rdram, ctx, runtime, 0x317358u, {s});
        setReg64(ctx, 5, name);
        if (reg64(ctx, 2) == 0)
        {
            setReg64(ctx, 2, e);
            return retVoid(ctx);
        }
        s += 0x20u;
        e = sext(static_cast<uint32_t>(e) + 0x20u);
    }
    ret(ctx, 0);
}
} // namespace fn_001a0190

// ===== 0x1A0208 SelectEntry98 (was 001a0208_SelectEntry98.cpp) =====
// 0x1A0208 SelectEntry98(obj, i): obj+0x80C = i, obj+0x810 = 0, memset(obj + 0x850, 0, 0x20); then from the
// 0x98-byte entry i (see 0x1A0808): obj+0x838 = its +0x28, obj+0x83C = its +0x24, obj+0x894 = 1. Returns the table
// pointer (read again for the second field).
#include "ps2x_decomp.h"
namespace fn_001a0208 {
PS2X_DECOMP(0x1A0208, SelectEntry98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x80Cu, arg(ctx, 1));
    g.st32(obj + 0x810u, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x850u, 0u, 0x20u});
    const uint32_t off = g.ld32(obj + 0x80Cu) * 0x98u;
    const uint32_t t = g.ld32(obj + 0x804u);
    g.st32(obj + 0x838u, g.ld32(off + g.ld32(t + 8u) + 0x28u));
    const uint32_t tab = g.ld32(t + 8u);
    const uint32_t w = g.ld32(off + tab + 0x24u);
    g.st32(obj + 0x894u, 1);
    g.st32(obj + 0x83Cu, w);
    ret(ctx, tab);
}
} // namespace fn_001a0208

// ===== 0x1A0278 MarkInRange_1A0278 (was 001a0278_MarkInRange_1A0278.cpp) =====
// 0x1A0278 MarkInRange_1A0278(obj, near f12, far f13): for each item (0x28 bytes at +0x80) of the current group
// (obj+0x80C, 0x98-byte groups at (obj+0x804)+8, count at +0x68): flag i at obj+0x850 becomes 2 when the item's bit 1
// (+0x24) is set and its distance (+0x14) <= far, or 1 when it is clear and the distance <= near.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a0278 {
PS2X_DECOMP(0x1A0278, MarkInRange_1A0278, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float nearD = ctx->f[12], farD = ctx->f[13];
    auto group = [&]() { return g.ld32(obj + 0x80Cu) * 0x98u + g.ld32(g.ld32(obj + 0x804u) + 8u); };
    setReg(ctx, 2, group());
    if (static_cast<int32_t>(g.ld32(group() + 0x68u)) <= 0)
    {
        retVoid(ctx);
        return;
    }
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(group() + 0x68u)); ++i)
    {
        const uint32_t item = g.ld32(group() + 0x80u) + static_cast<uint32_t>(i) * 0x28u;
        ctx->f[0] = g.ldf(item + 0x14u);
        if (g.ld32(item + 0x24u) & 2u)
        {
            if (FPU_C_OLE_S(ctx->f[0], farD))
                g.st8(obj + 0x850u + static_cast<uint32_t>(i), 2);
        }
        else if (FPU_C_OLE_S(ctx->f[0], nearD))
            g.st8(obj + 0x850u + static_cast<uint32_t>(i), 1);
        setReg(ctx, 2, 0);
    }
    retVoid(ctx);
}
} // namespace fn_001a0278

// ===== 0x1A0340 Clear20At870 (was 001a0340_Clear20At870.cpp) =====
// 0x1A0340 Clear20At870(obj): memset(obj + 0x870, 0, 0x20).
#include "ps2x_decomp.h"
namespace fn_001a0340 {
PS2X_DECOMP(0x1A0340, Clear20At870, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x3124F4u, {arg(ctx, 0) + 0x870u, 0u, 0x20u});
    retVoid(ctx);
}
} // namespace fn_001a0340

// ===== 0x1A0368 FireKeys_1A0368 (was 001a0368_FireKeys_1A0368.cpp) =====
// 0x1A0368 FireKeys_1A0368(anim, track, actor, time in f12): for each key of track (rows of 0x98 at +8 of
// +0x804: count +0x68, keys of 0x28 bytes at +0x80) not yet fired (bytes from +0x870) whose time (+0x14) is not
// after time: marks it fired; kind (+0x24) 0 = 0x10F1F0(actor+0x310, 0x10F398(actor+0x310), 0x13C330(actor)),
// 1 = the actor's method +0x108/+0x10C of its vtable +0x48 (at actor+0x44) with the key's +0x18/+0x1C/+0x20.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a0368 {
PS2X_DECOMP(0x1A0368, FireKeys_1A0368, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xB0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t anim = arg(ctx, 0), actor = arg(ctx, 2);
    const uint32_t row = static_cast<uint32_t>(static_cast<int32_t>(arg(ctx, 1)) * 0x98);
    const float time = ctx->f[12];
    auto track = [&]() { return g.ld32(g.ld32(anim + 0x804u) + 8u) + row; };
    if (static_cast<int32_t>(g.ld32(track() + 0x68u)) > 0)
    {
        for (int32_t i = 0;; ++i)
        {
            const uint32_t fired = anim + 0x870u + static_cast<uint32_t>(i);
            if (g.ld8(fired) == 0)
            {
                const uint32_t key = g.ld32(track() + 0x80u) + static_cast<uint32_t>(i) * 0x28u;
                setReg(ctx, 5, key);
                ctx->f[0] = g.ldf(key + 0x14u);
                if (!FPU_C_OLT_S(time, ctx->f[0]))
                {
                    g.st8(fired, 1);
                    const uint32_t kind = g.ld32(key + 0x24u);
                    if (kind == 0)
                    {
                        const uint32_t a = call(rdram, ctx, runtime, 0x10F398u, {actor + 0x310u});
                        const uint32_t b = call(rdram, ctx, runtime, 0x13C330u, {actor});
                        call(rdram, ctx, runtime, 0x10F1F0u, {actor + 0x310u, a, b});
                    }
                    else if (kind == 1)
                    {
                        const uint32_t vt = g.ld32(actor + 0x48u);
                        ctx->f[12] = g.ldf(key + 0x18u);
                        ctx->f[13] = g.ldf(key + 0x1Cu);
                        ctx->f[14] = g.ldf(key + 0x20u);
                        const uint32_t self = actor + 0x44u + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x108u)));
                        call(rdram, ctx, runtime, g.ld32(vt + 0x10Cu), {self});
                    }
                }
            }
            if (i + 1 >= static_cast<int32_t>(g.ld32(track() + 0x68u)))
                break;
        }
    }
    ret(ctx, track());
}
} // namespace fn_001a0368

// ===== 0x1A04C8 FindSubName98 (was 001a04c8_FindSubName98.cpp) =====
// 0x1A04C8 FindSubName98(obj, prefix, nth, i): in 0x98-byte entry i (-1 = the current one, obj+0x80C; table =
// obj+0x804 {count, ?, entries}) the sub-entries (count +0x6C, 0xDC bytes each at +0x84) whose name, up to its first
// '.' (strchr) or whole (strlen), matches *prefix (strncmp; no prefix or an empty pointer matches all): returns the
// nth one's name, or 0.
#include "ps2x_decomp.h"
namespace fn_001a04c8 {
PS2X_DECOMP(0x1A04C8, FindSubName98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kTable = 0x804, kCurrent = 0x80C, kEntrySize = 0x98, kSubCount = 0x6C, kSubs = 0x84, kSubSize = 0xDC;
    const uint32_t obj = arg(ctx, 0);
    const uint64_t prefix = reg64(ctx, 5), nth = reg64(ctx, 6);
    uint64_t i64 = reg64(ctx, 7);
    if (i64 == ~0ull)
    {
        i64 = sext(g.ld32(obj + kCurrent));
    }
    const uint32_t off = static_cast<uint32_t>(i64) * kEntrySize;
    setReg(ctx, 7, off);
    uint32_t table = g.ld32(obj + kTable);
    if (static_cast<int32_t>(g.ld32(g.ld32(table + 8u) + off + kSubCount)) <= 0)
        return ret(ctx, 0);
    uint64_t matches = 0;
    for (int32_t k = 0;;)
    {
        const uint32_t sub = g.ld32(g.ld32(table + 8u) + off + kSubs) + static_cast<uint32_t>(k) * kSubSize;
        setReg(ctx, 4, sub);
        setReg(ctx, 5, 0x2E);
        call(rdram, ctx, runtime, 0x3126DCu);
        uint32_t len;
        if (reg64(ctx, 2) != 0)
            len = reg(ctx, 2) - sub;
        else
        {
            setReg(ctx, 2, 0u - sub);
            setReg(ctx, 4, sub);
            call(rdram, ctx, runtime, 0x312AE0u);
            len = reg(ctx, 2);
        }
        setReg(ctx, 2, len);
        bool match = true;
        if (prefix != 0)
        {
            const uint32_t p = g.ld32(static_cast<uint32_t>(prefix));
            setReg(ctx, 5, p);
            setReg(ctx, 6, len);
            if (p != 0)
            {
                setReg(ctx, 4, sub);
                call(rdram, ctx, runtime, 0x312DE0u);
                match = reg64(ctx, 2) == 0;
            }
        }
        if (match)
        {
            if (matches == nth)
                return ret(ctx, sub);
            ++matches;
        }
        table = g.ld32(obj + kTable);
        ++k;
        if (!(k < static_cast<int32_t>(g.ld32(g.ld32(table + 8u) + off + kSubCount))))
            return ret(ctx, 0);
    }
}
} // namespace fn_001a04c8

// ===== 0x1A05E8 Entry98_1A05E8 (was 001a05e8_Entry98_1A05E8.cpp) =====
// 0x1A05E8 Entry98_1A05E8(obj, i): 0x98-byte entry i of obj's table (word at (word at obj+0x804) + 8); i = -1 means
// the current one (index at obj+0x80C). The -1 test is on the whole 64-bit register, as the game's beql.
#include "ps2x_decomp.h"
namespace fn_001a05e8 {
PS2X_DECOMP(0x1A05E8, Entry98_1A05E8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t i = arg(ctx, 1);
    if (reg64(ctx, 5) == ~0ull)
        i = g.ld32(obj + 0x80Cu);
    ret(ctx, g.ld32(g.ld32(obj + 0x804u) + 8u) + i * 0x98u);
}
} // namespace fn_001a05e8

// ===== 0x1A0610 GetEntry84C (was 001a0610_GetEntry84C.cpp) =====
// 0x1A0610 GetEntry84C(obj, i): word i of the array at obj+0x84C; i = -1 means the current one (obj+0x80C).
#include "ps2x_decomp.h"
namespace fn_001a0610 {
PS2X_DECOMP(0x1A0610, GetEntry84C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t i = reg64(ctx, 5) == sext(0xFFFFFFFFu) ? g.ld32(obj + 0x80C) : arg(ctx, 1);
    ret(ctx, g.ld32(g.ld32(obj + 0x84C) + (i << 2)));
}
} // namespace fn_001a0610

// ===== 0x1A0630 SetEntry84C (was 001a0630_SetEntry84C.cpp) =====
// 0x1A0630 SetEntry84C(obj, value, i): word i of the array at obj+0x84C = value; i = -1 means the current one
// (obj+0x80C). Returns the address.
#include "ps2x_decomp.h"
namespace fn_001a0630 {
PS2X_DECOMP(0x1A0630, SetEntry84C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t i = reg64(ctx, 6) == sext(0xFFFFFFFFu) ? g.ld32(obj + 0x80C) : arg(ctx, 2);
    const uint32_t at = g.ld32(obj + 0x84C) + (i << 2);
    g.st32(at, arg(ctx, 1));
    ret(ctx, at);
}
} // namespace fn_001a0630

// ===== 0x1A0650 Tick_1A0650 (was 001a0650_Tick_1A0650.cpp) =====
// 0x1A0650 Tick_1A0650(obj, dt f12): obj+0x810 += dt and obj+0x814 = dt; when obj+0x81C < obj+0x820 the 32 flags at
// obj+0x850 that are 1 become 0, and when obj+0x828 < obj+0x82C those that are 2 do.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a0650 {
PS2X_DECOMP(0x1A0650, Tick_1A0650, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const float t = FPU_ADD_S(g.ldf(obj + 0x810u), dt);
    g.stf(obj + 0x814u, dt);
    const bool clear1 = FPU_C_OLT_S(g.ldf(obj + 0x81Cu), g.ldf(obj + 0x820u));
    g.stf(obj + 0x810u, t);
    auto clearFlags = [&](int8_t which)
    {
        for (uint32_t i = 0; i < 32; ++i)
            if (static_cast<int8_t>(g.ld8(obj + 0x850u + i)) == which)
                g.st8(obj + 0x850u + i, 0);
        setReg(ctx, 2, 0);
    };
    if (clear1)
        clearFlags(1);
    const float a = g.ldf(obj + 0x828u), b = g.ldf(obj + 0x82Cu);
    ctx->f[1] = a;
    ctx->f[0] = b;
    ctx->f[2] = g.ldf(obj + 0x81Cu);
    if (FPU_C_OLT_S(a, b))
        clearFlags(2);
    retVoid(ctx);
}
} // namespace fn_001a0650

// ===== 0x1A06E8 SelectEntryByName98 (was 001a06e8_SelectEntryByName98.cpp) =====
// 0x1A06E8 SelectEntryByName98(obj, name): h = IdHash(name, -1); the first 0x98-byte entry i (table = obj+0x804:
// {count, ?, entries}) whose hash (obj+0x808 array) is h and whose name (+4) StrEqualNoCase matches is made current:
// obj+0x80C = i, +0x810 = 0, memset(obj+0x850, 0, 0x20), +0x838 = entry+0x28, +0x834 = 1, +0x83C = entry+0x24,
// +0x894 = 1, +0x818 = 0; returns 1, or 0 if none.
#include "ps2x_decomp.h"
namespace fn_001a06e8 {
PS2X_DECOMP(0x1A06E8, SelectEntryByName98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kTable = 0x804, kHashes = 0x808, kCurrent = 0x80C, kEntrySize = 0x98;
    const uint32_t obj = arg(ctx, 0);
    const uint64_t name = reg64(ctx, 5);
    setReg64(ctx, 4, name);
    setReg(ctx, 5, 0xFFFFFFFFu);
    call(rdram, ctx, runtime, 0x197100u);
    const uint64_t h = reg64(ctx, 2);
    if (static_cast<int32_t>(g.ld32(g.ld32(obj + kTable))) <= 0)
        return ret(ctx, 0);
    for (int32_t i = 0;;)
    {
        if (sext(g.ld32(g.ld32(obj + kHashes) + (static_cast<uint32_t>(i) << 2))) == h)
        {
            setReg64(ctx, 4, name);
            setReg(ctx, 5, g.ld32(g.ld32(obj + kTable) + 8u) + static_cast<uint32_t>(i) * kEntrySize + 4u);
            call(rdram, ctx, runtime, 0x1971A0u);
            if (reg64(ctx, 2) != 0)
            {
                g.st32(obj + kCurrent, static_cast<uint32_t>(i));
                g.st32(obj + 0x810u, 0);
                setReg(ctx, 4, obj + 0x850u);
                setReg(ctx, 5, 0);
                setReg(ctx, 6, 0x20);
                call(rdram, ctx, runtime, 0x3124F4u);
                const uint32_t off = g.ld32(obj + kCurrent) * kEntrySize;
                const uint32_t table = g.ld32(obj + kTable);
                g.st32(obj + 0x838u, g.ld32(off + g.ld32(table + 8u) + 0x28u));
                const uint32_t v = g.ld32(off + g.ld32(table + 8u) + 0x24u);
                g.st32(obj + 0x834u, 1);
                g.st32(obj + 0x83Cu, v);
                g.st32(obj + 0x894u, 1);
                g.st32(obj + 0x818u, 0);
                return ret(ctx, 1);
            }
        }
        ++i;
        if (!(i < static_cast<int32_t>(g.ld32(g.ld32(obj + kTable)))))
            return ret(ctx, 0);
    }
}
} // namespace fn_001a06e8

// ===== 0x1A0808 CurEntry98Plus30 (was 001a0808_CurEntry98Plus30.cpp) =====
// 0x1A0808 CurEntry98Plus30(obj): the current 0x98-byte entry (index at obj+0x80C, table = word at (word at
// obj+0x804) + 8) + 0x30.
#include "ps2x_decomp.h"
namespace fn_001a0808 {
PS2X_DECOMP(0x1A0808, CurEntry98Plus30, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t i = g.ld32(obj + 0x80Cu);
    ret(ctx, g.ld32(g.ld32(obj + 0x804u) + 8u) + i * 0x98u + 0x30u);
}
} // namespace fn_001a0808

// ===== 0x1A0828 CurEntry98Sub32 (was 001a0828_CurEntry98Sub32.cpp) =====
// 0x1A0828 CurEntry98Sub32(obj, k): the 32-byte item k of the current 0x98-byte entry (see 0x1A0808): the word at
// +0x94 + k * 32, or 0 when the entry's +0x7C is 0.
#include "ps2x_decomp.h"
namespace fn_001a0828 {
PS2X_DECOMP(0x1A0828, CurEntry98Sub32, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t i = g.ld32(obj + 0x80Cu);
    const uint32_t e = i * 0x98u + g.ld32(g.ld32(obj + 0x804u) + 8u);
    if (g.ld32(e + 0x7Cu) == 0)
        return ret(ctx, 0);
    ret(ctx, g.ld32(e + 0x94u) + (arg(ctx, 1) << 5));
}
} // namespace fn_001a0828

// ===== 0x1A0860 CurEntry98Plus4 (was 001a0860_CurEntry98Plus4.cpp) =====
// 0x1A0860 CurEntry98Plus4(obj): the current 0x98-byte entry (see 0x1A0808) + 4.
#include "ps2x_decomp.h"
namespace fn_001a0860 {
PS2X_DECOMP(0x1A0860, CurEntry98Plus4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t i = g.ld32(obj + 0x80Cu);
    ret(ctx, g.ld32(g.ld32(obj + 0x804u) + 8u) + i * 0x98u + 4u);
}
} // namespace fn_001a0860

// ===== 0x1A0880 CurEntry98Float54 (was 001a0880_CurEntry98Float54.cpp) =====
// 0x1A0880 CurEntry98Float54(obj): the float at +0x54 of the current 0x98-byte entry (see 0x1A0808); v0 is left
// holding the entry's address, as in the game.
#include "ps2x_decomp.h"
namespace fn_001a0880 {
PS2X_DECOMP(0x1A0880, CurEntry98Float54, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t i = g.ld32(obj + 0x80Cu);
    const uint32_t e = i * 0x98u + g.ld32(g.ld32(obj + 0x804u) + 8u);
    setReg(ctx, 2, e);
    fret(ctx, g.ldf(e + 0x54u));
}
} // namespace fn_001a0880

// ===== 0x1A08A0 CurEntry98Word50 (was 001a08a0_CurEntry98Word50.cpp) =====
// 0x1A08A0 CurEntry98Word50(obj): the word at +0x50 of the current 0x98-byte entry (see 0x1A0808).
#include "ps2x_decomp.h"
namespace fn_001a08a0 {
PS2X_DECOMP(0x1A08A0, CurEntry98Word50, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t i = g.ld32(obj + 0x80Cu);
    ret(ctx, g.ld32(i * 0x98u + g.ld32(g.ld32(obj + 0x804u) + 8u) + 0x50u));
}
} // namespace fn_001a08a0

// ===== 0x1A08C0 CurEntry98GetVec5C (was 001a08c0_CurEntry98GetVec5C.cpp) =====
// 0x1A08C0 CurEntry98GetVec5C(obj, out): as 0x1A09B8 for the current 0x98-byte entry (index at obj+0x80C; index and
// table read again for each of the 3 floats). Returns the entry's address.
#include "ps2x_decomp.h"
namespace fn_001a08c0 {
PS2X_DECOMP(0x1A08C0, CurEntry98GetVec5C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1);
    auto entry = [&]() { const uint32_t i = g.ld32(obj + 0x80Cu); return i * 0x98u + g.ld32(g.ld32(obj + 0x804u) + 8u); };
    g.stf(out + 8u, g.ldf(entry() + 0x5Cu));
    g.stf(out, g.ldf(entry() + 0x60u));
    const uint32_t e = entry();
    const float z = g.ldf(e + 0x64u);
    g.stf(out + 4u, z);
    ctx->f[0] = z;
    ret(ctx, e);
}
} // namespace fn_001a08c0

// ===== 0x1A0920 FindByName32_804 (was 001a0920_FindByName32_804.cpp) =====
// 0x1A0920 FindByName32_804(obj, name): table = obj+0x804 {count, ?, records of 0x98 bytes}: the index of the
// first record whose name (+4) gives 0x317358(record+4, name, 0x20) == 0; 0 if none.
#include "ps2x_decomp.h"
namespace fn_001a0920 {
PS2X_DECOMP(0x1A0920, FindByName32_804, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t o = arg(ctx, 0);
    const uint64_t name = reg64(ctx, 5);
    uint32_t t = g.ld32(o + 0x804u);
    if (static_cast<int32_t>(g.ld32(t)) <= 0)
        return ret(ctx, 0);
    uint32_t off = 0;
    for (int32_t i = 0;;)
    {
        setReg(ctx, 4, g.ld32(t + 8u) + off + 4u);
        setReg64(ctx, 5, name);
        setReg(ctx, 6, 0x20);
        call(rdram, ctx, runtime, 0x317358u);
        if (reg64(ctx, 2) == 0)
            return ret(ctx, static_cast<uint32_t>(i));
        t = g.ld32(o + 0x804u);
        ++i;
        if (!(i < static_cast<int32_t>(g.ld32(t))))
            return ret(ctx, 0);
        off += 0x98u;
    }
}
} // namespace fn_001a0920

// ===== 0x1A09B8 Entry98GetVec5C (was 001a09b8_Entry98GetVec5C.cpp) =====
// 0x1A09B8 Entry98GetVec5C(obj, i, out): from 0x98-byte entry i (see 0x1A05E8): out[2] = +0x5C, out[0] = +0x60,
// out[1] = +0x64 (floats; the table pointer is read again for each). v0 is left as the word at obj+0x804.
#include "ps2x_decomp.h"
namespace fn_001a09b8 {
PS2X_DECOMP(0x1A09B8, Entry98GetVec5C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 2);
    const uint32_t off = arg(ctx, 1) * 0x98u;
    g.stf(out + 8u, g.ldf(off + g.ld32(g.ld32(obj + 0x804u) + 8u) + 0x5Cu));
    g.stf(out, g.ldf(off + g.ld32(g.ld32(obj + 0x804u) + 8u) + 0x60u));
    const uint32_t t = g.ld32(obj + 0x804u);
    const float z = g.ldf(off + g.ld32(t + 8u) + 0x64u);
    g.stf(out + 4u, z);
    ctx->f[0] = z;
    ret(ctx, t);
}
} // namespace fn_001a09b8

// ===== 0x1A0A00 CurEntry98FindSpan (was 001a0a00_CurEntry98FindSpan.cpp) =====
// 0x1A0A00 CurEntry98FindSpan(obj, t f12): in the current 0x98-byte entry (see 0x1A0808) the spans {from, to, ?}
// (12 bytes each, count at +0x74, array at +0x8C) are searched for the first with from <= t + (float obj+0x814) and
// t < to; obj+0x830 = its index and its address is returned; 0 if none. (Index and table read again as the game does.)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a0a00 {
PS2X_DECOMP(0x1A0A00, CurEntry98FindSpan, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t i = g.ld32(obj + 0x80Cu);
    uint32_t tab = g.ld32(obj + 0x804u);
    const float off = g.ldf(obj + 0x814u);
    const uint32_t n = g.ld32(i * 0x98u + g.ld32(tab + 8u) + 0x74u);
    const float lim = FPU_ADD_S(ctx->f[12], off);
    ctx->f[0] = off;
    ctx->f[1] = lim;
    if (static_cast<int32_t>(n) <= 0)
        return ret(ctx, 0);
    uint32_t k = 0, o = 0;
    for (;;)
    {
        const uint32_t eoff = i * 0x98u;
        const uint32_t span = o + g.ld32(eoff + g.ld32(tab + 8u) + 0x8Cu);
        float f = g.ldf(span);
        ctx->f[0] = f;
        if (FPU_C_OLE_S(f, lim))
        {
            f = g.ldf(span + 4u);
            ctx->f[0] = f;
            if (FPU_C_OLT_S(ctx->f[12], f))
            {
                g.st32(obj + 0x830u, k);
                return ret(ctx, g.ld32(eoff + g.ld32(tab + 8u) + 0x8Cu) + o);
            }
        }
        i = g.ld32(obj + 0x80Cu);
        ++k;
        tab = g.ld32(obj + 0x804u);
        const uint32_t cnt = g.ld32(i * 0x98u + g.ld32(tab + 8u) + 0x74u);
        o += 0xCu;
        if (!(static_cast<int32_t>(k) < static_cast<int32_t>(cnt)))
            break;
    }
    ret(ctx, 0);
}
} // namespace fn_001a0a00

// ===== 0x1A0AB8 KeyValue_1A0AB8 (was 001a0ab8_KeyValue_1A0AB8.cpp) =====
// 0x1A0AB8 KeyValue_1A0AB8(obj, t f12): when bit 6 of +0x83C is set, the current group (obj+0x80C, 0x98-byte groups at
// (obj+0x804)+8) has keys {start, end, value} (12 bytes at +0x8C, count at +0x74): the first with start <= t +
// obj+0x814 and t < end becomes +0x830 and its value is returned in f0; otherwise 0.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a0ab8 {
PS2X_DECOMP(0x1A0AB8, KeyValue_1A0AB8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float t = ctx->f[12];
    const uint32_t on = (g.ld32(obj + 0x83Cu) >> 6) & 1u;
    setReg(ctx, 2, on);
    if (on == 0)
    {
        fret(ctx, 0.0f);
        return;
    }
    const uint32_t index = g.ld32(obj + 0x80Cu), groups = obj + 0x804u;
    auto group = [&]() { return index * 0x98u + g.ld32(g.ld32(groups) + 8u); };
    const float at = FPU_ADD_S(t, g.ldf(obj + 0x814u));
    ctx->f[1] = at;
    setReg(ctx, 2, 0);
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(group() + 0x74u)); ++i)
    {
        const uint32_t key = g.ld32(group() + 0x8Cu) + static_cast<uint32_t>(i) * 0xCu;
        ctx->f[0] = g.ldf(key);
        if (!FPU_C_OLE_S(g.ldf(key), at))
            continue;
        ctx->f[0] = g.ldf(key + 4u);
        if (FPU_C_OLT_S(t, g.ldf(key + 4u)))
        {
            g.st32(obj + 0x830u, static_cast<uint32_t>(i));
            const uint32_t found = g.ld32(group() + 0x8Cu) + static_cast<uint32_t>(i) * 0xCu;
            setReg(ctx, 2, found);
            if (found == 0)
                fret(ctx, 0.0f);
            else
                fret(ctx, g.ldf(found + 8u));
            return;
        }
    }
    setReg(ctx, 2, 0);
    fret(ctx, 0.0f);
}
} // namespace fn_001a0ab8

// ===== 0x1A0BA0 CurEntry98Kind (was 001a0ba0_CurEntry98Kind.cpp) =====
// 0x1A0BA0 CurEntry98Kind(obj): flags = word +0x24 of the current 0x98-byte entry (see 0x1A0808): 2 if bit 0x1000
// is set, else 1 if bit 1 is set, else 2.
#include "ps2x_decomp.h"
namespace fn_001a0ba0 {
PS2X_DECOMP(0x1A0BA0, CurEntry98Kind, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t i = g.ld32(obj + 0x80Cu);
    const uint32_t flags = g.ld32(i * 0x98u + g.ld32(g.ld32(obj + 0x804u) + 8u) + 0x24u);
    if (flags & 0x1000u)
        return ret(ctx, 2);
    ret(ctx, (flags & 1u) ? 1u : 2u);
}
} // namespace fn_001a0ba0

// ===== 0x1A0BE0 Compare_1A0BE0 (was 001a0be0_Compare_1A0BE0.cpp) =====
// 0x1A0BE0 Compare_1A0BE0(_, x, hi, y, op t0): compares y with x (64-bit, signed) by the two-character operator
// at t0: "<=" y <= x, ">" y > x, "<" y < x, ">=" y >= x, "==", "!=", and "<>" x <= y <= hi; any other gives 0.
#include "ps2x_decomp.h"
namespace fn_001a0be0 {
PS2X_DECOMP(0x1A0BE0, Compare_1A0BE0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int64_t x = static_cast<int64_t>(reg64(ctx, 5)), hi = static_cast<int64_t>(reg64(ctx, 6));
    const int64_t y = static_cast<int64_t>(reg64(ctx, 7));
    const uint32_t op = g.ld16(reg(ctx, 8));
    setReg(ctx, 3, op);
    uint32_t r = 0;
    switch (op)
    {
    case 0x3D3C: r = x < y ? 0u : 1u; break;  // "<="
    case 0x3E: r = x < y ? 1u : 0u; break;    // ">"
    case 0x3C: r = y < x ? 1u : 0u; break;    // "<"
    case 0x3D3E: r = y < x ? 0u : 1u; break;  // ">="
    case 0x3D3D: r = x == y ? 1u : 0u; break; // "=="
    case 0x3D21: r = x != y ? 1u : 0u; break; // "!="
    case 0x3E3C:                              // "<>": a range
        r = (y < x || hi < y) ? 0u : 1u;
        setReg(ctx, 5, r);
        break;
    default: break;
    }
    ret(ctx, r);
}
} // namespace fn_001a0be0

// ===== 0x1A0CB0 Compare_1A0CB0 (was 001a0cb0_Compare_1A0CB0.cpp) =====
// 0x1A0CB0 Compare_1A0CB0(_, op, f12 = ref, f13 = top, f14 = value): tests value against ref with the two-character
// operator at op: "<=", "<", ">", ">=", "==", "!=" or "<>" (ref <= value <= top). Returns 1 or 0 (0 for others).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a0cb0 {
PS2X_DECOMP(0x1A0CB0, Compare_1A0CB0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t op = g.ld16(arg(ctx, 1));
    const float ref = ctx->f[12], top = ctx->f[13], value = ctx->f[14];
    setReg(ctx, 3, op);
    bool r = false;
    switch (op)
    {
    case 0x3D3Cu: r = FPU_C_OLE_S(value, ref); break;           // "<="
    case 0x3Cu: r = FPU_C_OLT_S(value, ref); break;             // "<"
    case 0x3Eu: r = FPU_C_OLT_S(ref, value); break;             // ">"
    case 0x3D3Eu: r = FPU_C_OLE_S(ref, value); break;           // ">="
    case 0x3D3Du: r = FPU_C_EQ_S(value, ref); break;            // "=="
    case 0x3D21u: r = !FPU_C_EQ_S(value, ref); break;           // "!="
    case 0x3E3Cu: r = FPU_C_OLE_S(ref, value) && FPU_C_OLE_S(value, top); break; // "<>": between
    default: break;
    }
    ret(ctx, r ? 1u : 0u);
}
} // namespace fn_001a0cb0

// ===== 0x1A0DD8 LoadAreaData_1A0DD8 (was 001a0dd8_LoadAreaData_1A0DD8.cpp) =====
// 0x1A0DD8 LoadAreaData_1A0DD8(stream): reads a data file through 0x24D518(stream, to, size). After a 4-byte word it
// makes a 0x10-byte header (0x2023C0) and reads its first count (+0). For each of that many 0x98-byte records
// (allocated by 0x202490(n * 0x98, 2), at +0x8) it reads the first 0x80 bytes, then the six arrays the record counts
// (counts at +0x68 .. +0x7C, arrays at +0x80 .. +0x94, items of 0x28, 0xDC, 0x40, 0xC, 0x14 and 0x140 bytes) one item
// at a time. Then the second count (+4) of 0x3C-byte records (at +0xC), each read as 0x38 bytes followed by its
// array of 0x24-byte items (count +0x34, array +0x38). Returns the header.
// The function list runs this entry on into the next functions; only this first function is written here.
// count at rec + countAt, items of itemSize bytes into a new array at rec + arrayAt
#include "ps2x_decomp.h"
namespace fn_001a0dd8 {
PS2X_DECOMP(0x1A0DD8, LoadAreaData_1A0DD8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0);
    Frame f(ctx, 0xA0);
    {
        uint64_t q[16];
        std::memcpy(q, &ctx->r[16], 128);
        const uint32_t slots[8] = {0x90u, 0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s7
        for (uint32_t k = 0; k < 8; ++k)
        {
            g.st64(f.at(slots[k]), q[2 * k]);
            g.st64(f.at(slots[k] + 8u), q[2 * k + 1]);
        }
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    auto read = [&](uint32_t to, uint32_t size) { call(rdram, ctx, runtime, 0x24D518u, {stream, to, size}); };
    auto readArray = [&](uint32_t rec, uint32_t countAt, uint32_t arrayAt, uint32_t itemSize)
    {
        const int32_t n = static_cast<int32_t>(g.ld32(rec + countAt));
        if (n <= 0)
            return;
        g.st32(rec + arrayAt, call(rdram, ctx, runtime, 0x202490u, {static_cast<uint32_t>(n) * itemSize, 2}));
        for (int32_t j = 0; j < static_cast<int32_t>(g.ld32(rec + countAt)); ++j)
            read(g.ld32(rec + arrayAt) + static_cast<uint32_t>(j) * itemSize, itemSize);
    };
    g.st32(f.at(0x0u), 0);
    read(f.at(0x0u), 4);
    const uint32_t header = call(rdram, ctx, runtime, 0x2023C0u, {0x10u, 2});
    read(header + 0x0u, 4);
    if (const int32_t n = static_cast<int32_t>(g.ld32(header + 0x0u)); n > 0)
    {
        g.st32(header + 0x8u, call(rdram, ctx, runtime, 0x202490u, {static_cast<uint32_t>(n) * 0x98u, 2}));
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(header + 0x0u)); ++i)
        {
            const uint32_t rec = g.ld32(header + 0x8u) + static_cast<uint32_t>(i) * 0x98u;
            read(rec, 0x80u);
            readArray(rec, 0x68u, 0x80u, 0x28u);
            readArray(rec, 0x6Cu, 0x84u, 0xDCu);
            readArray(rec, 0x70u, 0x88u, 0x40u);
            readArray(rec, 0x74u, 0x8Cu, 0xCu);
            readArray(rec, 0x78u, 0x90u, 0x14u);
            readArray(rec, 0x7Cu, 0x94u, 0x140u);
        }
    }
    read(header + 0x4u, 4);
    if (const int32_t n = static_cast<int32_t>(g.ld32(header + 0x4u)); n > 0)
    {
        g.st32(header + 0xCu, call(rdram, ctx, runtime, 0x202490u, {static_cast<uint32_t>(n) * 0x3Cu, 2}));
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(header + 0x4u)); ++i)
        {
            const uint32_t rec = g.ld32(header + 0xCu) + static_cast<uint32_t>(i) * 0x3Cu;
            read(rec, 0x38u);
            readArray(rec, 0x34u, 0x38u, 0x24u);
        }
    }
    ret(ctx, header);
}
} // namespace fn_001a0dd8

// ===== 0x1A1198 FreeModelSet_1A1198 (was 001a1198_FreeModelSet_1A1198.cpp) =====
// 0x1A1198 FreeModelSet_1A1198(set): frees (0x202350) the set's buffers and then the set itself (0x2022E0). For each
// of the +0 parts (0x98 bytes each at *(set +8)) it frees, in six passes, the buffers +0x80 .. +0x94 whose counts
// +0x68 .. +0x7C are above 0, then the part array; for each of the +4 groups (0x3C bytes at *(set +0xC)) the buffer
// +0x38 when +0x34 is above 0, then the group array. Quirk kept: with no parts the part array is not freed, and with
// no groups the group array is not freed.
#include "ps2x_decomp.h"
namespace fn_001a1198 {
PS2X_DECOMP(0x1A1198, FreeModelSet_1A1198, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t set = arg(ctx, 0);
    Frame f(ctx, 0x40);
    {
        uint64_t q[6];
        std::memcpy(q, &ctx->r[16], 48);
        const uint32_t offs[3] = {0x30u, 0x20u, 0x10u}; // s0 .. s2
        for (uint32_t k = 0; k < 3; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0u), reg64(ctx, 31));
    }
    auto freeIf = [&](uint32_t p)
    {
        if (p != 0)
            call(rdram, ctx, runtime, 0x202350u, {p});
    };
    if (static_cast<int32_t>(g.ld32(set)) > 0)
    {
        for (uint32_t pass = 0; pass < 6; ++pass)
        {
            for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(set)); ++i)
            {
                const uint32_t part = g.ld32(set + 8u) + static_cast<uint32_t>(i) * 0x98u;
                if (static_cast<int32_t>(g.ld32(part + 0x68u + pass * 4u)) > 0)
                    freeIf(g.ld32(part + 0x80u + pass * 4u));
            }
        }
        freeIf(g.ld32(set + 8u));
    }
    if (static_cast<int32_t>(g.ld32(set + 4u)) > 0)
    {
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(set + 4u)); ++i)
        {
            const uint32_t group = g.ld32(set + 0xCu) + static_cast<uint32_t>(i) * 0x3Cu;
            if (static_cast<int32_t>(g.ld32(group + 0x34u)) > 0)
                freeIf(g.ld32(group + 0x38u));
        }
        freeIf(g.ld32(set + 0xCu));
    }
    call(rdram, ctx, runtime, 0x2022E0u, {set});
    retVoid(ctx);
}
} // namespace fn_001a1198

// ===== 0x1A1430 InitPlayer_1A1430 (was 001a1430_InitPlayer_1A1430.cpp) =====
// 0x1A1430 InitPlayer_1A1430(obj, owner): sets up the parts at +0x10 (0x1AAEA8) and +0x1220 (0x1ACCA8), +0 =
// owner, clears +0x1298/+0x12A4/+0x12B0 (12 bytes each), +0x12CC (0x54) and +0x1230 (0x60) with 0x3124F4 and a run
// of words from +0x1290 to +0x13A0 (+0x1390 = -1); +0x1280 = 1, +0x1274 = 0xFFFF, +0x1278 = 1.0472 (pi/3),
// +0x127C = 0.1745 (10 degrees), the part's handler +0x38 = 0x1AC890, then 0x1AAF70(obj+0x10, obj+0x1230).
// Returns obj.
#include "ps2x_decomp.h"
namespace fn_001a1430 {
PS2X_DECOMP(0x1A1430, InitPlayer_1A1430, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), owner = arg(ctx, 1);
    const uint32_t part = obj + 0x10u, state = obj + 0x1230u;
    call(rdram, ctx, runtime, 0x1AAEA8u, {part});
    call(rdram, ctx, runtime, 0x1ACCA8u, {obj + 0x1220u});
    g.st32(obj, owner);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x1298u, 0, 0xCu});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x12A4u, 0, 0xCu});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x12B0u, 0, 0xCu});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x12CCu, 0, 0x54u});
    static const uint16_t kCleared[] = {0x1320, 0x1324, 0x1328, 0x132C, 0x1294, 0x1290, 0x1340, 0x1344, 0x1348, 0x1350,
                                        0x1364, 0x1368, 0x1360, 0x1374, 0x1378, 0x1370, 0x1384, 0x1388, 0x1380, 0x12C8,
                                        0x134C, 0x13A0, 0x1394, 0x1334, 0x1338, 0x1330, 0x1398, 0x139C};
    for (uint16_t off : kCleared)
        g.st32(obj + off, 0);
    g.st32(obj + 0x1390u, 0xFFFFFFFFu);
    call(rdram, ctx, runtime, 0x3124F4u, {state, 0, 0x60u, obj + 0x1380u, 0xFFFFFFFFu});
    g.st32(obj + 0x1280u, 1);
    g.st16(obj + 0x1274u, 0xFFFFu);
    g.st32(obj + 0x1278u, 0x3F860A92u);
    g.st32(obj + 0x127Cu, 0x3E32B8C3u);
    g.st32(part + 0x28u, 0x1AC890u);
    ctx->f[0] = asFloat(0x3F860A92u);
    ctx->f[1] = asFloat(0x3E32B8C3u);
    call(rdram, ctx, runtime, 0x1AAF70u, {part, state});
    ret(ctx, obj);
}
} // namespace fn_001a1430

// ===== 0x1A15A8 IsInSenseRange_1A15A8 (was 001a15a8_IsInSenseRange_1A15A8.cpp) =====
// 0x1A15A8 IsInSenseRange_1A15A8(self, sense, from, facing, to, useScale): 1 when to is within the sense's range
// of from. The range is self +0x12B0 + 4 x sense when the way to it (normalized by Dot3) meets facing at a dot below
// +0x1298 + 4 x sense, else +0x12A4 + 4 x sense, times +0x12C8 when useScale; to closer than that (squared distances
// compared) or practically at from (squared distance below 2^-23) gives 1, else 0. f0 is left as the game leaves
// it.PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a15a8 {
PS2X_DECOMP(0x1A15A8, IsInSenseRange_1A15A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = arg(ctx, 0), sense = arg(ctx, 1), from = arg(ctx, 2), facing = arg(ctx, 3);
    const uint32_t to = arg(ctx, 4), useScale = arg(ctx, 5);
    const Frame frame(ctx, 0x90);
    const uint32_t way = frame.at(0), gap = frame.at(0x10);
    g.stf(gap + 8, FPU_SUB_S(g.ldf(to + 8), g.ldf(from + 8)));
    g.stf(gap + 4, FPU_SUB_S(g.ldf(to + 4), g.ldf(from + 4)));
    g.stf(gap, FPU_SUB_S(g.ldf(to), g.ldf(from)));
    for (uint32_t o = 0; o < 12; o += 4)
        g.st32(way + o, g.ld32(gap + o));
    const float x = g.ldf(way), y = g.ldf(way + 4), z = g.ldf(way + 8);
    const float zz = FPU_MUL_S(z, z);
    const float distSq = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), zz);
    if (setCC(ctx, FPU_C_LT_S(distSq, asFloat(0x34000000u)))) // 2^-23
    {
        ctx->f[0] = zz;
        ret(ctx, 1);
        return;
    }
    call(rdram, ctx, runtime, 0x1190B0u, {way, way});
    const float len = FPU_SQRT_S(ctx->f[0]);
    const float k = setCC(ctx, FPU_C_LT_S(0.0f, len)) ? FPU_DIV_S(1.0f, len) : len;
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(way + o, FPU_MUL_S(g.ldf(way + o), k));
    auto along = [&](uint32_t o) { return FPU_MUL_S(g.ldf(facing + o), g.ldf(way + o)); };
    const float dot = FPU_ADD_S(FPU_ADD_S(along(0), along(4)), along(8));
    const uint32_t at = self + 4 * sense;
    float range = setCC(ctx, FPU_C_LT_S(dot, g.ldf(at + 0x1298))) ? g.ldf(at + 0x12B0) : g.ldf(at + 0x12A4);
    if (useScale != 0)
        range = FPU_MUL_S(range, g.ldf(self + 0x12C8));
    const float rangeSq = FPU_MUL_S(range, range);
    ctx->f[0] = rangeSq;
    ret(ctx, setCC(ctx, FPU_C_LT_S(distSq, rangeSq)) ? 1 : 0);
}
} // namespace fn_001a15a8

// ===== 0x1A1768 SetMode_1A1768 (was 001a1768_SetMode_1A1768.cpp) =====
// 0x1A1768 SetMode_1A1768(obj, mode, pos): leaving mode 3 (+0x1340) for another one clears the held slot (the word
// +0x50 + 4*slot of *(*obj+0x2AA8), slot 3/2/0/2 for held item 1/0 or less/2/other at +0x1390); when the hold timer
// +0x134C has run out and the item is 0..2 it is dropped with 0x1A2370(obj) and f12/f13 = the item's floats
// +0x12D8/+0x12DC (0x1C-byte rows); then +0x1394 = 0, no item (-1) and *0x33909C = 0. Then +0x1340 = mode,
// 0x1A2698(obj) and, with pos, 0x1A25A8(obj, copy of pos).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a1768 {
PS2X_DECOMP(0x1A1768, SetMode_1A1768, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), mode = arg(ctx, 1), pos = arg(ctx, 2);
    const uint64_t mode64 = reg64(ctx, 5);
    Frame f(ctx, 0x50);
    {
        uint64_t q[6];
        std::memcpy(q, &ctx->r[16], 48);
        g.st64(f.at(0x40u), q[0]); // the prologue's saves, which 0x1A25A8 sees next to the copy
        g.st64(f.at(0x48u), q[1]);
        g.st64(f.at(0x30u), q[2]);
        g.st64(f.at(0x38u), q[3]);
        g.st64(f.at(0x20u), q[4]);
        g.st64(f.at(0x28u), q[5]);
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    if (g.ld32(obj + 0x1340u) == 3u && mode64 != 3)
    {
        const int32_t held = static_cast<int32_t>(g.ld32(obj + 0x1390u));
        const uint32_t table = g.ld32(g.ld32(obj) + 0x2AA8u);
        const uint32_t slot = held == 1 ? 3u : held < 2 ? 2u : held == 2 ? 0u : 2u;
        const uint32_t word = table + 0x50u + slot * 4u;
        setReg(ctx, 5, table);
        setReg(ctx, 4, static_cast<uint32_t>(held));
        g.st32(word, 0);
        if (!FPU_C_OLT_S(g.ldf(word), g.ldf(obj + 0x134Cu)))
        {
            const uint32_t item = g.ld32(obj + 0x1390u);
            if (item < 3u)
            {
                const uint32_t row = obj + item * 0x1Cu;
                ctx->f[13] = g.ldf(row + 0x12DCu);
                ctx->f[12] = g.ldf(row + 0x12D8u);
                call(rdram, ctx, runtime, 0x1A2370u, {obj});
            }
        }
        g.st32(obj + 0x1394u, 0);
        g.st32(obj + 0x1390u, 0xFFFFFFFFu);
        g.st32(0x33909Cu, 0);
    }
    g.st32(obj + 0x1340u, mode);
    call(rdram, ctx, runtime, 0x1A2698u, {obj});
    if (pos != 0)
    {
        const uint32_t copy = f.at(0);
        const uint32_t x = g.ld32(pos), y = g.ld32(pos + 4u), z = g.ld32(pos + 8u);
        g.st32(copy, x);
        g.st32(copy + 4u, y);
        g.st32(copy + 8u, z);
        call(rdram, ctx, runtime, 0x1A25A8u, {obj, copy});
    }
    retVoid(ctx);
}
} // namespace fn_001a1768

// ===== 0x1A1898 ChooseSpawnPoint_1A1898 (was 001a1898_ChooseSpawnPoint_1A1898.cpp) =====
// 0x1A1898 ChooseSpawnPoint_1A1898(obj, from, unused, to, t0 = flag): picks one of the object's three 0x1C-byte
// entries at +0x12CC (entry +0x0 = enabled, +0x18 = times used) and returns its number in +0x1390 (-1 when none).
// The direction to - from is normalised on the stack (never used again). An entry is a candidate when enabled,
// unless it is entry 2 while +0x1330 and the flag are set, and none is while the global at 0x6B4238 has +0x1C, +0x18
// and +0x44 all set; candidates used twice or more are "worn". With +0x1398 set it cycles +0x139C to the next
// candidate (stopping when it comes round again). Otherwise a single candidate is taken; with more, a random one
// (0x316030 % count) among the unworn ones, or among all when every one is worn. The chosen entry's use count goes up;
// in the random pick the others are reset to 0.
// The function list runs this entry on into the next functions; only this first function is written here.
// a3 / t0 .. t3 keep the loop's pointers and constants
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a1898 {
PS2X_DECOMP(0x1A1898, ChooseSpawnPoint_1A1898, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), from = arg(ctx, 1), to = arg(ctx, 3);
    const uint64_t flag = reg64(ctx, 8);
    Frame f(ctx, 0xC0);
    {
        uint64_t q[12];
        std::memcpy(q, &ctx->r[16], 96);
        const uint32_t slots[6] = {0xB0u, 0xA0u, 0x90u, 0x80u, 0x70u, 0x60u}; // s0 .. s5
        for (uint32_t k = 0; k < 6; ++k)
        {
            g.st64(f.at(slots[k]), q[2 * k]);
            g.st64(f.at(slots[k] + 8u), q[2 * k + 1]);
        }
        g.st64(f.at(0x50u), reg64(ctx, 31));
    }
    g.st32(obj + 0x1390u, 0xFFFFFFFFu);
    const uint32_t dir = f.at(0x0u), enabled = f.at(0x10u), worn = f.at(0x20u), copy = f.at(0x30u);
    {
        const float dz = FPU_SUB_S(g.ldf(to + 8u), g.ldf(from + 8u));
        const float dx = FPU_SUB_S(g.ldf(to + 0u), g.ldf(from + 0u));
        const float dy = FPU_SUB_S(g.ldf(to + 4u), g.ldf(from + 4u));
        g.stf(enabled + 8u, dz);
        g.stf(enabled + 0u, dx);
        g.stf(enabled + 4u, dy);
        for (uint32_t k = 0; k < 12; k += 4)
            g.st32(dir + k, g.ld32(enabled + k));
        const float length = FPU_SQRT_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dy, dy)), FPU_MUL_S(dz, dz)));
        if (setCC(ctx, FPU_C_LT_S(0.0f, length)))
        {
            const float inv = FPU_DIV_S(1.0f, length);
            g.stf(dir + 0u, FPU_MUL_S(dx, inv));
            g.stf(dir + 8u, FPU_MUL_S(dz, inv));
            g.stf(dir + 4u, FPU_MUL_S(dy, inv));
        }
    }
    call(rdram, ctx, runtime, 0x3124F4u, {enabled, 0, 0xCu});
    call(rdram, ctx, runtime, 0x3124F4u, {worn, 0, 0xCu});
    int32_t candidates = 0, wornCount = 0;
    for (uint32_t i = 0; i < 3; ++i)
    {
        const uint32_t entry = obj + 0x12CCu + i * 0x1Cu;
        for (uint32_t k = 0; k < 0x1Cu; k += 4)
            g.st32(copy + k, g.ld32(entry + k));
        if (g.ld32(copy + 0x0u) == 0)
            continue;
        if (i == 2 && g.ld32(obj + 0x1330u) != 0 && flag != 0)
            continue;
        if (g.ld32(0x6B4238u + 0x1Cu) != 0 && g.ld32(0x6B4238u + 0x18u) != 0 && g.ld32(0x6B4238u + 0x44u) != 0)
            continue;
        g.st32(enabled + i * 4u, 1);
        ++candidates;
        if (!(static_cast<int32_t>(g.ld32(copy + 0x18u)) < 2))
        {
            g.st32(worn + i * 4u, 1);
            ++wornCount;
        }
    }
    setReg(ctx, 7, enabled + 0xCu);
    setReg(ctx, 8, worn + 0xCu);
    setReg(ctx, 9, 1);
    setReg(ctx, 10, 0);
    setReg(ctx, 11, 0x6B0000u);
    auto bump = [&](uint32_t i)
    {
        const uint32_t used = obj + 0x12E4u + i * 0x1Cu;
        g.st32(used, g.ld32(used) + 1u);
    };
    if (g.ld32(obj + 0x1398u) != 0)
    {
        const uint32_t old = g.ld32(obj + 0x139Cu);
        uint32_t next;
        for (;;)
        {
            const uint32_t n = g.ld32(obj + 0x139Cu) + 1u;
            g.st32(obj + 0x139Cu, n);
            if (!(static_cast<int32_t>(n) < 3))
                g.st32(obj + 0x139Cu, 0);
            next = g.ld32(obj + 0x139Cu);
            if (next == old || g.ld32(enabled + next * 4u) != 0)
                break;
        }
        g.st32(obj + 0x1390u, next);
        bump(next);
        ret(ctx, g.ld32(obj + 0x1390u));
        return;
    }
    if (candidates == 1)
    {
        for (uint32_t i = 0; i < 3; ++i)
            if (g.ld32(enabled + i * 4u) != 0)
            {
                g.st32(obj + 0x1390u, i);
                bump(i);
            }
        ret(ctx, g.ld32(obj + 0x1390u));
        return;
    }
    if (candidates <= 0)
    {
        ret(ctx, g.ld32(obj + 0x1390u));
        return;
    }
    setReg(ctx, 4, worn); // a0 .. a2 as the branches leave them
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 3);
    if (!(wornCount < candidates))
        call(rdram, ctx, runtime, 0x3124F4u, {worn, 0, 0xCu}); // every candidate worn: choose among all
    int32_t left = static_cast<int32_t>(call(rdram, ctx, runtime, 0x316030u, {})) % candidates;
    bool picked = false;
    for (uint32_t i = 0; i < 3; ++i)
    {
        const uint32_t used = obj + 0x12E4u + i * 0x1Cu;
        if (g.ld32(enabled + i * 4u) != 0 && g.ld32(worn + i * 4u) == 0 && !picked && left-- <= 0)
        {
            g.st32(obj + 0x1390u, i);
            picked = true;
            bump(i);
            continue;
        }
        g.st32(used, 0);
    }
    ret(ctx, g.ld32(obj + 0x1390u));
}
} // namespace fn_001a1898

// ===== 0x1A1C18 UpdateFlicker_1A1C18 (was 001a1c18_UpdateFlicker_1A1C18.cpp) =====
// 0x1A1C18 UpdateFlicker_1A1C18(obj, other, f12 dt): while the effect is on (+0x1338) and the other side's flag
// (other + 0xCBC) is clear, picks a target between +0x1320 and +0x1324 from other's +0xC20 inside +0x1328..+0x132C,
// moves it by a random -1..1 (0x316030) and clamps it, adds a random share of (target - target), as the game does,
// keeps it at 0 or more and raises the timer +0x134C to it. +0x1338 = other's flag. Then the timers +0x134C,
// +0x1348 and +0x13A0 count down by dt and stop at 0.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
// each timer counts down through a stack pair {left, 0} and keeps the larger, as the game does
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a1c18 {
PS2X_DECOMP(0x1A1C18, UpdateFlicker_1A1C18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), other = arg(ctx, 1) + 0x40u;
    const float dt = ctx->f[12];
    const float scale = asFloat(0x30000000u); // 2^-31
    Frame f(ctx, 0x70);
    setReg(ctx, 5, other); // the game moves a1 to other's fields first
    const uint32_t flag = g.ld32(other + 0xC7Cu);
    if (g.ld32(obj + 0x1338u) != 0 && flag == 0)
    {
        const float lo = g.ldf(obj + 0x1328u), hi = g.ldf(obj + 0x132Cu), low = g.ldf(obj + 0x1320u);
        const float t = FPU_DIV_S(FPU_SUB_S(g.ldf(other + 0xBE0u), lo), FPU_SUB_S(hi, lo));
        float target = FPU_ADD_S(low, FPU_MUL_S(FPU_SUB_S(g.ldf(obj + 0x1324u), low), t));
        {
            const float r = FPU_MUL_S(static_cast<float>(static_cast<int32_t>(call(rdram, ctx, runtime, 0x316030u, {}))), scale);
            target = FPU_ADD_S(target, FPU_ADD_S(FPU_ADD_S(r, r), -1.0f));
        }
        const float min = g.ldf(obj + 0x1320u), max = g.ldf(obj + 0x1324u);
        if (FPU_C_OLT_S(target, min))
            target = min;
        else if (FPU_C_OLT_S(max, target))
            target = max;
        const float r = FPU_MUL_S(static_cast<float>(static_cast<int32_t>(call(rdram, ctx, runtime, 0x316030u, {}))), scale);
        float level = FPU_ADD_S(target, FPU_MUL_S(r, FPU_SUB_S(target, target)));
        ctx->f[3] = 0.0f;
        if (FPU_C_OLT_S(level, 0.0f))
            level = 0.0f;
        const float now = g.ldf(obj + 0x134Cu);
        g.stf(obj + 0x134Cu, FPU_C_OLT_S(level, now) ? now : level);
    }
    const float timer = g.ldf(obj + 0x134Cu);
    g.st32(obj + 0x1338u, flag);
    auto countDown = [&](uint32_t pair, float value)
    {
        const float left = FPU_SUB_S(value, dt);
        g.stf(f.at(pair), left);
        g.st32(f.at(pair + 4u), 0);
        const uint32_t pick = FPU_C_OLT_S(left, 0.0f) ? f.at(pair + 4u) : f.at(pair);
        return pick;
    };
    const uint32_t p0 = countDown(0, timer);
    setReg(ctx, 4, p0);
    const float t1 = g.ldf(obj + 0x1348u);
    const uint32_t p1 = countDown(8u, t1);
    g.stf(obj + 0x134Cu, g.ldf(p0));
    const float t2 = g.ldf(obj + 0x13A0u);
    const uint32_t p2 = countDown(0x10u, t2);
    ctx->f[1] = g.ldf(p1);
    g.stf(obj + 0x1348u, ctx->f[1]);
    ctx->f[0] = g.ldf(p2);
    g.stf(obj + 0x13A0u, ctx->f[0]);
    ctx->f[2] = 0.0f;
    setReg(ctx, 3, f.at(0x14u));
    ret(ctx, p2);
}
} // namespace fn_001a1c18

// ===== 0x1A1DF8 GetChaseDirection_1A1DF8 (was 001a1df8_GetChaseDirection_1A1DF8.cpp) =====
// 0x1A1DF8 GetChaseDirection_1A1DF8(chaser, target, out): sets chaser +0x1284 to "not target +0x2D84"; with a path
// (+0x1334) that UpdatePath_1AACE8 (+0x10, +0x1230) still follows, writes a direction to out and returns 1: the
// path's
// +0x1250 flattened (y 0) and normalized when it is not zero, else (when the point +0x1360 is more than 1 away from
// the
// target's flattened, normalized position, as the game computes it) the way to that point, flattened and normalized;
// each falls back to the target's facing (GetPart30_13C3C0, flattened, normalized, or (0, 0, 1)). Otherwise returns
// 0.
// Leaves in f0 what the game does (the last x written, or the sums it compared).PS2RECOMP-QUIRK: the compares follow
// IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a1df8 {
PS2X_DECOMP(0x1A1DF8, GetChaseDirection_1A1DF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = arg(ctx, 0), target = arg(ctx, 1), out = arg(ctx, 2);
    const Frame frame(ctx, 0xD0);
    const uint32_t facing = frame.at(0), v10 = frame.at(0x10), v20 = frame.at(0x20), v30 = frame.at(0x30);
    const uint32_t v40 = frame.at(0x40), v50 = frame.at(0x50), v60 = frame.at(0x60), v70 = frame.at(0x70);
    // 12 bytes as the game copies them: a doubleword into register lo, the last word into register hi
    auto copy3 = [&](uint32_t dst, uint32_t src, int lo, int hi) {
        const uint64_t first = g.ldu64(src);
        const uint32_t last = g.ld32(src + 8);
        setReg64(ctx, lo, first);
        setReg(ctx, hi, last);
        g.stu64(dst, first);
        g.st32(dst + 8, last);
    };
    auto flatSquared = [&](uint32_t v) { // x x + 0 + z z, y taken as the 0 just stored
        return FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(v), g.ldf(v)), 0.0f), FPU_MUL_S(g.ldf(v + 8), g.ldf(v + 8)));
    };
    auto squared = [&](uint32_t v) {
        return FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(v), g.ldf(v)), FPU_MUL_S(g.ldf(v + 4), g.ldf(v + 4))),
                         FPU_MUL_S(g.ldf(v + 8), g.ldf(v + 8)));
    };
    // v / |v| (by Dot3), or v x |v| when the length is 0; f0 left at the new x
    auto normalize = [&](uint32_t v) {
        call(rdram, ctx, runtime, 0x1190B0u, {v, v});
        const float len = FPU_SQRT_S(ctx->f[0]);
        const float k = setCC(ctx, FPU_C_LT_S(0.0f, len)) ? FPU_DIV_S(1.0f, len) : len;
        const float x = FPU_MUL_S(g.ldf(v), k), y = FPU_MUL_S(g.ldf(v + 4), k), z = FPU_MUL_S(g.ldf(v + 8), k);
        g.stf(v, x);
        g.stf(v + 4, y);
        g.stf(v + 8, z);
        ctx->f[0] = x;
    };
    // v flattened and normalized, or the fallback when it has no length on the ground plane
    auto flatten = [&](uint32_t v, uint32_t fallback, int lo, int hi) {
        g.stf(v + 4, 0.0f);
        const float n = flatSquared(v);
        ctx->f[0] = n;
        if (setCC(ctx, FPU_C_EQ_S(n, 0.0f)))
            copy3(v, fallback, lo, hi);
        else
            normalize(v);
    };

    g.st32(self + 0x1284, g.ld32(target + 0x2D84) ^ 1);
    if (g.ld32(self + 0x1334) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (call(rdram, ctx, runtime, 0x1AACE8u, {self + 0x10, self + 0x1230}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t body = target + 0x40;
    // the target's facing on the ground, or (0, 0, 1)
    copy3(v10, call(rdram, ctx, runtime, 0x13C3C0u, {body}), 3, 4);
    g.stf(v10 + 4, 0.0f);
    g.st32(v20, 0);
    g.st32(v20 + 4, 0);
    g.stf(v20 + 8, 1.0f);
    flatten(v10, v20, 2, 3);
    copy3(facing, v10, 6, 2);

    // the path's own direction
    copy3(v10, self + 0x1250, 5, 6);
    {
        const float n = squared(v10);
        ctx->f[0] = n;
        if (setCC(ctx, FPU_C_LT_S(0.0f, n)))
        {
            copy3(v30, v10, 4, 5);
            copy3(v40, facing, 3, 4);
            flatten(v30, v40, 2, 3);
            copy3(v20, v30, 6, 2);
            copy3(out, v20, 5, 6);
            ret(ctx, 1);
            return;
        }
    }

    // toward the point +0x1360, from the target's position flattened and normalized
    copy3(v30, call(rdram, ctx, runtime, 0x13C330u, {body}), 5, 6);
    g.st32(v40, 0);
    g.st32(v40 + 4, 0);
    g.stf(v40 + 8, 1.0f);
    flatten(v30, v40, 5, 6);
    copy3(v20, v30, 4, 5);
    copy3(v30, self + 0x1360, 3, 4);
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(v50 + o, FPU_SUB_S(g.ldf(v30 + o), g.ldf(v20 + o)));
    copy3(v40, v50, 2, 3);
    {
        const float n = squared(v40);
        ctx->f[0] = n;
        if (!setCC(ctx, FPU_C_LT_S(1.0f, n)))
        {
            ret(ctx, 0);
            return;
        }
    }
    copy3(v60, v40, 6, 2);
    copy3(v70, facing, 5, 6);
    flatten(v60, v70, 4, 5);
    copy3(v50, v60, 3, 4);
    copy3(out, v50, 3, 4);
    ret(ctx, 1);
}
} // namespace fn_001a1df8

// ===== 0x1A2370 RandRangeMax134C (was 001a2370_RandRangeMax134C.cpp) =====
// 0x1A2370 RandRangeMax134C(obj, lo f12, hi f13): x = lo + rand() * 2^-31 * (hi - lo), at least 0;
// obj+0x134C = max(obj+0x134C, x), also returned in f0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a2370 {
PS2X_DECOMP(0x1A2370, RandRangeMax134C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t o = arg(ctx, 0);
    const float lo = ctx->f[12], hi = ctx->f[13];
    call(rdram, ctx, runtime, 0x316030u);
    float k;
    {
        const uint32_t bits = 0x30000000u;
        std::memcpy(&k, &bits, 4);
    }
    float r = static_cast<float>(static_cast<int32_t>(reg(ctx, 2)));
    const float d = FPU_SUB_S(hi, lo);
    r = FPU_MUL_S(r, k);
    r = FPU_MUL_S(r, d);
    float x = FPU_ADD_S(lo, r);
    ctx->f[2] = 0.0f;
    if (FPU_C_OLT_S(x, 0.0f))
        x = ctx->f[2];
    const float cur = g.ldf(o + 0x134Cu);
    ctx->f[1] = cur;
    const float m = FPU_C_OLT_S(x, cur) ? cur : x;
    ctx->f[0] = m;
    g.stf(o + 0x134Cu, m);
    retVoid(ctx);
}
} // namespace fn_001a2370

// ===== 0x1A2400 Destroy_1A2400 (was 001a2400_Destroy_1A2400.cpp) =====
// 0x1A2400 Destroy_1A2400(obj, flags): +0x34 = 0, 0x1AAF90(obj + 0x10, obj + 0x1230); the use count (+0x58, not below 0)
// of +0x1350 drops and +0x1350 is cleared; +0x1294 is freed (0x202350); 0x1ACCE8(obj + 0x1220, 2), 0x1AAF10(obj +
// 0x10, 2), and obj itself is freed (0x2022E0) for flags bit 0.
#include "ps2x_decomp.h"
namespace fn_001a2400 {
PS2X_DECOMP(0x1A2400, Destroy_1A2400, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x34u, 0);
    call(rdram, ctx, runtime, 0x1AAF90u, {obj + 0x10u, obj + 0x1230u});
    if (const uint32_t res = g.ld32(obj + 0x1350u))
    {
        const uint32_t n = g.ld32(res + 0x58u) - 1u;
        g.st32(res + 0x58u, n);
        if (static_cast<int32_t>(n) < 0)
            g.st32(res + 0x58u, 0);
        g.st32(obj + 0x1350u, 0);
    }
    if (const uint32_t h = g.ld32(obj + 0x1294u))
        call(rdram, ctx, runtime, 0x202350u, {h});
    call(rdram, ctx, runtime, 0x1ACCE8u, {obj + 0x1220u, 2});
    call(rdram, ctx, runtime, 0x1AAF10u, {obj + 0x10u, 2});
    setReg(ctx, 2, flags & 1u);
    if (flags & 1u)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_001a2400

// ===== 0x1A24A8 InReach_1A24A8 (was 001a24a8_InReach_1A24A8.cpp) =====
// 0x1A24A8 InReach_1A24A8(obj, i, p, q): in states 2 and 3 (+0x1340) only while 0x1A4AE8(0x1A47B0()) < 2, otherwise
// 0; then 1 when the squared distance from p to q is above the square of reach i (floats at +0x12BC), else 0 (f0 =
// the squared distance).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a24a8 {
PS2X_DECOMP(0x1A24A8, InReach_1A24A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), i = arg(ctx, 1), p = arg(ctx, 2), q = arg(ctx, 3);
    Frame f(ctx, 0x70);
    if (g.ld32(obj + 0x1340u) - 2u < 2u)
    {
        const uint32_t set = call(rdram, ctx, runtime, 0x1A47B0u, {});
        if (call(rdram, ctx, runtime, 0x1A4AE8u, {set}) >= 2u)
        {
            ret(ctx, 0);
            return;
        }
    }
    const float dz = FPU_SUB_S(g.ldf(q + 8u), g.ldf(p + 8u));
    const float dx = FPU_SUB_S(g.ldf(q), g.ldf(p));
    const float dy = FPU_SUB_S(g.ldf(q + 4u), g.ldf(p + 4u));
    const float d[3] = {dx, dy, dz};
    for (uint32_t k = 0; k < 3; ++k)
    {
        g.stf(f.at(0x10u + k * 4u), d[k]);
        g.stf(f.at(k * 4u), d[k]);
    }
    const float reach = g.ldf(obj + (i << 2) + 0x12BCu);
    setReg(ctx, 3, obj + (i << 2));
    ctx->f[0] = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dy, dy)), FPU_MUL_S(dz, dz));
    ret(ctx, FPU_C_OLT_S(FPU_MUL_S(reach, reach), ctx->f[0]) ? 1u : 0u);
}
} // namespace fn_001a24a8

// ===== 0x1A25A8 MoveTo_1A25A8 (was 001a25a8_MoveTo_1A25A8.cpp) =====
// 0x1A25A8 MoveTo_1A25A8(obj, pos): unless +0x1210 is set: when +0x1334 and +0x34 are set the move happens only if
// pos is more than 1 away from the last point (+0x1360, squared distance); the move copies pos to +0x1360, runs
// 0x1AAB18(obj+0x10, obj+0x1230, pos, 0) and sets +0x1334.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a25a8 {
PS2X_DECOMP(0x1A25A8, MoveTo_1A25A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), pos = arg(ctx, 1);
    Frame f(ctx, 0x30);
    setReg(ctx, 4, obj + 0x10u);
    setReg(ctx, 3, pos);
    setReg(ctx, 2, g.ld32(obj + 0x1210u));
    if (g.ld32(obj + 0x1210u) != 0)
    {
        retVoid(ctx);
        return;
    }
    float d[3];
    for (uint32_t k = 0; k < 3; ++k)
    {
        d[k] = FPU_SUB_S(g.ldf(obj + 0x1360u + k * 4u), g.ldf(pos + k * 4u));
        g.stf(f.at(k * 4u), d[k]);
    }
    ctx->f[0] = g.ldf(pos);
    const float dist2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(d[0], d[0]), FPU_MUL_S(d[1], d[1])), FPU_MUL_S(d[2], d[2]));
    setReg(ctx, 2, g.ld32(obj + 0x1334u));
    if (g.ld32(obj + 0x1334u) != 0)
    {
        setReg(ctx, 2, g.ld32(obj + 0x34u));
        if (g.ld32(obj + 0x34u) != 0)
        {
            ctx->f[0] = 1.0f;
            if (!FPU_C_OLT_S(1.0f, dist2))
            {
                retVoid(ctx);
                return;
            }
        }
    }
    const uint64_t xy = static_cast<uint64_t>(g.ld32(pos)) | (static_cast<uint64_t>(g.ld32(pos + 4u)) << 32);
    const uint32_t z = g.ld32(pos + 8u);
    g.st32(obj + 0x1360u, static_cast<uint32_t>(xy));
    g.st32(obj + 0x1364u, static_cast<uint32_t>(xy >> 32));
    g.st32(obj + 0x1368u, z);
    setReg64(ctx, 8, xy);
    setReg(ctx, 9, z);
    call(rdram, ctx, runtime, 0x1AAB18u, {obj + 0x10u, obj + 0x1230u, pos, 0});
    setReg(ctx, 2, 1);
    g.st32(obj + 0x1334u, 1);
    retVoid(ctx);
}
} // namespace fn_001a25a8

// ===== 0x1A2698 Reset1334_1AAF90 (was 001a2698_Reset1334_1AAF90.cpp) =====
// 0x1A2698 Reset1334_1AAF90(obj): obj+0x1334 = 0, then 0x1AAF90(obj + 0x10, obj + 0x1230).
#include "ps2x_decomp.h"
namespace fn_001a2698 {
PS2X_DECOMP(0x1A2698, Reset1334_1AAF90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x1334u, 0);
    call(rdram, ctx, runtime, 0x1AAF90u, {obj + 0x10u, obj + 0x1230u});
    retVoid(ctx);
}
} // namespace fn_001a2698

// ===== 0x1A26C0 Facing_1A26C0 (was 001a26c0_Facing_1A26C0.cpp) =====
// 0x1A26C0 Facing_1A26C0(obj, slot, from, dir, to): 1 when the unit vector from `from` to `to` (left as it is when its
// length is not above 0) dotted with dir reaches slot's threshold (obj + slot*0x1C + 0x12D0), otherwise 0. f0 keeps
// the dot product.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a26c0 {
PS2X_DECOMP(0x1A26C0, Facing_1A26C0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), slot = arg(ctx, 1), from = arg(ctx, 2), dir = arg(ctx, 3), to = arg(ctx, 4);
    float x = FPU_SUB_S(g.ldf(to), g.ldf(from));
    float y = FPU_SUB_S(g.ldf(to + 4u), g.ldf(from + 4u));
    float z = FPU_SUB_S(g.ldf(to + 8u), g.ldf(from + 8u));
    const float len = FPU_SQRT_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z)));
    if (FPU_C_OLT_S(0.0f, len))
    {
        const float inv = FPU_DIV_S(1.0f, len);
        x = FPU_MUL_S(x, inv);
        z = FPU_MUL_S(z, inv);
        y = FPU_MUL_S(y, inv);
    }
    const float dot = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(dir), x), FPU_MUL_S(g.ldf(dir + 4u), y)), FPU_MUL_S(g.ldf(dir + 8u), z));
    ctx->f[0] = dot;
    const uint32_t row = static_cast<uint32_t>(static_cast<int32_t>(slot) * 0x1C);
    const uint32_t hit = FPU_C_OLE_S(g.ldf(row + obj + 0x12D0u), dot) ? 1u : 0u;
    setReg(ctx, 3, hit);
    ret(ctx, hit);
}
} // namespace fn_001a26c0

// ===== 0x1A27D8 InRangeXZ_12D4 (was 001a27d8_InRangeXZ_12D4.cpp) =====
// 0x1A27D8 InRangeXZ_12D4(obj, i, from, to): 0 if i is -1 (whole register). Else 1 when the x/z distance from `from`
// to `to` is within (float obj + 0x12D4 + i * 0x1C) + 0.25: dx^2 + 0 + dz^2 <= (r + 0.25)^2, else 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001a27d8 {
PS2X_DECOMP(0x1A27D8, InRangeXZ_12D4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 5) == ~0ull)
        return ret(ctx, 0);
    const uint32_t a = arg(ctx, 2), b = arg(ctx, 3);
    const float dz = FPU_SUB_S(g.ldf(b + 8u), g.ldf(a + 8u));
    const float dx = FPU_SUB_S(g.ldf(b), g.ldf(a));
    const float dy = FPU_SUB_S(g.ldf(b + 4u), g.ldf(a + 4u));
    (void)dy; // computed by the game, then replaced by 0
    const float r = g.ldf(arg(ctx, 1) * 0x1Cu + arg(ctx, 0) + 0x12D4u);
    const float d = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(dx, dx), 0.0f), FPU_MUL_S(dz, dz));
    const float rr = FPU_ADD_S(r, 0.25f);
    const float lim = FPU_MUL_S(rr, rr);
    ctx->f[0] = lim;
    ret(ctx, FPU_C_OLE_S(d, lim) ? 1u : 0u);
}
} // namespace fn_001a27d8

// ===== 0x1A2898 InitSoundState_1A2898 (was 001a2898_InitSoundState_1A2898.cpp) =====
// 0x1A2898 InitSoundState_1A2898(state): +0 = 1, +4 = the table 0x69B128, +8 = 0, clears +0xC .. +0x2C and the
// 0x440 bytes at +0x30, +0x470 and +0x474; registers four sound names (0x1FE690 on 0x6B4668, 0x6B4608, 0x6F8180,
// 0x6F8188 with the strings at 0x69AFF8 .. 0x69B048), adds five sounds to the state (0x1FF260(state, sound, 0,
// 0xFFFF for 0x6F8880, else 0x8000)) and resets two pools (0x1AA030(0x1A9F10()), 0x1AA650(0x1AA4A0())). Returns
// the state. The function list runs this entry on into the next functions; only this first function is written
// here.
#include "ps2x_decomp.h"
namespace fn_001a2898 {
PS2X_DECOMP(0x1A2898, InitSoundState_1A2898, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t state = arg(ctx, 0);
    Frame f(ctx, 0x50);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        const uint32_t offs[4] = {0x40u, 0x30u, 0x20u, 0x10u}; // s0 .. s3
        for (uint32_t k = 0; k < 4; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0u), reg64(ctx, 31));
    }
    g.st32(state + 8u, 0);
    g.st32(state, 1);
    g.st32(state + 4u, 0x69B128u);
    call(rdram, ctx, runtime, 0x3124F4u, {state + 0xCu, 0, 0x20u});
    g.st32(state + 0x2Cu, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {state + 0x30u, 0, 0x440u});
    g.st32(state + 0x470u, 0);
    g.st32(state + 0x474u, 0);
    call(rdram, ctx, runtime, 0x1FE690u, {0x6B4668u, 0x69AFF8u, 0x69B018u});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6B4608u, 0x69B020u, 0});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6F8180u, 0x69B030u, 0});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6F8188u, 0x69B048u, 0});
    call(rdram, ctx, runtime, 0x1FF260u, {state, 0x6F8880u, 0, 0xFFFFu});
    const uint32_t sounds[4] = {0x6B4668u, 0x6B4608u, 0x6F8180u, 0x6BF880u};
    for (const uint32_t sound : sounds)
        call(rdram, ctx, runtime, 0x1FF260u, {state, sound, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1AA030u, {call(rdram, ctx, runtime, 0x1A9F10u, {})});
    call(rdram, ctx, runtime, 0x1AA650u, {call(rdram, ctx, runtime, 0x1AA4A0u, {})});
    ret(ctx, state);
}
} // namespace fn_001a2898
