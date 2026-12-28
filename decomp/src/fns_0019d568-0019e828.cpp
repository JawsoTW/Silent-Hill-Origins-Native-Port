// Hand-written game functions 0x19D568 to 0x19E828 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x19D568 ChunkCbspName
//   0x19D578 ChunkCbspId
//   0x19D580 Delete_19D580
//   0x19D5B0 ChunkUvaName
//   0x19D5C0 ChunkUvaId
//   0x19D5C8 Delete_19D5C8
//   0x19D5F8 ChunkCmaName
//   0x19D608 ChunkCmaId
//   0x19D610 Delete_19D610
//   0x19D640 ChunkPxaName
//   0x19D650 ChunkPxaId
//   0x19D658 Delete_19D658
//   0x19D688 ChunkStatetransitionName
//   0x19D698 ChunkStatetransitionId
//   0x19D6A0 Delete_19D6A0
//   0x19D6D0 ChunkCombatcollisionName
//   0x19D6E0 ChunkCombatcollisionId
//   0x19D6E8 Delete_19D6E8
//   0x19D718 ChunkSplineName
//   0x19D728 ChunkSplineId
//   0x19D730 Delete_19D730
//   0x19D760 ChunkGenericdefName
//   0x19D770 ChunkGenericdefId
//   0x19D778 Delete_19D778
//   0x19D7A8 ChunkRwsName
//   0x19D7B8 ChunkRwsId
//   0x19D7C0 Delete_19D7C0
//   0x19D7F0 ChunkAinavmeshName
//   0x19D800 ChunkAinavmeshId
//   0x19D808 Delete_19D808
//   0x19D838 ChunkAudiocuesName
//   0x19D848 ChunkAudiocuesId
//   0x19D850 Delete_19D850
//   0x19D880 Return0_19D880
//   0x19D888 Return0_19D888
//   0x19D890 Delete_19D890
//   0x19D8C0 ChunkAssetgrouptagName
//   0x19D8D0 ChunkAssetgrouptagId
//   0x19D8D8 Call200430_19D8D8
//   0x19D8F8 GetIds19D8F8
//   0x19D978 Global339078_19D978
//   0x19D988 MoveToFrontOfList_19D988
//   0x19D9C0 CloseIfOpen_19D9C0
//   0x19DA00 CallWith19D988_19DA00
//   0x19DA28 CloseAll_19DA28
//   0x19DA58 DestroyCounted_19DA58
//   0x19DAC8 NewKeyObject_19DAC8
//   0x19DB38 CheckTexture_19DB38
//   0x19DBC0 Attach_19DBC0
//   0x19DC18 DestroyCounted_19DC18
//   0x19DC88 Create_19DC88
//   0x19DD90 DestroyCounted_19DD90
//   0x19DE00 NewKeyObject_19DE00
//   0x19DEB0 Destruct_19DEB0
//   0x19DF38 NewKeyObject_19DF38
//   0x19DFC0 DestroyResource_19DFC0
//   0x19E030 NewKeyObject_19E030
//   0x19E098 DestroyResource_19E098
//   0x19E120 NewKeyObject_19E120
//   0x19E180 DestroyCounted_19E180
//   0x19E1F0 NewKeyObject_19E1F0
//   0x19E278 DestroyResource_19E278
//   0x19E2E8 NewKeyObject_19E2E8
//   0x19E350 DestroyResource_19E350
//   0x19E3C0 NewKeyObject_19E3C0
//   0x19E428 DestroyResource_19E428
//   0x19E498 NewKeyObject_19E498
//   0x19E500 DestroyResource_19E500
//   0x19E580 NewKeyObject_19E580
//   0x19E5E0 DestroyCounted_19E5E0
//   0x19E650 NewKeyObject_19E650
//   0x19E6D8 DestroyResource_19E6D8
//   0x19E748 NewKeyObject_19E748
//   0x19E7B8 DestroyResource_19E7B8
//   0x19E828 NewKeyObject_19E828

// ===== 0x19D568 ChunkCbspName (was 0019d568_ChunkCbspName.cpp) =====
// 0x19D568 ChunkCbspName(): the type name "rwID_CBSP" (0x69A398).
#include "ps2x_decomp.h"
namespace fn_0019d568 {
PS2X_DECOMP(0x19D568, ChunkCbspName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A398u);
}
} // namespace fn_0019d568

// ===== 0x19D578 ChunkCbspId (was 0019d578_ChunkCbspId.cpp) =====
// 0x19D578 ChunkCbspId(): the type id for "rwID_CBSP".
#include "ps2x_decomp.h"
namespace fn_0019d578 {
PS2X_DECOMP(0x19D578, ChunkCbspId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x1100u);
}
} // namespace fn_0019d578

// ===== 0x19D580 Delete_19D580 (was 0019d580_Delete_19D580.cpp) =====
// 0x19D580 Delete_19D580(obj, flags): a destructor: sets the vtable at +0x10 to 0x69AC60; when flags bit 0
// is set, frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_0019d580 {
PS2X_DECOMP(0x19D580, Delete_19D580, ps2x_decomp::Calls)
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
} // namespace fn_0019d580

// ===== 0x19D5B0 ChunkUvaName (was 0019d5b0_ChunkUvaName.cpp) =====
// 0x19D5B0 ChunkUvaName(): the type name "UVA" (0x69A3A8).
#include "ps2x_decomp.h"
namespace fn_0019d5b0 {
PS2X_DECOMP(0x19D5B0, ChunkUvaName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A3A8u);
}
} // namespace fn_0019d5b0

// ===== 0x19D5C0 ChunkUvaId (was 0019d5c0_ChunkUvaId.cpp) =====
// 0x19D5C0 ChunkUvaId(): the type id for "UVA".
#include "ps2x_decomp.h"
namespace fn_0019d5c0 {
PS2X_DECOMP(0x19D5C0, ChunkUvaId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 43u);
}
} // namespace fn_0019d5c0

// ===== 0x19D5C8 Delete_19D5C8 (was 0019d5c8_Delete_19D5C8.cpp) =====
// 0x19D5C8 Delete_19D5C8(obj, flags): a destructor: sets the vtable at +0x10 to 0x69AC60; when flags bit 0
// is set, frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_0019d5c8 {
PS2X_DECOMP(0x19D5C8, Delete_19D5C8, ps2x_decomp::Calls)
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
} // namespace fn_0019d5c8

// ===== 0x19D5F8 ChunkCmaName (was 0019d5f8_ChunkCmaName.cpp) =====
// 0x19D5F8 ChunkCmaName(): the type name "CMA" (0x69A3B0).
#include "ps2x_decomp.h"
namespace fn_0019d5f8 {
PS2X_DECOMP(0x19D5F8, ChunkCmaName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A3B0u);
}
} // namespace fn_0019d5f8

// ===== 0x19D608 ChunkCmaId (was 0019d608_ChunkCmaId.cpp) =====
// 0x19D608 ChunkCmaId(): the type id for "CMA".
#include "ps2x_decomp.h"
namespace fn_0019d608 {
PS2X_DECOMP(0x19D608, ChunkCmaId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0xA04u);
}
} // namespace fn_0019d608

// ===== 0x19D610 Delete_19D610 (was 0019d610_Delete_19D610.cpp) =====
// 0x19D610 Delete_19D610(obj, flags): a destructor: sets the vtable at +0x10 to 0x69AC60; when flags bit 0
// is set, frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_0019d610 {
PS2X_DECOMP(0x19D610, Delete_19D610, ps2x_decomp::Calls)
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
} // namespace fn_0019d610

// ===== 0x19D640 ChunkPxaName (was 0019d640_ChunkPxaName.cpp) =====
// 0x19D640 ChunkPxaName(): the type name "PXA" (0x69A3B8).
#include "ps2x_decomp.h"
namespace fn_0019d640 {
PS2X_DECOMP(0x19D640, ChunkPxaName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A3B8u);
}
} // namespace fn_0019d640

// ===== 0x19D650 ChunkPxaId (was 0019d650_ChunkPxaId.cpp) =====
// 0x19D650 ChunkPxaId(): the type id for "PXA".
#include "ps2x_decomp.h"
namespace fn_0019d650 {
PS2X_DECOMP(0x19D650, ChunkPxaId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0xA0Au);
}
} // namespace fn_0019d650

// ===== 0x19D658 Delete_19D658 (was 0019d658_Delete_19D658.cpp) =====
// 0x19D658 Delete_19D658(obj, flags): a destructor: sets the vtable at +0x10 to 0x69AC60; when flags bit 0
// is set, frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_0019d658 {
PS2X_DECOMP(0x19D658, Delete_19D658, ps2x_decomp::Calls)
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
} // namespace fn_0019d658

// ===== 0x19D688 ChunkStatetransitionName (was 0019d688_ChunkStatetransitionName.cpp) =====
// 0x19D688 ChunkStatetransitionName(): the type name "rwID_STATETRANSITION" (0x69A3C0).
#include "ps2x_decomp.h"
namespace fn_0019d688 {
PS2X_DECOMP(0x19D688, ChunkStatetransitionName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A3C0u);
}
} // namespace fn_0019d688

// ===== 0x19D698 ChunkStatetransitionId (was 0019d698_ChunkStatetransitionId.cpp) =====
// 0x19D698 ChunkStatetransitionId(): the type id for "rwID_STATETRANSITION".
#include "ps2x_decomp.h"
namespace fn_0019d698 {
PS2X_DECOMP(0x19D698, ChunkStatetransitionId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0xC01u);
}
} // namespace fn_0019d698

// ===== 0x19D6A0 Delete_19D6A0 (was 0019d6a0_Delete_19D6A0.cpp) =====
// 0x19D6A0 Delete_19D6A0(obj, flags): a destructor: sets the vtable at +0x10 to 0x69AC60; when flags bit 0
// is set, frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_0019d6a0 {
PS2X_DECOMP(0x19D6A0, Delete_19D6A0, ps2x_decomp::Calls)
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
} // namespace fn_0019d6a0

// ===== 0x19D6D0 ChunkCombatcollisionName (was 0019d6d0_ChunkCombatcollisionName.cpp) =====
// 0x19D6D0 ChunkCombatcollisionName(): the type name "rwID_COMBATCOLLISION" (0x69A3D8).
#include "ps2x_decomp.h"
namespace fn_0019d6d0 {
PS2X_DECOMP(0x19D6D0, ChunkCombatcollisionName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A3D8u);
}
} // namespace fn_0019d6d0

// ===== 0x19D6E0 ChunkCombatcollisionId (was 0019d6e0_ChunkCombatcollisionId.cpp) =====
// 0x19D6E0 ChunkCombatcollisionId(): the type id for "rwID_COMBATCOLLISION".
#include "ps2x_decomp.h"
namespace fn_0019d6e0 {
PS2X_DECOMP(0x19D6E0, ChunkCombatcollisionId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0xC02u);
}
} // namespace fn_0019d6e0

// ===== 0x19D6E8 Delete_19D6E8 (was 0019d6e8_Delete_19D6E8.cpp) =====
// 0x19D6E8 Delete_19D6E8(obj, flags): a destructor: sets the vtable at +0x10 to 0x69AC60; when flags bit 0
// is set, frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_0019d6e8 {
PS2X_DECOMP(0x19D6E8, Delete_19D6E8, ps2x_decomp::Calls)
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
} // namespace fn_0019d6e8

// ===== 0x19D718 ChunkSplineName (was 0019d718_ChunkSplineName.cpp) =====
// 0x19D718 ChunkSplineName(): the type name "rwID_SPLINE" (0x69A3F0).
#include "ps2x_decomp.h"
namespace fn_0019d718 {
PS2X_DECOMP(0x19D718, ChunkSplineName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A3F0u);
}
} // namespace fn_0019d718

// ===== 0x19D728 ChunkSplineId (was 0019d728_ChunkSplineId.cpp) =====
// 0x19D728 ChunkSplineId(): the type id for "rwID_SPLINE".
#include "ps2x_decomp.h"
namespace fn_0019d728 {
PS2X_DECOMP(0x19D728, ChunkSplineId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 12u);
}
} // namespace fn_0019d728

// ===== 0x19D730 Delete_19D730 (was 0019d730_Delete_19D730.cpp) =====
// 0x19D730 Delete_19D730(obj, flags): a destructor: sets the vtable at +0x10 to 0x69AC60; when flags bit 0
// is set, frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_0019d730 {
PS2X_DECOMP(0x19D730, Delete_19D730, ps2x_decomp::Calls)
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
} // namespace fn_0019d730

// ===== 0x19D760 ChunkGenericdefName (was 0019d760_ChunkGenericdefName.cpp) =====
// 0x19D760 ChunkGenericdefName(): the type name "rwpID_GENERICDEF" (0x69A400).
#include "ps2x_decomp.h"
namespace fn_0019d760 {
PS2X_DECOMP(0x19D760, ChunkGenericdefName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A400u);
}
} // namespace fn_0019d760

// ===== 0x19D770 ChunkGenericdefId (was 0019d770_ChunkGenericdefId.cpp) =====
// 0x19D770 ChunkGenericdefId(): the type id for "rwpID_GENERICDEF".
#include "ps2x_decomp.h"
namespace fn_0019d770 {
PS2X_DECOMP(0x19D770, ChunkGenericdefId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x90Bu);
}
} // namespace fn_0019d770

// ===== 0x19D778 Delete_19D778 (was 0019d778_Delete_19D778.cpp) =====
// 0x19D778 Delete_19D778(obj, flags): a destructor: sets the vtable at +0x10 to 0x69AC60; when flags bit 0
// is set, frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_0019d778 {
PS2X_DECOMP(0x19D778, Delete_19D778, ps2x_decomp::Calls)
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
} // namespace fn_0019d778

// ===== 0x19D7A8 ChunkRwsName (was 0019d7a8_ChunkRwsName.cpp) =====
// 0x19D7A8 ChunkRwsName(): the type name "rwID_RWS" (0x69A418).
#include "ps2x_decomp.h"
namespace fn_0019d7a8 {
PS2X_DECOMP(0x19D7A8, ChunkRwsName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A418u);
}
} // namespace fn_0019d7a8

// ===== 0x19D7B8 ChunkRwsId (was 0019d7b8_ChunkRwsId.cpp) =====
// 0x19D7B8 ChunkRwsId(): the type id for "rwID_RWS".
#include "ps2x_decomp.h"
namespace fn_0019d7b8 {
PS2X_DECOMP(0x19D7B8, ChunkRwsId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0xC04u);
}
} // namespace fn_0019d7b8

// ===== 0x19D7C0 Delete_19D7C0 (was 0019d7c0_Delete_19D7C0.cpp) =====
// 0x19D7C0 Delete_19D7C0(obj, flags): a destructor: sets the vtable at +0x10 to 0x69AC60; when flags bit 0
// is set, frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_0019d7c0 {
PS2X_DECOMP(0x19D7C0, Delete_19D7C0, ps2x_decomp::Calls)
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
} // namespace fn_0019d7c0

// ===== 0x19D7F0 ChunkAinavmeshName (was 0019d7f0_ChunkAinavmeshName.cpp) =====
// 0x19D7F0 ChunkAinavmeshName(): the type name "rwID_AINAVMESH" (0x69A428).
#include "ps2x_decomp.h"
namespace fn_0019d7f0 {
PS2X_DECOMP(0x19D7F0, ChunkAinavmeshName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A428u);
}
} // namespace fn_0019d7f0

// ===== 0x19D800 ChunkAinavmeshId (was 0019d800_ChunkAinavmeshId.cpp) =====
// 0x19D800 ChunkAinavmeshId(): the type id for "rwID_AINAVMESH".
#include "ps2x_decomp.h"
namespace fn_0019d800 {
PS2X_DECOMP(0x19D800, ChunkAinavmeshId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0xC08u);
}
} // namespace fn_0019d800

// ===== 0x19D808 Delete_19D808 (was 0019d808_Delete_19D808.cpp) =====
// 0x19D808 Delete_19D808(obj, flags): a destructor: sets the vtable at +0x10 to 0x69AC60; when flags bit 0
// is set, frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_0019d808 {
PS2X_DECOMP(0x19D808, Delete_19D808, ps2x_decomp::Calls)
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
} // namespace fn_0019d808

// ===== 0x19D838 ChunkAudiocuesName (was 0019d838_ChunkAudiocuesName.cpp) =====
// 0x19D838 ChunkAudiocuesName(): the type name "rwID_AUDIOCUES" (0x69A438).
#include "ps2x_decomp.h"
namespace fn_0019d838 {
PS2X_DECOMP(0x19D838, ChunkAudiocuesName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A438u);
}
} // namespace fn_0019d838

// ===== 0x19D848 ChunkAudiocuesId (was 0019d848_ChunkAudiocuesId.cpp) =====
// 0x19D848 ChunkAudiocuesId(): the type id for "rwID_AUDIOCUES".
#include "ps2x_decomp.h"
namespace fn_0019d848 {
PS2X_DECOMP(0x19D848, ChunkAudiocuesId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0xF00u);
}
} // namespace fn_0019d848

// ===== 0x19D850 Delete_19D850 (was 0019d850_Delete_19D850.cpp) =====
// 0x19D850 Delete_19D850(obj, flags): a destructor: sets the vtable at +0x10 to 0x69AC60; when flags bit 0
// is set, frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_0019d850 {
PS2X_DECOMP(0x19D850, Delete_19D850, ps2x_decomp::Calls)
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
} // namespace fn_0019d850

// ===== 0x19D880 Return0_19D880 (was 0019d880_Return0_19D880.cpp) =====
// 0x19D880 Return0_19D880(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_0019d880 {
PS2X_DECOMP(0x19D880, Return0_19D880, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_0019d880

// ===== 0x19D888 Return0_19D888 (was 0019d888_Return0_19D888.cpp) =====
// 0x19D888 Return0_19D888(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_0019d888 {
PS2X_DECOMP(0x19D888, Return0_19D888, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_0019d888

// ===== 0x19D890 Delete_19D890 (was 0019d890_Delete_19D890.cpp) =====
// 0x19D890 Delete_19D890(obj, flags): a destructor: sets the vtable at +0x10 to 0x69AC60; when flags bit 0
// is set, frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_0019d890 {
PS2X_DECOMP(0x19D890, Delete_19D890, ps2x_decomp::Calls)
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
} // namespace fn_0019d890

// ===== 0x19D8C0 ChunkAssetgrouptagName (was 0019d8c0_ChunkAssetgrouptagName.cpp) =====
// 0x19D8C0 ChunkAssetgrouptagName(): the type name "rwID_ASSETGROUPTAG" (0x69A448).
#include "ps2x_decomp.h"
namespace fn_0019d8c0 {
PS2X_DECOMP(0x19D8C0, ChunkAssetgrouptagName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A448u);
}
} // namespace fn_0019d8c0

// ===== 0x19D8D0 ChunkAssetgrouptagId (was 0019d8d0_ChunkAssetgrouptagId.cpp) =====
// 0x19D8D0 ChunkAssetgrouptagId(): the type id for "rwID_ASSETGROUPTAG".
#include "ps2x_decomp.h"
namespace fn_0019d8d0 {
PS2X_DECOMP(0x19D8D0, ChunkAssetgrouptagId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0xF00u);
}
} // namespace fn_0019d8d0

// ===== 0x19D8D8 Call200430_19D8D8 (was 0019d8d8_Call200430_19D8D8.cpp) =====
// 0x19D8D8 Call200430_19D8D8(a0, a1, a2, a3): func_200430 (0x200430) with the same arguments; returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_0019d8d8 {
PS2X_DECOMP(0x19D8D8, Call200430_19D8D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x200430u);
    retVoid(ctx);
}
} // namespace fn_0019d8d8

// ===== 0x19D8F8 GetIds19D8F8 (was 0019d8f8_GetIds19D8F8.cpp) =====
// 0x19D8F8 GetIds19D8F8(obj): obj->+0x18 = (the word at 0x6862A0)->+8; a = 0x1DDB60(obj): obj->+0x1C = 0 or
// (a->+0x10)->+8; b = 0x1EE0D0(a0 as that call left it): obj->+0x20 = 0 (returns 0) or (b->+0x10)->+8 (returns
// b->+0x10)
#include "ps2x_decomp.h"
namespace fn_0019d8f8 {
PS2X_DECOMP(0x19D8F8, GetIds19D8F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x18, g.ld32(g.ld32(0x6862A0u) + 8));
    const uint32_t a = call(rdram, ctx, runtime, 0x1DDB60u); // obj (a0) as it came
    g.st32(obj + 0x1C, reg64(ctx, 2) == 0 ? 0u : g.ld32(g.ld32(a + 0x10) + 8));
    const uint32_t b = call(rdram, ctx, runtime, 0x1EE0D0u);
    if (reg64(ctx, 2) == 0)
    {
        g.st32(obj + 0x20, 0);
        retVoid(ctx);
        return;
    }
    const uint32_t node = g.ld32(b + 0x10);
    g.st32(obj + 0x20, g.ld32(node + 8));
    ret(ctx, node);
}
} // namespace fn_0019d8f8

// ===== 0x19D978 Global339078_19D978 (was 0019d978_Global339078_19D978.cpp) =====
// 0x19D978 Global339078_19D978(): the word at 0x339078.
#include "ps2x_decomp.h"
namespace fn_0019d978 {
PS2X_DECOMP(0x19D978, Global339078_19D978, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x339078u));
}
} // namespace fn_0019d978

// ===== 0x19D988 MoveToFrontOfList_19D988 (was 0019d988_MoveToFrontOfList_19D988.cpp) =====
// 0x19D988 MoveToFrontOfList_19D988(node): UnlinkIfLinked4_22AFA0 (0x22AFA0)(node), then MoveToListFront_22AF48
// (0x22AF48)(the list at 0x339078, node); returns node
#include "ps2x_decomp.h"
namespace fn_0019d988 {
PS2X_DECOMP(0x19D988, MoveToFrontOfList_19D988, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t node = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x22AFA0u);
    setReg(ctx, 3, 0x340000u);
    setReg64(ctx, 5, node);
    call(rdram, ctx, runtime, 0x22AF48u, {g.ld32(0x339078u)});
    setReg64(ctx, 2, node);
    retVoid(ctx);
}
} // namespace fn_0019d988

// ===== 0x19D9C0 CloseIfOpen_19D9C0 (was 0019d9c0_CloseIfOpen_19D9C0.cpp) =====
// 0x19D9C0 CloseIfOpen_19D9C0(obj): func_22ADD0 (0x22ADD0)(obj) when obj->+0x54 is 1; returns obj
#include "ps2x_decomp.h"
namespace fn_0019d9c0 {
PS2X_DECOMP(0x19D9C0, CloseIfOpen_19D9C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    setReg(ctx, 3, 1);
    if (g.ld32(static_cast<uint32_t>(obj) + 0x54) == 1)
        call(rdram, ctx, runtime, 0x22ADD0u);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0019d9c0

// ===== 0x19DA00 CallWith19D988_19DA00 (was 0019da00_CallWith19D988_19DA00.cpp) =====
// 0x19DA00 CallWith19D988_19DA00(a0): func_22AC58 (0x22AC58)(a0, 0x19D988, 0); returns what that returns
#include "ps2x_decomp.h"
namespace fn_0019da00 {
PS2X_DECOMP(0x19DA00, CallWith19D988_19DA00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 5, 0x19D988u);
    setReg64(ctx, 6, 0);
    call(rdram, ctx, runtime, 0x22AC58u);
    retVoid(ctx);
}
} // namespace fn_0019da00

// ===== 0x19DA28 CloseAll_19DA28 (was 0019da28_CloseAll_19DA28.cpp) =====
// 0x19DA28 CloseAll_19DA28(): func_22AC58 (0x22AC58)(the object at 0x339078, CloseIfOpen_19D9C0 (0x19D9C0),
// 0): runs CloseIfOpen on each of its entries
#include "ps2x_decomp.h"
namespace fn_0019da28 {
PS2X_DECOMP(0x19DA28, CloseAll_19DA28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x22AC58u, {g.ld32(0x339078u), 0x19D9C0u, 0});
    retVoid(ctx);
}
} // namespace fn_0019da28

// ===== 0x19DA58 DestroyCounted_19DA58 (was 0019da58_DestroyCounted_19DA58.cpp) =====
// 0x19DA58 DestroyCounted_19DA58(obj, flags): a destructor: vtable +0x3C = 0x69AC48; takes obj->+0x24 (its
// size) off the count at obj->+0x38 +0xC and off the total at 0x5C0160; func_25C730 (0x25C730)(obj->+0x18); then the
// base destructor func_201658 (0x201658)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_0019da58 {
PS2X_DECOMP(0x19DA58, DestroyCounted_19DA58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x69AC48u);
    const uint32_t owner = g.ld32(o + 0x38), size = g.ld32(o + 0x24);
    g.st32(owner + 0xC, g.ld32(owner + 0xC) - size);
    g.st32(0x5C0160u, g.ld32(0x5C0160u) - size);
    setReg(ctx, 7, 0x5C0000u);
    setReg(ctx, 6, owner);
    call(rdram, ctx, runtime, 0x25C730u, {g.ld32(o + 0x18)});
    setReg64(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x201658u);
    retVoid(ctx);
}
} // namespace fn_0019da58

// ===== 0x19DAC8 NewKeyObject_19DAC8 (was 0019dac8_NewKeyObject_19DAC8.cpp) =====
// 0x19DAC8 NewKeyObject_19DAC8(unused, unused, unused, x): allocates 0x40 bytes (func_2023C0 (0x2023C0)(0x40, 2)),
// InitKeyObj_5C0168 (0x2015C8)(it), vtable +0x3C = 0x69AC48, +0x18 = func_253DD8 (0x253DD8)(x) (stored after
// SetField14_RetObj (0x2EE888)(0x686290, 0)); returns it
#include "ps2x_decomp.h"
namespace fn_0019dac8 {
PS2X_DECOMP(0x19DAC8, NewKeyObject_19DAC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 7);
    // port 5530: the game keeps these in s0 / s1 / s2 (saved on entry, put back on return); the librw bridge reads
    // the new object from one of them at the call it watches (ps2x_librw_bridge.cpp kAfter...), so it must be there
    struct KeepS5530
    {
        R5900Context *c;
        __m128i s[3];
        explicit KeepS5530(R5900Context *x) : c(x) { for (int i = 0; i < 3; ++i) s[i] = c->r[16 + i]; }
        ~KeepS5530() { for (int i = 0; i < 3; ++i) c->r[16 + i] = s[i]; }
    } keepS5530(ctx);
    setReg64(ctx, 17, x);
    call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
    const uint64_t objWhole = reg64(ctx, 2);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    setReg64(ctx, 16, objWhole);
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x2015C8u);
    g.st32(obj + 0x3C, 0x69AC48u);
    setReg64(ctx, 4, x);
    const uint32_t value = call(rdram, ctx, runtime, 0x253DD8u);
    setReg64(ctx, 17, reg64(ctx, 2)); // s1 = the world at 0x19DB14 (kAfterWorld)
    call(rdram, ctx, runtime, 0x2EE888u, {0x686290u, 0});
    g.st32(obj + 0x18, value);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_0019dac8

// ===== 0x19DB38 CheckTexture_19DB38 (was 0019db38_CheckTexture_19DB38.cpp) =====
// 0x19DB38 CheckTexture_19DB38(item): when func_280B80 (0x280B80)(item) is 2 and GetState2SlotWord4 (0x280E98)(item)
// is 0: func_2806F0 (0x2806F0)(item, 0), RpMaterialSetTexture (0x257DA8)(item, 0) and a debug message
// VarArgsStub107A18 (0x107A18)(0x69A4B8, item->+0 ? item->+0 + 0x10 : 0x69A460). Returns item.
#include "ps2x_decomp.h"
namespace fn_0019db38 {
PS2X_DECOMP(0x19DB38, CheckTexture_19DB38, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t itemWhole = reg64(ctx, 4);
    const uint32_t item = static_cast<uint32_t>(itemWhole);
    call(rdram, ctx, runtime, 0x280B80u);
    if (reg64(ctx, 2) == 2)
    {
        setReg64(ctx, 4, itemWhole);
        call(rdram, ctx, runtime, 0x280E98u);
        if (reg64(ctx, 2) == 0)
        {
            const uint32_t first = g.ld32(item);
            const uint32_t name = first != 0 ? first + 0x10 : 0x69A460u;
            setReg(ctx, 3, first);
            setReg(ctx, 2, first + 0x10);
            setReg64(ctx, 4, itemWhole);
            setReg(ctx, 5, 0);
            call(rdram, ctx, runtime, 0x2806F0u);
            setReg64(ctx, 4, itemWhole);
            setReg(ctx, 5, 0);
            call(rdram, ctx, runtime, 0x257DA8u);
            call(rdram, ctx, runtime, 0x107A18u, {0x69A4B8u, name});
        }
    }
    setReg64(ctx, 2, itemWhole);
    retVoid(ctx);
}
} // namespace fn_0019db38

// ===== 0x19DBC0 Attach_19DBC0 (was 0019dbc0_Attach_19DBC0.cpp) =====
// 0x19DBC0 Attach_19DBC0(obj): when p = obj->+0x18 is set, func_256598 (0x256598)(p, 0x19DB38,
// func_21B3A8 (0x21B3A8)(p)); returns obj
#include "ps2x_decomp.h"
namespace fn_0019dbc0 {
PS2X_DECOMP(0x19DBC0, Attach_19DBC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t p = g.ld32(static_cast<uint32_t>(obj) + 0x18);
    if (p != 0)
    {
        const uint32_t r = call(rdram, ctx, runtime, 0x21B3A8u, {p});
        call(rdram, ctx, runtime, 0x256598u, {p, 0x19DB38u, r});
    }
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0019dbc0

// ===== 0x19DC18 DestroyCounted_19DC18 (was 0019dc18_DestroyCounted_19DC18.cpp) =====
// 0x19DC18 DestroyCounted_19DC18(obj, flags): a destructor: vtable +0x3C = 0x69ABF8; takes obj->+0x24 (its
// size) off the count at obj->+0x38 +0xC and off the total at 0x5C0160; func_2554D0 (0x2554D0)(obj->+0x18); then the
// base destructor func_201658 (0x201658)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_0019dc18 {
PS2X_DECOMP(0x19DC18, DestroyCounted_19DC18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x69ABF8u);
    const uint32_t owner = g.ld32(o + 0x38), size = g.ld32(o + 0x24);
    g.st32(owner + 0xC, g.ld32(owner + 0xC) - size);
    g.st32(0x5C0160u, g.ld32(0x5C0160u) - size);
    setReg(ctx, 7, 0x5C0000u);
    setReg(ctx, 6, owner);
    call(rdram, ctx, runtime, 0x2554D0u, {g.ld32(o + 0x18)});
    setReg64(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x201658u);
    retVoid(ctx);
}
} // namespace fn_0019dc18

// ===== 0x19DC88 Create_19DC88 (was 0019dc88_Create_19DC88.cpp) =====
// 0x19DC88 Create_19DC88(-, -, -, source): makes a 0x40-byte key object (func_2023C0 (0x2023C0)(0x40, 2),
// InitKeyObj_5C0168 0x2015C8, vtable 0x69ABF8 at +0x3C) holding the atomic Call254918WithEmptyPair (0x2559D0)(source)
// at +0x18. When a sector list can be made (NewWorldSectorLists 0x255728) the atomic is put in it once with a
// temporary frame (NewImageObject 0x226248, RpAtomicSetFrame 0x255FC0, LinkNode40 0x255888, func_292D20 (0x292D20)
// (list, Global6F89DC_1D8660 ()), UnlinkNode40 0x2558B8, func_2557E0 0x2557E0, RwFrameDestroy 0x226348). Its geometry
// (+0x18) gets the material callback 0x19DB38 (RpGeometryForAllMaterials (0x256598)(geometry, 0x19DB38,
// GetPluginCounter (0x21B3A8)(geometry))). Returns the key object.
#include "ps2x_decomp.h"
namespace fn_0019dc88 {
PS2X_DECOMP(0x19DC88, Create_19DC88, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t source = reg64(ctx, 7);
    const Frame frame(ctx, 0x50);
    const uint32_t key = call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
    call(rdram, ctx, runtime, 0x2015C8u, {key});
    setReg(ctx, 3, 0x69ABF8u);
    g.st32(key + 0x3C, 0x69ABF8u);
    setReg64(ctx, 4, source);
    const uint32_t atomic = call(rdram, ctx, runtime, 0x2559D0u);
    if (const uint32_t list = call(rdram, ctx, runtime, 0x255728u); list != 0)
    {
        const uint32_t frameObj = call(rdram, ctx, runtime, 0x226248u);
        call(rdram, ctx, runtime, 0x255FC0u, {atomic, frameObj});
        call(rdram, ctx, runtime, 0x255888u, {list, atomic});
        const uint32_t world = call(rdram, ctx, runtime, 0x1D8660u);
        call(rdram, ctx, runtime, 0x292D20u, {list, world});
        call(rdram, ctx, runtime, 0x2558B8u, {list, atomic});
        call(rdram, ctx, runtime, 0x2557E0u, {list});
        call(rdram, ctx, runtime, 0x255FC0u, {atomic, 0});
        call(rdram, ctx, runtime, 0x226348u, {frameObj});
    }
    if (const uint32_t geometry = g.ld32(atomic + 0x18); geometry != 0)
    {
        const uint32_t counter = call(rdram, ctx, runtime, 0x21B3A8u, {geometry});
        call(rdram, ctx, runtime, 0x256598u, {geometry, 0x19DB38u, counter});
    }
    g.st32(key + 0x18, atomic);
    ret(ctx, key);
}
} // namespace fn_0019dc88

// ===== 0x19DD90 DestroyCounted_19DD90 (was 0019dd90_DestroyCounted_19DD90.cpp) =====
// 0x19DD90 DestroyCounted_19DD90(obj, flags): a destructor: vtable +0x3C = 0x69ABA8; takes obj->+0x24 (its
// size) off the count at obj->+0x38 +0xC and off the total at 0x5C0160; func_2557E0 (0x2557E0)(obj->+0x18); then the
// base destructor func_201658 (0x201658)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_0019dd90 {
PS2X_DECOMP(0x19DD90, DestroyCounted_19DD90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x69ABA8u);
    const uint32_t owner = g.ld32(o + 0x38), size = g.ld32(o + 0x24);
    g.st32(owner + 0xC, g.ld32(owner + 0xC) - size);
    g.st32(0x5C0160u, g.ld32(0x5C0160u) - size);
    setReg(ctx, 7, 0x5C0000u);
    setReg(ctx, 6, owner);
    call(rdram, ctx, runtime, 0x2557E0u, {g.ld32(o + 0x18)});
    setReg64(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x201658u);
    retVoid(ctx);
}
} // namespace fn_0019dd90

// ===== 0x19DE00 NewKeyObject_19DE00 (was 0019de00_NewKeyObject_19DE00.cpp) =====
// 0x19DE00 NewKeyObject_19DE00(?, ?, ?, source): a 0x40-byte key object (func_2023C0 (0x2023C0)(0x40, 2),
// InitKeyObj_5C0168 (0x2015C8)) with vtable +0x3C = 0x69ABA8; clears +0x14 of the two slots GetSlotAt33E688
// (0x1DDB60) and GetSlotAt33E7C0 (0x1EE0D0) (SetField14_RetObj (0x2EE888)(slot, 0)); clump = func_2559F8
// (0x2559F8)(source), func_292D20 (0x292D20)(clump, Global6F89DC_1D8660 (0x1D8660)()), RpClumpForAllAtomics
// (0x255168)(clump, 0x19DBC0, source); +0x18 = clump; returns the object
#include "ps2x_decomp.h"
namespace fn_0019de00 {
PS2X_DECOMP(0x19DE00, NewKeyObject_19DE00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t source = reg64(ctx, 7);
    // port 5530: the game keeps these in s0 / s1 / s2 (saved on entry, put back on return); the librw bridge reads
    // the new object from one of them at the call it watches (ps2x_librw_bridge.cpp kAfter...), so it must be there
    struct KeepS5530
    {
        R5900Context *c;
        __m128i s[3];
        explicit KeepS5530(R5900Context *x) : c(x) { for (int i = 0; i < 3; ++i) s[i] = c->r[16 + i]; }
        ~KeepS5530() { for (int i = 0; i < 3; ++i) c->r[16 + i] = s[i]; }
    } keepS5530(ctx);
    setReg64(ctx, 18, source);
    call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
    const uint64_t keyWhole = reg64(ctx, 2);
    const uint32_t key = static_cast<uint32_t>(keyWhole);
    setReg64(ctx, 17, keyWhole);
    setReg64(ctx, 4, keyWhole);
    call(rdram, ctx, runtime, 0x2015C8u);
    g.st32(key + 0x3C, 0x69ABA8u);
    for (const uint32_t getSlot : {0x1DDB60u, 0x1EE0D0u})
    {
        call(rdram, ctx, runtime, getSlot);
        setReg64(ctx, 4, reg64(ctx, 2));
        setReg(ctx, 5, 0);
        call(rdram, ctx, runtime, 0x2EE888u);
    }
    setReg64(ctx, 4, source);
    call(rdram, ctx, runtime, 0x2559F8u);
    const uint64_t clump = reg64(ctx, 2);
    setReg64(ctx, 16, clump); // s0 = the clump at 0x19DE68 (kAfterClump)
    call(rdram, ctx, runtime, 0x1D8660u);
    setReg64(ctx, 5, reg64(ctx, 2));
    setReg64(ctx, 4, clump);
    call(rdram, ctx, runtime, 0x292D20u);
    setReg64(ctx, 4, clump);
    setReg(ctx, 5, 0x19DBC0u);
    setReg64(ctx, 6, source);
    call(rdram, ctx, runtime, 0x255168u);
    g.st32(key + 0x18, static_cast<uint32_t>(clump));
    setReg64(ctx, 2, keyWhole);
    retVoid(ctx);
}
} // namespace fn_0019de00

// ===== 0x19DEB0 Destruct_19DEB0 (was 0019deb0_Destruct_19DEB0.cpp) =====
// 0x19DEB0 Destruct_19DEB0(obj, flags): vtable +0x3C = 0x69AB58; takes its size obj->+0x24 off the counters
// obj->+0x38->+0xC and the word 0x5C0160; releases obj->+0x18 (func_1E2408 (0x1E2408), then FreeAndReturn1
// (0x276200)); then the base func_201658 (0x201658)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_0019deb0 {
PS2X_DECOMP(0x19DEB0, Destruct_19DEB0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    g.st32(obj + 0x3C, 0x69AB58u);
    const uint32_t owner = g.ld32(obj + 0x38);
    const uint32_t size = g.ld32(obj + 0x24);
    g.st32(owner + 0xC, g.ld32(owner + 0xC) - size);
    g.st32(0x5C0160u, g.ld32(0x5C0160u) - size);
    const uint32_t value = g.ld32(obj + 0x18);
    setReg(ctx, 6, owner);
    setReg(ctx, 7, 0x5C0000u);
    call(rdram, ctx, runtime, 0x1E2408u, {value});
    call(rdram, ctx, runtime, 0x276200u, {value});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x201658u);
    retVoid(ctx);
}
} // namespace fn_0019deb0

// ===== 0x19DF38 NewKeyObject_19DF38 (was 0019df38_NewKeyObject_19DF38.cpp) =====
// 0x19DF38 NewKeyObject_19DF38(unused, unused, unused, x): allocates 0x40 bytes (func_2023C0 (0x2023C0)(0x40, 2)),
// InitKeyObj_5C0168 (0x2015C8)(it), vtable +0x3C = 0x69AB58, +0x18 = func_2751E0 (0x2751E0)(x); unless that one's
// type (->+0->+0) is 0x1101 or 0x1102 it also gets func_1E2AC8 (0x1E2AC8)(it) first; returns the new object
#include "ps2x_decomp.h"
namespace fn_0019df38 {
PS2X_DECOMP(0x19DF38, NewKeyObject_19DF38, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 7);
    call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
    const uint64_t objWhole = reg64(ctx, 2);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x2015C8u);
    g.st32(obj + 0x3C, 0x69AB58u);
    setReg64(ctx, 4, x);
    call(rdram, ctx, runtime, 0x2751E0u);
    const uint64_t value = reg64(ctx, 2);
    const uint32_t type = g.ld32(g.ld32(static_cast<uint32_t>(value)));
    if (type - 0x1101u >= 2u)
    {
        setReg64(ctx, 4, value);
        call(rdram, ctx, runtime, 0x1E2AC8u);
    }
    g.st32(obj + 0x18, static_cast<uint32_t>(value));
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_0019df38

// ===== 0x19DFC0 DestroyResource_19DFC0 (was 0019dfc0_DestroyResource_19DFC0.cpp) =====
// 0x19DFC0 DestroyResource_19DFC0(obj, flags): destructor of a resource holder: sets the vtable +0x3C to 0x69AB08, takes its size
// (+0x24) off its pool's total ([+0x38]+0xC) and off the global total [0x5C0160], lets go of the resource +0x18
// (FreeEntryTable) and runs the base destructor Dtor_6A3A00(obj, flags).
#include "ps2x_decomp.h"
namespace fn_0019dfc0 {
PS2X_DECOMP(0x19DFC0, DestroyResource_19DFC0, ps2x_decomp::Calls)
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
    g.st32(obj + 0x3Cu, 0x69AB08u);
    setReg64(ctx, 17, flagsReg);
    const uint32_t pool = g.ld32(obj + 0x38u), size = g.ld32(obj + 0x24u);
    setReg(ctx, 6, pool);
    setReg(ctx, 4, size);
    setReg(ctx, 2, g.ld32(pool + 0xCu) - size);
    g.st32(pool + 0xCu, g.ld32(pool + 0xCu) - size);
    setReg(ctx, 3, g.ld32(0x5C0160u) - size);
    g.st32(0x5C0160u, g.ld32(0x5C0160u) - size);
    setReg(ctx, 4, g.ld32(obj + 0x18u));
    call(rdram, ctx, runtime, 0x27DB08u, {}); // FreeEntryTable(resource)
    setReg64(ctx, 4, objReg);
    setReg64(ctx, 5, flagsReg);
    call(rdram, ctx, runtime, 0x201658u, {}); // Dtor_6A3A00(obj, flags)
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_0019dfc0

// ===== 0x19E030 NewKeyObject_19E030 (was 0019e030_NewKeyObject_19E030.cpp) =====
// 0x19E030 NewKeyObject_19E030(unused, unused, unused, x): allocates 0x40 bytes (func_2023C0 (0x2023C0)(0x40, 2)),
// InitKeyObj_5C0168_2015C8 (0x2015C8)(it), its vtable (+0x3C) = 0x69AB08, and +0x18 = func_27D720 (0x27D720)(x);
// returns it
#include "ps2x_decomp.h"
namespace fn_0019e030 {
PS2X_DECOMP(0x19E030, NewKeyObject_19E030, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 7);
    const uint32_t obj = call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
    call(rdram, ctx, runtime, 0x2015C8u, {obj});
    setReg(ctx, 3, 0x69AB08u);
    setReg64(ctx, 4, x);
    g.st32(obj + 0x3C, 0x69AB08u);
    g.st32(obj + 0x18, call(rdram, ctx, runtime, 0x27D720u));
    ret(ctx, obj);
}
} // namespace fn_0019e030

// ===== 0x19E098 DestroyResource_19E098 (was 0019e098_DestroyResource_19E098.cpp) =====
// 0x19E098 DestroyResource_19E098(obj, flags): destructor of a resource holder: sets the vtable +0x3C to 0x69AAB8,
// takes its size (+0x24) off its pool's total ([+0x38]+0xC) and off the global total [0x5C0160], destroys the
// resource +0x18 when there is one (its virtual destructor: vtable +0x298, this-offset +8, method +0xC, flags 3)
// and runs the base destructor Dtor_6A3A00(obj, flags).
#include "ps2x_decomp.h"
namespace fn_0019e098 {
PS2X_DECOMP(0x19E098, DestroyResource_19E098, ps2x_decomp::Calls)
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
    g.st32(obj + 0x3Cu, 0x69AAB8u);
    const uint32_t pool = g.ld32(obj + 0x38u), size = g.ld32(obj + 0x24u);
    setReg(ctx, 4, size);
    setReg(ctx, 2, g.ld32(pool + 0xCu) - size);
    g.st32(pool + 0xCu, g.ld32(pool + 0xCu) - size);
    setReg(ctx, 3, g.ld32(0x5C0160u) - size);
    g.st32(0x5C0160u, g.ld32(0x5C0160u) - size);
    const uint32_t resource = g.ld32(obj + 0x18u);
    setReg(ctx, 6, resource);
    setReg64(ctx, 17, flagsReg);
    if (resource != 0)
    {
        const uint32_t vt = g.ld32(resource + 0x298u);
        setReg(ctx, 2, vt);
        setReg(ctx, 5, 3u);
        const uint32_t fn = g.ld32(vt + 0xCu);
        setReg(ctx, 3, fn);
        setReg(ctx, 4, resource + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 8u))));
        call(rdram, ctx, runtime, fn, {}); // resource->~(3)
    }
    setReg64(ctx, 4, objReg);
    setReg64(ctx, 5, flagsReg);
    call(rdram, ctx, runtime, 0x201658u, {}); // Dtor_6A3A00(obj, flags)
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_0019e098

// ===== 0x19E120 NewKeyObject_19E120 (was 0019e120_NewKeyObject_19E120.cpp) =====
// 0x19E120 NewKeyObject_19E120(unused, unused, unused, x): allocates 0x40 bytes (func_2023C0 (0x2023C0)(0x40, 2)),
// InitKeyObj_5C0168_2015C8 (0x2015C8)(it), its vtable (+0x3C) = 0x69AAB8, and +0x18 = func_216F28 (0x216F28)(x);
// returns it
#include "ps2x_decomp.h"
namespace fn_0019e120 {
PS2X_DECOMP(0x19E120, NewKeyObject_19E120, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 7);
    const uint32_t obj = call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
    call(rdram, ctx, runtime, 0x2015C8u, {obj});
    setReg(ctx, 3, 0x69AAB8u);
    setReg64(ctx, 4, x);
    g.st32(obj + 0x3C, 0x69AAB8u);
    g.st32(obj + 0x18, call(rdram, ctx, runtime, 0x216F28u));
    ret(ctx, obj);
}
} // namespace fn_0019e120

// ===== 0x19E180 DestroyCounted_19E180 (was 0019e180_DestroyCounted_19E180.cpp) =====
// 0x19E180 DestroyCounted_19E180(obj, flags): a destructor: vtable +0x3C = 0x69AA68; takes obj->+0x24 (its
// size) off the count at obj->+0x38 +0xC and off the total at 0x5C0160; func_22ABB0 (0x22ABB0)(obj->+0x18); then the
// base destructor func_201658 (0x201658)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_0019e180 {
PS2X_DECOMP(0x19E180, DestroyCounted_19E180, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x69AA68u);
    const uint32_t owner = g.ld32(o + 0x38), size = g.ld32(o + 0x24);
    g.st32(owner + 0xC, g.ld32(owner + 0xC) - size);
    g.st32(0x5C0160u, g.ld32(0x5C0160u) - size);
    setReg(ctx, 7, 0x5C0000u);
    setReg(ctx, 6, owner);
    call(rdram, ctx, runtime, 0x22ABB0u, {g.ld32(o + 0x18)});
    setReg64(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x201658u);
    retVoid(ctx);
}
} // namespace fn_0019e180

// ===== 0x19E1F0 NewKeyObject_19E1F0 (was 0019e1f0_NewKeyObject_19E1F0.cpp) =====
// 0x19E1F0 NewKeyObject_19E1F0(unused, unused, y, x): allocates 0x40 bytes (func_2023C0 (0x2023C0)(0x40, 2)),
// InitKeyObj_5C0168 (0x2015C8)(it), vtable +0x3C = 0x69AA68; v = func_223658 (0x223658)(x), StartWithCallback_19F330
// (0x19F330)(v, y), SetSlotField10 (0x22B050)(0); +0x18 = v; returns the new object
#include "ps2x_decomp.h"
namespace fn_0019e1f0 {
PS2X_DECOMP(0x19E1F0, NewKeyObject_19E1F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t y = reg64(ctx, 6), x = reg64(ctx, 7);
    // port 5530: the game keeps these in s0 / s1 / s2 (saved on entry, put back on return); the librw bridge reads
    // the new object from one of them at the call it watches (ps2x_librw_bridge.cpp kAfter...), so it must be there
    struct KeepS5530
    {
        R5900Context *c;
        __m128i s[3];
        explicit KeepS5530(R5900Context *x) : c(x) { for (int i = 0; i < 3; ++i) s[i] = c->r[16 + i]; }
        ~KeepS5530() { for (int i = 0; i < 3; ++i) c->r[16 + i] = s[i]; }
    } keepS5530(ctx);
    setReg64(ctx, 17, x);
    setReg64(ctx, 18, y);
    call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
    const uint64_t objWhole = reg64(ctx, 2);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    setReg64(ctx, 16, objWhole);
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x2015C8u);
    g.st32(obj + 0x3C, 0x69AA68u);
    setReg64(ctx, 4, x);
    call(rdram, ctx, runtime, 0x223658u);
    const uint64_t value = reg64(ctx, 2);
    setReg64(ctx, 17, value); // s1 = the dictionary at 0x19E240 (kAfterTexDict)
    setReg64(ctx, 4, value);
    setReg64(ctx, 5, y);
    call(rdram, ctx, runtime, 0x19F330u);
    call(rdram, ctx, runtime, 0x22B050u, {0});
    g.st32(obj + 0x18, static_cast<uint32_t>(value));
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_0019e1f0

// ===== 0x19E278 DestroyResource_19E278 (was 0019e278_DestroyResource_19E278.cpp) =====
// 0x19E278 DestroyResource_19E278(obj, flags): destructor of a resource holder: sets the vtable +0x3C to 0x69AA18, takes its size
// (+0x24) off its pool's total ([+0x38]+0xC) and off the global total [0x5C0160], lets go of the resource +0x18
// (DestroyUnlessField50) and runs the base destructor Dtor_6A3A00(obj, flags).
#include "ps2x_decomp.h"
namespace fn_0019e278 {
PS2X_DECOMP(0x19E278, DestroyResource_19E278, ps2x_decomp::Calls)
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
    g.st32(obj + 0x3Cu, 0x69AA18u);
    setReg64(ctx, 17, flagsReg);
    const uint32_t pool = g.ld32(obj + 0x38u), size = g.ld32(obj + 0x24u);
    setReg(ctx, 6, pool);
    setReg(ctx, 4, size);
    setReg(ctx, 2, g.ld32(pool + 0xCu) - size);
    g.st32(pool + 0xCu, g.ld32(pool + 0xCu) - size);
    setReg(ctx, 3, g.ld32(0x5C0160u) - size);
    g.st32(0x5C0160u, g.ld32(0x5C0160u) - size);
    setReg(ctx, 4, g.ld32(obj + 0x18u));
    call(rdram, ctx, runtime, 0x2D7000u, {}); // DestroyUnlessField50(resource)
    setReg64(ctx, 4, objReg);
    setReg64(ctx, 5, flagsReg);
    call(rdram, ctx, runtime, 0x201658u, {}); // Dtor_6A3A00(obj, flags)
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_0019e278

// ===== 0x19E2E8 NewKeyObject_19E2E8 (was 0019e2e8_NewKeyObject_19E2E8.cpp) =====
// 0x19E2E8 NewKeyObject_19E2E8(unused, unused, unused, x): allocates 0x40 bytes (func_2023C0 (0x2023C0)(0x40, 2)),
// InitKeyObj_5C0168_2015C8 (0x2015C8)(it), its vtable (+0x3C) = 0x69AA18, and +0x18 = func_2D70E8 (0x2D70E8)(x);
// returns it
#include "ps2x_decomp.h"
namespace fn_0019e2e8 {
PS2X_DECOMP(0x19E2E8, NewKeyObject_19E2E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 7);
    const uint32_t obj = call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
    call(rdram, ctx, runtime, 0x2015C8u, {obj});
    setReg(ctx, 3, 0x69AA18u);
    setReg64(ctx, 4, x);
    g.st32(obj + 0x3C, 0x69AA18u);
    g.st32(obj + 0x18, call(rdram, ctx, runtime, 0x2D70E8u));
    ret(ctx, obj);
}
} // namespace fn_0019e2e8

// ===== 0x19E350 DestroyResource_19E350 (was 0019e350_DestroyResource_19E350.cpp) =====
// 0x19E350 DestroyResource_19E350(obj, flags): destructor of a resource holder: sets the vtable +0x3C to 0x69A9C8, takes its size
// (+0x24) off its pool's total ([+0x38]+0xC) and off the global total [0x5C0160], lets go of the resource +0x18
// (DestroyUnlessOwned2D9658) and runs the base destructor Dtor_6A3A00(obj, flags).
#include "ps2x_decomp.h"
namespace fn_0019e350 {
PS2X_DECOMP(0x19E350, DestroyResource_19E350, ps2x_decomp::Calls)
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
    g.st32(obj + 0x3Cu, 0x69A9C8u);
    setReg64(ctx, 17, flagsReg);
    const uint32_t pool = g.ld32(obj + 0x38u), size = g.ld32(obj + 0x24u);
    setReg(ctx, 6, pool);
    setReg(ctx, 4, size);
    setReg(ctx, 2, g.ld32(pool + 0xCu) - size);
    g.st32(pool + 0xCu, g.ld32(pool + 0xCu) - size);
    setReg(ctx, 3, g.ld32(0x5C0160u) - size);
    g.st32(0x5C0160u, g.ld32(0x5C0160u) - size);
    setReg(ctx, 4, g.ld32(obj + 0x18u));
    call(rdram, ctx, runtime, 0x2D9610u, {}); // DestroyUnlessOwned2D9658(resource)
    setReg64(ctx, 4, objReg);
    setReg64(ctx, 5, flagsReg);
    call(rdram, ctx, runtime, 0x201658u, {}); // Dtor_6A3A00(obj, flags)
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_0019e350

// ===== 0x19E3C0 NewKeyObject_19E3C0 (was 0019e3c0_NewKeyObject_19E3C0.cpp) =====
// 0x19E3C0 NewKeyObject_19E3C0(unused, unused, unused, x): allocates 0x40 bytes (func_2023C0 (0x2023C0)(0x40, 2)),
// InitKeyObj_5C0168_2015C8 (0x2015C8)(it), its vtable (+0x3C) = 0x69A9C8, and +0x18 = func_2D9738 (0x2D9738)(x);
// returns it
#include "ps2x_decomp.h"
namespace fn_0019e3c0 {
PS2X_DECOMP(0x19E3C0, NewKeyObject_19E3C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 7);
    const uint32_t obj = call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
    call(rdram, ctx, runtime, 0x2015C8u, {obj});
    setReg(ctx, 3, 0x69A9C8u);
    setReg64(ctx, 4, x);
    g.st32(obj + 0x3C, 0x69A9C8u);
    g.st32(obj + 0x18, call(rdram, ctx, runtime, 0x2D9738u));
    ret(ctx, obj);
}
} // namespace fn_0019e3c0

// ===== 0x19E428 DestroyResource_19E428 (was 0019e428_DestroyResource_19E428.cpp) =====
// 0x19E428 DestroyResource_19E428(obj, flags): destructor of a resource holder: sets the vtable +0x3C to 0x69A978, takes its size
// (+0x24) off its pool's total ([+0x38]+0xC) and off the global total [0x5C0160], lets go of the resource +0x18
// (FreeWithBuffer_196B48) and runs the base destructor Dtor_6A3A00(obj, flags).
#include "ps2x_decomp.h"
namespace fn_0019e428 {
PS2X_DECOMP(0x19E428, DestroyResource_19E428, ps2x_decomp::Calls)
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
    g.st32(obj + 0x3Cu, 0x69A978u);
    setReg64(ctx, 17, flagsReg);
    const uint32_t pool = g.ld32(obj + 0x38u), size = g.ld32(obj + 0x24u);
    setReg(ctx, 6, pool);
    setReg(ctx, 4, size);
    setReg(ctx, 2, g.ld32(pool + 0xCu) - size);
    g.st32(pool + 0xCu, g.ld32(pool + 0xCu) - size);
    setReg(ctx, 3, g.ld32(0x5C0160u) - size);
    g.st32(0x5C0160u, g.ld32(0x5C0160u) - size);
    setReg(ctx, 4, g.ld32(obj + 0x18u));
    call(rdram, ctx, runtime, 0x196B48u, {}); // FreeWithBuffer_196B48(resource)
    setReg64(ctx, 4, objReg);
    setReg64(ctx, 5, flagsReg);
    call(rdram, ctx, runtime, 0x201658u, {}); // Dtor_6A3A00(obj, flags)
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_0019e428

// ===== 0x19E498 NewKeyObject_19E498 (was 0019e498_NewKeyObject_19E498.cpp) =====
// 0x19E498 NewKeyObject_19E498(unused, unused, unused, x): allocates 0x40 bytes (func_2023C0 (0x2023C0)(0x40, 2)),
// InitKeyObj_5C0168_2015C8 (0x2015C8)(it), its vtable (+0x3C) = 0x69A978, and +0x18 = func_196A98 (0x196A98)(x);
// returns it
#include "ps2x_decomp.h"
namespace fn_0019e498 {
PS2X_DECOMP(0x19E498, NewKeyObject_19E498, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 7);
    const uint32_t obj = call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
    call(rdram, ctx, runtime, 0x2015C8u, {obj});
    setReg(ctx, 3, 0x69A978u);
    setReg64(ctx, 4, x);
    g.st32(obj + 0x3C, 0x69A978u);
    g.st32(obj + 0x18, call(rdram, ctx, runtime, 0x196A98u));
    ret(ctx, obj);
}
} // namespace fn_0019e498

// ===== 0x19E500 DestroyResource_19E500 (was 0019e500_DestroyResource_19E500.cpp) =====
// 0x19E500 DestroyResource_19E500(obj, flags): destructor of a resource holder: sets the vtable +0x3C to 0x69A928;
// when it has a pool (+0x38) takes its size (+0x24) off the pool's total (+0xC) and off the global total
// [0x5C0160]; destroys the resource +0x18 when there is one (Dtor_218780(resource, 3)) and runs the base
// destructor Dtor_6A3A00(obj, flags).
#include "ps2x_decomp.h"
namespace fn_0019e500 {
PS2X_DECOMP(0x19E500, DestroyResource_19E500, ps2x_decomp::Calls)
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
    setReg(ctx, 2, 0x69A928u);
    g.st32(obj + 0x3Cu, 0x69A928u);
    const uint32_t pool = g.ld32(obj + 0x38u);
    setReg(ctx, 3, pool);
    setReg64(ctx, 17, flagsReg);
    if (pool != 0)
    {
        const uint32_t size = g.ld32(obj + 0x24u);
        setReg(ctx, 4, size);
        setReg(ctx, 5, 0x5C0000u);
        setReg(ctx, 2, g.ld32(pool + 0xCu) - size);
        g.st32(pool + 0xCu, g.ld32(pool + 0xCu) - size);
        setReg(ctx, 3, g.ld32(0x5C0160u) - size);
        g.st32(0x5C0160u, g.ld32(0x5C0160u) - size);
    }
    const uint32_t resource = g.ld32(obj + 0x18u);
    setReg(ctx, 4, resource);
    if (resource != 0)
    {
        setReg(ctx, 5, 3u);
        call(rdram, ctx, runtime, 0x218780u, {}); // Dtor_218780(resource, 3)
    }
    setReg64(ctx, 4, objReg);
    setReg64(ctx, 5, flagsReg);
    call(rdram, ctx, runtime, 0x201658u, {}); // Dtor_6A3A00(obj, flags)
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_0019e500

// ===== 0x19E580 NewKeyObject_19E580 (was 0019e580_NewKeyObject_19E580.cpp) =====
// 0x19E580 NewKeyObject_19E580(unused, unused, unused, x): allocates 0x40 bytes (func_2023C0 (0x2023C0)(0x40, 2)),
// InitKeyObj_5C0168_2015C8 (0x2015C8)(it), its vtable (+0x3C) = 0x69A928, and +0x18 = func_217B48 (0x217B48)(x);
// returns it
#include "ps2x_decomp.h"
namespace fn_0019e580 {
PS2X_DECOMP(0x19E580, NewKeyObject_19E580, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 7);
    const uint32_t obj = call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
    call(rdram, ctx, runtime, 0x2015C8u, {obj});
    setReg(ctx, 3, 0x69A928u);
    setReg64(ctx, 4, x);
    g.st32(obj + 0x3C, 0x69A928u);
    g.st32(obj + 0x18, call(rdram, ctx, runtime, 0x217B48u));
    ret(ctx, obj);
}
} // namespace fn_0019e580

// ===== 0x19E5E0 DestroyCounted_19E5E0 (was 0019e5e0_DestroyCounted_19E5E0.cpp) =====
// 0x19E5E0 DestroyCounted_19E5E0(obj, flags): a destructor: vtable +0x3C = 0x69A8D8; takes obj->+0x24 (its
// size) off the count at obj->+0x38 +0xC and off the total at 0x5C0160; func_2EE898 (0x2EE898)(obj->+0x18); then the
// base destructor func_201658 (0x201658)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_0019e5e0 {
PS2X_DECOMP(0x19E5E0, DestroyCounted_19E5E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x69A8D8u);
    const uint32_t owner = g.ld32(o + 0x38), size = g.ld32(o + 0x24);
    g.st32(owner + 0xC, g.ld32(owner + 0xC) - size);
    g.st32(0x5C0160u, g.ld32(0x5C0160u) - size);
    setReg(ctx, 7, 0x5C0000u);
    setReg(ctx, 6, owner);
    call(rdram, ctx, runtime, 0x2EE898u, {g.ld32(o + 0x18)});
    setReg64(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x201658u);
    retVoid(ctx);
}
} // namespace fn_0019e5e0

// ===== 0x19E650 NewKeyObject_19E650 (was 0019e650_NewKeyObject_19E650.cpp) =====
// 0x19E650 NewKeyObject_19E650(unused, unused, unused, x): allocates 0x40 bytes (func_2023C0 (0x2023C0)(0x40, 2)),
// InitKeyObj_5C0168 (0x2015C8)(it), vtable +0x3C = 0x69A8D8; v = func_2EE498 (0x2EE498)(0x686290, x), then
// SetField14_RetObj (0x2EE888)(0x686290, v); +0x18 = v; returns the new object
#include "ps2x_decomp.h"
namespace fn_0019e650 {
PS2X_DECOMP(0x19E650, NewKeyObject_19E650, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 7);
    call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
    const uint64_t objWhole = reg64(ctx, 2);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x2015C8u);
    g.st32(obj + 0x3C, 0x69A8D8u);
    setReg(ctx, 4, 0x686290u);
    setReg64(ctx, 5, x);
    call(rdram, ctx, runtime, 0x2EE498u);
    const uint64_t value = reg64(ctx, 2);
    setReg(ctx, 4, 0x686290u);
    setReg64(ctx, 5, value);
    call(rdram, ctx, runtime, 0x2EE888u);
    g.st32(obj + 0x18, static_cast<uint32_t>(value));
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_0019e650

// ===== 0x19E6D8 DestroyResource_19E6D8 (was 0019e6d8_DestroyResource_19E6D8.cpp) =====
// 0x19E6D8 DestroyResource_19E6D8(obj, flags): destructor of a resource holder: sets the vtable +0x3C to 0x69A888, takes its size
// (+0x24) off its pool's total ([+0x38]+0xC) and off the global total [0x5C0160], lets go of the resource +0x18
// (DestroyGroupMember) and runs the base destructor Dtor_6A3A00(obj, flags).
#include "ps2x_decomp.h"
namespace fn_0019e6d8 {
PS2X_DECOMP(0x19E6D8, DestroyResource_19E6D8, ps2x_decomp::Calls)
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
    g.st32(obj + 0x3Cu, 0x69A888u);
    setReg64(ctx, 17, flagsReg);
    const uint32_t pool = g.ld32(obj + 0x38u), size = g.ld32(obj + 0x24u);
    setReg(ctx, 6, pool);
    setReg(ctx, 4, size);
    setReg(ctx, 2, g.ld32(pool + 0xCu) - size);
    g.st32(pool + 0xCu, g.ld32(pool + 0xCu) - size);
    setReg(ctx, 3, g.ld32(0x5C0160u) - size);
    g.st32(0x5C0160u, g.ld32(0x5C0160u) - size);
    setReg(ctx, 4, g.ld32(obj + 0x18u));
    call(rdram, ctx, runtime, 0x2EE898u, {}); // DestroyGroupMember(resource)
    setReg64(ctx, 4, objReg);
    setReg64(ctx, 5, flagsReg);
    call(rdram, ctx, runtime, 0x201658u, {}); // Dtor_6A3A00(obj, flags)
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_0019e6d8

// ===== 0x19E748 NewKeyObject_19E748 (was 0019e748_NewKeyObject_19E748.cpp) =====
// 0x19E748 NewKeyObject_19E748(unused, unused, unused, x): allocates 0x40 bytes (func_2023C0 (0x2023C0)(0x40, 2)),
// InitKeyObj_5C0168_2015C8 (0x2015C8)(it), vtable +0x3C = 0x69A888, and +0x18 = func_2EE498 (0x2EE498)(func_1DDB60
// (0x1DDB60)(), x); returns it
#include "ps2x_decomp.h"
namespace fn_0019e748 {
PS2X_DECOMP(0x19E748, NewKeyObject_19E748, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 7);
    const uint32_t obj = call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
    call(rdram, ctx, runtime, 0x2015C8u, {obj});
    setReg(ctx, 3, 0x69A888u);
    g.st32(obj + 0x3C, 0x69A888u);
    const uint32_t r = call(rdram, ctx, runtime, 0x1DDB60u);
    setReg64(ctx, 5, x);
    g.st32(obj + 0x18, call(rdram, ctx, runtime, 0x2EE498u, {r}));
    ret(ctx, obj);
}
} // namespace fn_0019e748

// ===== 0x19E7B8 DestroyResource_19E7B8 (was 0019e7b8_DestroyResource_19E7B8.cpp) =====
// 0x19E7B8 DestroyResource_19E7B8(obj, flags): destructor of a resource holder: sets the vtable +0x3C to 0x69A838, takes its size
// (+0x24) off its pool's total ([+0x38]+0xC) and off the global total [0x5C0160], lets go of the resource +0x18
// (DestroyGroupMember) and runs the base destructor Dtor_6A3A00(obj, flags).
#include "ps2x_decomp.h"
namespace fn_0019e7b8 {
PS2X_DECOMP(0x19E7B8, DestroyResource_19E7B8, ps2x_decomp::Calls)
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
    g.st32(obj + 0x3Cu, 0x69A838u);
    setReg64(ctx, 17, flagsReg);
    const uint32_t pool = g.ld32(obj + 0x38u), size = g.ld32(obj + 0x24u);
    setReg(ctx, 6, pool);
    setReg(ctx, 4, size);
    setReg(ctx, 2, g.ld32(pool + 0xCu) - size);
    g.st32(pool + 0xCu, g.ld32(pool + 0xCu) - size);
    setReg(ctx, 3, g.ld32(0x5C0160u) - size);
    g.st32(0x5C0160u, g.ld32(0x5C0160u) - size);
    setReg(ctx, 4, g.ld32(obj + 0x18u));
    call(rdram, ctx, runtime, 0x2EE898u, {}); // DestroyGroupMember(resource)
    setReg64(ctx, 4, objReg);
    setReg64(ctx, 5, flagsReg);
    call(rdram, ctx, runtime, 0x201658u, {}); // Dtor_6A3A00(obj, flags)
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_0019e7b8

// ===== 0x19E828 NewKeyObject_19E828 (was 0019e828_NewKeyObject_19E828.cpp) =====
// 0x19E828 NewKeyObject_19E828(unused, unused, unused, x): allocates 0x40 bytes (func_2023C0 (0x2023C0)(0x40, 2)),
// InitKeyObj_5C0168_2015C8 (0x2015C8)(it), vtable +0x3C = 0x69A838, and +0x18 = func_2EE498 (0x2EE498)(func_1EE0D0
// (0x1EE0D0)(), x); returns it
#include "ps2x_decomp.h"
namespace fn_0019e828 {
PS2X_DECOMP(0x19E828, NewKeyObject_19E828, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 7);
    const uint32_t obj = call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
    call(rdram, ctx, runtime, 0x2015C8u, {obj});
    setReg(ctx, 3, 0x69A838u);
    g.st32(obj + 0x3C, 0x69A838u);
    const uint32_t r = call(rdram, ctx, runtime, 0x1EE0D0u);
    setReg64(ctx, 5, x);
    g.st32(obj + 0x18, call(rdram, ctx, runtime, 0x2EE498u, {r}));
    ret(ctx, obj);
}
} // namespace fn_0019e828
